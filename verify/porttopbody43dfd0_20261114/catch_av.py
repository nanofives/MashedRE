"""PORT-TOP-BODY-43DFD0: spawn one mashed_re.exe (or the object build) under Frida, report the first fatal exceptions
(EIP, registers, the 48 stack dwords that fall inside the exe image) as module offsets resolved against the exe's .map,
then let the process die. Kills only the PID it spawned. Run inside mashed_lock (b43_arms.sh is not used for this one).
usage: py -3.12 catch_av.py <exe> <map> <root> <out.json> [KEY=VALUE ...]"""
import bisect, json, os, re, sys, time
import frida

exe, mapf, root, out = sys.argv[1:5]
env = dict(os.environ)
env["MASHED_ROOT"] = root
for kv in sys.argv[5:]:
    k, v = kv.split("=", 1)
    env[k] = v

# .map: "0001:00001234  _Name  00401234 f obj" -> Rva+Base column; the image base is in "Preferred load address is"
syms, base = [], None
for ln in open(mapf, encoding="latin-1"):
    m = re.search(r"Preferred load address is ([0-9a-fA-F]+)", ln)
    if m:
        base = int(m.group(1), 16)
    m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s", ln)
    if m:
        syms.append((int(m.group(2), 16), m.group(1)))
syms.sort()
keys = [a for a, _ in syms]


def sym_off(nm):
    """run 49: offset of a .map symbol and of the next symbol (its extent), for CATCH_COUNT / CATCH_CALLER."""
    for i, (a, n) in enumerate(syms):
        if n == nm:
            return a - (base or 0), (syms[i + 1][0] if i + 1 < len(syms) else a + 1) - (base or 0)
    raise SystemExit("symbol not in map: " + nm)


# run 49: CATCH_COUNT=<sym>,<sym>... counts calls of those exe symbols (Interceptor, low-rate functions only), and with
# CATCH_CALLER=<sym> also the calls whose return address lies inside that symbol. Counts are sent at process exit.
CNT = [(n,) + sym_off(n) for n in env.get("CATCH_COUNT", "").split(",") if n]
CALLER = sym_off(env["CATCH_CALLER"]) if env.get("CATCH_CALLER") else (0, 0)


def name(off):
    va = (base or 0) + off
    i = bisect.bisect_right(keys, va) - 1
    return "%s+0x%x" % (syms[i][1], va - syms[i][0]) if i >= 0 else "?"


AGENT = r"""
'use strict';
let lo = 0, hi = 0, n = 0;
Process.enumerateModules().forEach(function (m) {
  if (m.name.toLowerCase().indexOf('mashed_re') === 0) { lo = m.base.toUInt32(); hi = m.base.add(m.size).toUInt32(); }
});
Process.setExceptionHandler(function (d) {
  // OutputDebugString raises a first-chance exception Frida types 'system' (DbgPrintf_004987b0): not a fault, pass it on
  if (d.type === 'system') return false;
  if (n++ >= 3) return false;
  const c = d.context, st = [];
  for (let i = 0; i < 512 && st.length < 48; i++) {
    try { const v = c.esp.add(i * 4).readU32(); if (v >= lo && v < hi) st.push([i * 4, v - lo]); } catch (e) { break; }
  }
  send({type: d.type, addr: d.address.toString(), mem: d.memory ? d.memory : null, lo: lo,
        eip_off: c.eip.toUInt32() - lo, regs: {eax: c.eax.toString(), ebx: c.ebx.toString(), ecx: c.ecx.toString(),
        edx: c.edx.toString(), esi: c.esi.toString(), edi: c.edi.toString(), ebp: c.ebp.toString(), esp: c.esp.toString()},
        stack: st});
  return false;
});
// run 48: a process that ends with no exception reported names its own exit: the exit code and the exe-range stack words
// of the thread that calls NtTerminateProcess / ExitProcess (an unhandled-exception filter or a fail-fast ends here).
const CNT = __CNT__, CALLER = __CALLER__, counts = {};
CNT.forEach(function (c) {
  counts[c[0]] = {all: 0, from_caller: 0};
  Interceptor.attach(ptr(lo).add(c[1]), { onEnter: function () {
    counts[c[0]].all++;
    const r = this.returnAddress.toUInt32() - lo;
    if (r >= CALLER[0] && r < CALLER[1]) counts[c[0]].from_caller++;
  }});
});
let exits = 0;
function onExit(fn) {
  const m = Process.findModuleByName(fn[0]);
  const p = m ? m.findExportByName(fn[1]) : null;
  if (!p) return;
  Interceptor.attach(p, { onEnter: function (a) {
    if (exits++ >= 2) return;
    if (CNT.length) send({type: 'counts', counts: counts});
    const code = fn[1] === 'NtTerminateProcess' ? a[1].toUInt32() : a[0].toUInt32();
    const st = [];
    for (let i = 0; i < 2048 && st.length < 64; i++) {
      try { const v = this.context.esp.add(i * 4).readU32(); if (v >= lo && v < hi) st.push([i * 4, v - lo]); } catch (e) { break; }
    }
    send({type: 'exit:' + fn[1], code: '0x' + (code >>> 0).toString(16), eip_off: 0, stack: st, regs: {}, addr: p.toString(), mem: null});
  }});
}
[['ntdll.dll', 'NtTerminateProcess'], ['kernel32.dll', 'ExitProcess']].forEach(onExit);
send({type: 'armed', lo: lo, hi: hi});
"""
events = []
gone = []
pid = frida.spawn([exe], cwd=root, env=env)
s = frida.attach(pid)
s.on("detached", lambda reason, crash=None: gone.append(str(reason)))
sc = s.create_script(AGENT.replace("__CNT__", json.dumps([[n, a, e] for n, a, e in CNT])).replace("__CALLER__", json.dumps(list(CALLER))))
sc.on("message", lambda m, d: events.append(m.get("payload", m)))
sc.load()
frida.resume(pid)
print("spawned pid", pid, flush=True)
t0 = time.time()
while time.time() - t0 < float(env.get("CATCH_TMO", "60")):
    time.sleep(0.5)
    if gone:
        break
    if any(e.get("type") not in ("armed",) and not str(e.get("type", "")).startswith("exit:")
           for e in events if isinstance(e, dict)) and time.time() - t0 > 2:
        time.sleep(2)
        break
print("detached:", gone, "after %.1f s" % (time.time() - t0), flush=True)
try:
    frida.kill(pid)
except Exception:
    pass
for e in events:
    if isinstance(e, dict) and "eip_off" in e:
        e["eip_sym"] = name(e["eip_off"])
        e["stack_sym"] = [(o, "0x%x" % v, name(v)) for o, v in e["stack"]]
json.dump(events, open(out, "w"), indent=1)
for e in events:
    if isinstance(e, dict) and e.get("type") == "counts":
        print("counts", json.dumps(e["counts"]), "caller", env.get("CATCH_CALLER", "-"))
for e in events:
    if isinstance(e, dict) and "eip_off" in e:
        print(e["type"], e.get("code", ""), e["addr"], "mem", e["mem"], "eip", e["eip_sym"], e["regs"])
        for o, v, nm in e["stack_sym"][:40]:
            print("   esp+0x%x %s %s" % (o, v, nm))
