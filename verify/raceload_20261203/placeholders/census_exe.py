"""PLACEHOLDERS-RFWA-62: entry counts of the placeholder targets on one exe arm (inventory only, a MAPPING run, not evidence).
    py -3.12 verify/raceload_20261203/placeholders/census_exe.py <arm name, e.g. RO_RFWA-c1> <exe> <map> <targets.tsv> <root> <out.json>
Takes the arm's MASHED_* environment from run_arms.py (A4_PLAN=1, the stack resolved by the tool itself), spawns the exe under
Frida suspended with that environment and cwd = <root> (run_arms.py run()), attaches a native counter (CModule onEnter, no JS on
the hot path) at every target of targets.tsv that the object build's map holds, and snapshots all counters at four points:
the replay race anchor (ReplayTrace_Anchor enter), the race-frame enter and return (PortTop_Bound_004111c0 enter / leave, first
call), and the process exit (ExitProcess / NtTerminateProcess enter, also every 200 ms by poll). Run it inside test-slot and
mashed_lock like any arm."""
import json, os, re, subprocess, sys, time
from pathlib import Path

import frida

arm, exe, mp, tsv, root, outp = sys.argv[1:7]
W = Path(__file__).resolve().parents[3]
plan = subprocess.run(["py", "-3.12", "verify/savelink_20261023/run_arms.py", arm], cwd=W, capture_output=True, text=True,
                      env=dict(os.environ, A4_PLAN="1", A4_OUT=str(Path(outp).parent / "plan"), A4_ROOT=root, A4_EXE=exe)).stdout
env = {k: v for k, v in os.environ.items() if not k.startswith("MASHED_")}
for ln in plan.splitlines():
    m = re.match(r"^\s+(MASHED_[A-Z0-9_]+)=(.*)$", ln)
    if m:
        env[m.group(1)] = m.group(2)
env["MASHED_ROOT"] = root
env["MASHED_REPLAY_TRACE"] = str(Path(outp).parent / (arm + "_census_trace"))

sym = {}
rx = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s")
pref = 0x10000
for line in open(mp, encoding="latin-1"):
    if "Preferred load address is" in line:
        pref = int(line.split()[-1], 16)
    m = rx.match(line)
    if m:
        nm = m.group(1)
        key = nm[1:].split("@")[0] if nm.startswith("?") else nm.lstrip("_").split("@")[0]
        sym.setdefault(key, int(m.group(2), 16))
rows = [l.split("\t") for l in Path(tsv).read_text(encoding="utf-8").splitlines()[1:]]
tg = {}
for r in rows:
    a = sym.get(r[1])
    if a:
        tg.setdefault(a, r[1])
addrs = sorted(tg)
marks = {k: sym[k] for k in ("ReplayTrace_Anchor", "PortTop_Bound_004111c0") if k in sym}
js = """
const base = Process.enumerateModules()[0].base;
const PREF = %d;
const A = %s;
const cnt = Memory.alloc(A.length * 4 + 16);
const cm = new CModule(`
#include <gum/guminterceptor.h>
void onEnter(GumInvocationContext *ic) { unsigned int *c = GUM_IC_GET_FUNC_DATA(ic, unsigned int *); (*c)++; }
`);
let fail = [];
A.forEach((a, i) => { try { Interceptor.attach(base.add(a - PREF), cm.onEnter, cnt.add(i * 4)); } catch (e) { fail.push([a, '' + e]); } });
const snap = () => Array.from(new Uint32Array(cnt.readByteArray(A.length * 4)));
const snaps = {};
const M = %s;
let rfDone = false;
if (M.ReplayTrace_Anchor) Interceptor.attach(base.add(M.ReplayTrace_Anchor - PREF), { onEnter() { if (!snaps.anchor) snaps.anchor = snap(); } });
if (M.PortTop_Bound_004111c0) Interceptor.attach(base.add(M.PortTop_Bound_004111c0 - PREF), {
  onEnter() { if (!snaps.rf_enter) snaps.rf_enter = snap(); },
  onLeave() { if (!rfDone) { rfDone = true; snaps.rf_leave = snap(); } } });
const flush = (why) => { send({ kind: 'final', why, counts: snap(), snaps, fail }); recv('ack', () => {}).wait(); };
for (const [m, f] of [['kernel32.dll', 'ExitProcess'], ['ntdll.dll', 'NtTerminateProcess']]) {
  let p = null;
  try { p = Process.getModuleByName(m).findExportByName(f); } catch (e) { p = null; }
  if (p) Interceptor.attach(p, { onEnter() { flush(f); } });
}
rpc.exports = { counts() { return { counts: snap(), snaps, fail }; } };
send({ kind: 'ready', n: A.length, fail: fail.length });
""" % (pref, json.dumps(addrs), json.dumps(marks))

dev = frida.get_local_device()
pid = dev.spawn([exe], cwd=root, env=env)
sess = dev.attach(pid)
state = {"final": None, "last": None}


def on_msg(m, data):
    if m["type"] == "error":
        print("agent error", m.get("description")); return
    p = m["payload"]
    if p["kind"] == "final":
        state["final"] = p; scr.post({"type": "ack"})
    else:
        print(p, flush=True)


scr = sess.create_script(js); scr.on("message", on_msg); scr.load()
t0 = time.time()
dev.resume(pid)
while time.time() - t0 < 300 and state["final"] is None:
    try:
        state["last"] = scr.exports_sync.counts()
    except Exception:
        break
    time.sleep(0.2)
time.sleep(1)
res = state["final"] or dict(state["last"] or {}, why="poll")
out = {"arm": arm, "exe": exe, "pid": pid, "why": res.get("why"), "targets": len(addrs), "attach_fail": res.get("fail"),
       "rows": []}
for i, a in enumerate(addrs):
    c = (res.get("counts") or [0] * len(addrs))[i]
    s = {k: (v[i] if v else None) for k, v in (res.get("snaps") or {}).items()}
    out["rows"].append({"addr": "0x%08x" % a, "target": tg[a], "calls": c, **{f"at_{k}": v for k, v in s.items()}})
Path(outp).write_text(json.dumps(out, indent=0))
hit = [r for r in out["rows"] if r["calls"]]
print(f"{arm}: exit via {out['why']}, {len(addrs)} targets attached, {len(hit)} entered; snaps {sorted((res.get('snaps') or {}).keys())}")
for r in hit:
    print(" ", r["target"], r["calls"], {k: v for k, v in r.items() if k.startswith("at_")})
