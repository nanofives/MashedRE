# RACE-LOAD-RAND-COUNT-231 port-side ordered call log. Runs verify/savelink_20261023/run_arms.py unchanged (same env, files,
# RUNLOG line) with its subprocess.Popen replaced by a Frida spawn of the same exe, env and cwd. A native call-listener
# CModule logs every call of the port symbols in SYMS (the bodies the binder put at the original RVAs, from the exe's
# .map) as (index, return address, thread id, first stack argument), the same record as detorig.js cfg.prov.rlog. The log
# is sent and acknowledged at the first NtTerminateProcess of the process (the arm ends with an exit), and the port's
# ddkcrt_srand pins (warp, anchor) are in the log as calls of _ddkcrt_srand with their seed.
#   A4_EXE=<exe> A4_ROOT=<root> A4_OUT=<dir> py -3.12 rlog_port.py <arm>        (map = <exe without .exe>.map)
import ctypes, json, os, re, runpy, struct, subprocess, sys, time
from pathlib import Path
import frida

HERE = Path(__file__).resolve().parent
W = HERE.parents[2]
EXE = os.environ.get("A4_EXE", "x.exe")
OUT = Path(os.environ.get("A4_OUT", "."))
MAP = Path(os.environ.get("RLOG_MAP", str(Path(EXE).with_suffix(".map"))))
# original RVA (or name) -> port symbol regex; resolved from the map, every one must resolve to exactly one address
WANT = ["005c229b", "005c228e", "00564310", "00564c80", "00559c40", "0055ab30", "0055ae70",
        "00421960", "00421d20", "0044f830", "0047d080", "0047d180", "0047d240", "0047d3c0", "0047f940", "0047fad0",
        "0047fc40", "0047fe00", "0047ff70", "00480100", "00480720", "004809e0", "0055e050", "00561390"]
ALIAS = {"005c229b": ["_ddkcrt_rand"], "005c228e": ["_ddkcrt_srand"]}


def read_map(p):
    base, syms = None, []
    for line in p.read_text(errors="replace").splitlines():
        m = re.match(r"\s*Preferred load address is ([0-9a-fA-F]+)", line)
        if m: base = int(m.group(1), 16)
        m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(f?)\s*(?:i\s+)?(\S+)?", line)
        if m: syms.append((int(m.group(2), 16), m.group(1), m.group(3) == "f", m.group(4) or ""))
    return base, sorted(syms)


def resolve(syms):
    out = {}
    for rva in WANT:
        names = ALIAS.get(rva)
        if names:
            hits = [s for s in syms if s[1] in names]
        else:   # the bound body at the original RVA first, else the hand-path function of that name
            hits = [s for s in syms if s[1] == f"_PortTop_Bound_{rva}"] or [s for s in syms if s[1] == f"_FUN_{rva}"]
        out[rva] = hits
    return out


class FridaPopen:
    LOGS = []

    def __init__(self, args, cwd=None, env=None, **kw):
        base, syms = read_map(MAP)
        res = resolve(syms)
        targets = []
        for i, rva in enumerate(WANT):
            h = res[rva]
            if len(h) != 1:
                print(f"[rlog] {rva}: {len(h)} map symbols {[x[1] for x in h][:6]}: not logged", flush=True)
                continue
            targets.append([i, h[0][0] - base, h[0][1]])
        print(f"[rlog] {len(targets)} of {len(WANT)} RVAs resolved in {MAP.name}", flush=True)
        self.targets, self.base = targets, base
        self.dev = frida.get_local_device()
        self.pid = self.dev.spawn(args, cwd=cwd, envp={k: str(v) for k, v in env.items()})
        self.sess = self.dev.attach(self.pid)
        self.msgs, self.data = [], None
        self.script = self.sess.create_script(JS.replace("@TARGETS@", json.dumps(targets)))
        self.script.on("message", self.on_msg)
        self.script.load()
        self.dev.resume(self.pid)
        self.h = ctypes.windll.kernel32.OpenProcess(0x00100000 | 0x1000 | 0x0001, False, self.pid)
        FridaPopen.LOGS.append(self)

    def on_msg(self, m, data):
        if m.get("type") == "error":
            print("[rlog] agent error", m.get("description"), m.get("stack", ""), flush=True); return
        p = m["payload"]
        self.msgs.append(p)
        if p.get("kind") == "rlog":
            self.data = data
            self.script.post({"type": "ack"})
        elif p.get("kind") == "info":
            print("[rlog]", p.get("msg"), flush=True)

    def poll(self):
        k = ctypes.c_ulong(0)
        ctypes.windll.kernel32.GetExitCodeProcess(self.h, ctypes.byref(k))
        return None if k.value == 259 else k.value

    def wait(self, timeout=None):
        r = ctypes.windll.kernel32.WaitForSingleObject(self.h, 0xFFFFFFFF if timeout is None else int(timeout * 1000))
        if r == 0x102:
            raise subprocess.TimeoutExpired("rlog", timeout)
        return self.poll()

    def kill(self):
        ctypes.windll.kernel32.TerminateProcess(self.h, 1)


JS = r"""
const T = @TARGETS@;
const mod = Process.enumerateModules()[0];
const cap = 400000;
const rl = Memory.alloc(16 + cap * 16);
rl.writeU32(0); rl.add(4).writeU32(cap);
const cm = new CModule(`
#include <gum/guminterceptor.h>
extern unsigned int rl[];
extern unsigned int GetCurrentThreadId(void);
void onEnter(GumInvocationContext *ic) {
  unsigned int n = rl[0];
  if (n < rl[1]) {
    unsigned int *e = &rl[4 + n * 4];
    e[0] = (unsigned int) GUM_IC_GET_FUNC_DATA(ic, gsize);
    e[1] = (unsigned int) (gsize) gum_invocation_context_get_return_address(ic);
    e[2] = GetCurrentThreadId();
    e[3] = (unsigned int) (gsize) gum_invocation_context_get_nth_argument(ic, 0);
  }
  rl[0] = n + 1;
}
`, { rl, GetCurrentThreadId: Process.getModuleByName('kernel32.dll').getExportByName('GetCurrentThreadId') });
const inst = [];
for (const [i, off, name] of T) {
  try { Interceptor.attach(mod.base.add(off), cm, ptr(i)); inst.push([i, name, mod.base.add(off).toString()]); }
  catch (e) { inst.push([i, name, 'ERR ' + e]); }
}
send({ kind: 'info', msg: 'module ' + mod.name + ' base ' + mod.base + ' installed ' + inst.length });
send({ kind: 'inst', inst, base: mod.base.toString() });
let sent = false;
function flush(why) {
  if (sent) return; sent = true;
  const n = rl.readU32(), m = Math.min(n, cap);
  send({ kind: 'rlog', why, n, stored: m, base: mod.base.toString() }, m ? rl.add(16).readByteArray(m * 16) : null);
  recv('ack', () => {}).wait();
}
const nt = Process.getModuleByName('ntdll.dll').getExportByName('NtTerminateProcess');
Interceptor.attach(nt, { onEnter(a) { const h = a[0].toInt32(); if (h === 0 || h === -1) flush('NtTerminateProcess ' + h); } });
"""


def main():
    arm = sys.argv[1]
    subprocess.Popen = FridaPopen
    sys.argv = ["run_arms.py", arm]
    try:
        runpy.run_path(str(W / "verify/savelink_20261023/run_arms.py"), run_name="__main__")
    except SystemExit:
        pass
    for p in FridaPopen.LOGS:
        inst = next((m for m in p.msgs if m.get("kind") == "inst"), None)
        rl = next((m for m in p.msgs if m.get("kind") == "rlog"), None)
        meta = {"arm": arm, "exe": EXE, "map": str(MAP), "map_base": hex(p.base), "want": WANT, "targets": p.targets,
                "inst": inst, "rlog": rl}
        (OUT / f"{arm}.rlog.json").write_text(json.dumps(meta, indent=0))
        if p.data:
            (OUT / f"{arm}.rlog.bin").write_bytes(p.data)
        print(f"[rlog] {arm}: {rl and rl['n']} calls, {rl and rl['stored']} stored ({rl and rl['why']})", flush=True)


if __name__ == "__main__":
    main()
