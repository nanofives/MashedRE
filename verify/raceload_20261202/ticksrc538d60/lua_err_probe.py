"""RACE-TICK-SRC-00538D60: read the Lua error text of the race-load crash on an object build.
Spawns the exe with the env of a run_arms.py stack (A4_PLAN=1 print), under Frida, and logs every call of the exe's
fprintf (format + first %s argument) and lua_error (message) by RVA from the build's map. No Interceptor on hot paths:
both functions run only on the error path.
    py -3.12 lua_err_probe.py <exe> <map> <root> <arm label> <out.txt>
Run it inside mashed_lock.py run. Kills only the PID it spawned."""
import os, re, subprocess, sys, time
import frida

exe, mapf, root, label, outp = sys.argv[1:6]
WT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
plan = subprocess.run(["py", "-3.12", os.path.join(WT, "verify/savelink_20261023/run_arms.py"), label],
                      cwd=WT, env=dict(os.environ, A4_PLAN="1", A4_EXE=exe, A4_ROOT=root,
                                       A4_OUT=os.path.join(os.path.dirname(outp), "probe_arms")),
                      capture_output=True, text=True).stdout
env = dict(os.environ)
for line in plan.splitlines():
    m = re.match(r"\s{4}(MASHED_\w+)=(.*)$", line)
    if m:
        env[m.group(1)] = m.group(2)
rva = {}
for line in open(mapf, errors="replace"):
    m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(_fprintf|_lua_error)\s+([0-9a-f]{8})\s", line)
    if m:
        rva[m.group(1)] = int(m.group(2), 16) - 0x10000
out = open(outp, "w")
def log(s):
    out.write(s + "\n"); out.flush(); print(s, flush=True)
log(f"exe {exe} rvas {dict((k, hex(v)) for k, v in rva.items())} env {sorted(k for k in env if k.startswith('MASHED_'))}")
pid = frida.spawn([exe], cwd=root, env=env)
sess = frida.attach(pid)
js = """
var m = Process.enumerateModules()[0];
send('module ' + m.name + ' ' + m.base);
function cs(p) { try { return p.isNull() ? 'NULL' : p.readCString(); } catch (e) { return '<unreadable ' + p + '>'; } }
Interceptor.attach(m.base.add(%d), { onEnter: function (a) {
  send('fprintf file=' + a[0] + ' fmt=' + JSON.stringify(cs(a[1])) + ' s=' + JSON.stringify(cs(a[2])));
  send('bt ' + Thread.backtrace(this.context, Backtracer.FUZZY).slice(0, 12).map(function (x) { return x.sub(m.base); }).join(' '));
} });
Interceptor.attach(m.base.add(%d), { onEnter: function (a) {
  send('lua_error msg=' + JSON.stringify(cs(a[1])));
  send('bt ' + Thread.backtrace(this.context, Backtracer.FUZZY).slice(0, 12).map(function (x) { return x.sub(m.base); }).join(' '));
} });
""" % (rva["_fprintf"], rva["_lua_error"])
sc = sess.create_script(js)
sc.on("message", lambda msg, data: log(str(msg.get("payload", msg))))
sc.load()
import threading
gone = threading.Event()
sess.on("detached", lambda reason, crash=None: (log(f"detached: {reason} {crash}"), gone.set()))
frida.resume(pid)
t0 = time.time()
alive = not gone.wait(180)   # never os.kill(pid, 0) on Windows: that terminates the process
if alive:
    log(f"timeout: killing own pid {pid}")
    subprocess.run(["taskkill", "/F", "/PID", str(pid)], capture_output=True)
log(f"done after {time.time() - t0:.0f} s")
