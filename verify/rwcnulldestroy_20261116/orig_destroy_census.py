"""RWC-NULL-DESTROY-GUARD original-side probe.

usage: py -3.12 orig_destroy_census.py <MASHED.exe path> <out.txt> [menu_wait_s] [call0_rva]

Spawns the given MASHED.exe (cwd = its folder) under Frida and attaches to the ten RW Destroy entries the port guards
(0x004c5930 0x004c5a60 0x004e5700 0x004d41e0 0x004c1cf0 0x004c0c20 0x004e6e00 0x004c7650 0x004e6920 0x004e4d90).
From the entry of AppDestroy 0x00402a40 on, every call is logged as `call <rva> arg <hex> ra <hex> ra2 <hex>`
(ra2 = the caller's own return address read from [ebp+4] when ebp lies on the stack; 0 otherwise), plus enter/leave of
0x00402a40 and 0x0045b930. Calls before AppDestroy are counted per rva (zero args counted apart), not logged one by one.

call0_rva (optional, hex): at the entry of 0x00402a40, before the original body runs, the probe calls that Destroy
entry once with argument 0 through a NativeFunction and logs `call0 <rva> returned <v>` or `call0 <rva> fault <msg>`.
That is a synthetic call (the original never makes it unless the census shows a 0 arg); it only answers whether the
original's body faults or returns for 0. After menu_wait_s the probe posts WM_CLOSE to the process's top-level windows
and waits for the exit. It kills only the PID it spawned (on timeout). An exception handler logs any fault as `exception <type> <addr> <op addr>` (first handler, returns false).
"""
import ctypes, sys, time
from ctypes import wintypes
import frida, psutil

EXE, OUT = sys.argv[1], sys.argv[2]
WAIT = float(sys.argv[3]) if len(sys.argv) > 3 else 25.0
CALL0 = sys.argv[4] if len(sys.argv) > 4 else ''

AGENT = r'''
'use strict';
var RVAS = ['0x004c5930','0x004c5a60','0x004e5700','0x004d41e0','0x004c1cf0','0x004c0c20','0x004e6e00','0x004c7650',
            '0x004e6920','0x004e4d90'];
var CALL0 = '%CALL0%';
var inTeardown = false;
var pre = {};
RVAS.forEach(function (r) {
  pre[r] = {n: 0, z: 0};
  Interceptor.attach(ptr(r), {
    onEnter: function (args) {
      var a = args[0].toUInt32();
      if (!inTeardown) { pre[r].n++; if (a === 0) pre[r].z++; return; }
      var ra2 = 0;
      try {
        var ebp = this.context.ebp;
        var sp = this.context.esp;
        if (ebp.compare(sp) > 0 && ebp.sub(sp).toUInt32() < 0x10000) ra2 = ebp.add(4).readU32();
      } catch (e) { ra2 = 0; }
      var m = Process.findModuleByAddress(this.returnAddress);
      var mod = (m && m.name.toLowerCase() !== 'mashed.exe') ? (m.name + '+0x' + this.returnAddress.sub(m.base).toString(16)) : '';
      send({k: 'call', r: r, a: a.toString(16), ra: this.returnAddress.toString(), ra2: ra2.toString(16), mod: mod});
    }
  });
});
function hook(name, va) {
  Interceptor.attach(ptr(va), {
    onEnter: function () {
      if (name === 'AppDestroy_00402a40') {
        send({k: 'pre_census', pre: pre});
        var recs = [];
        for (var n = 0; n < 13; n++) {
          var base = ptr(0x00636578 + n * 0x68), row = [];
          for (var i = 0; i < 10; i++) row.push(base.add(0x40 + i * 4).readU32().toString(16));
          recs.push({clump: base.readU32().toString(16), ab: row});
        }
        var G = ['0x00773094','0x00773088','0x0063c620','0x0063d5e0','0x0063cdb4','0x0063d57c','0x0063cdd0','0x0067ea0c',
                 '0x00644150','0x0077307c','0x00636ac8'];
        var gv = {};
        G.forEach(function (g) { gv[g] = ptr(g).readU32().toString(16); });
        send({k: 'state_at_appdestroy', recs_636578: recs, globals: gv});
        send({k: 'modules', m: Process.enumerateModules().filter(function (x) { return /\.asi$|d3d9|dinput8/i.test(x.name); }).map(function (x) { return x.name + '@' + x.base; })});
        if (CALL0 !== '') {
          var f = new NativeFunction(ptr(CALL0), 'int', ['pointer'], 'mscdecl');
          try { var v = f(ptr(0)); send({k: 'call0', r: CALL0, v: v}); }
          catch (e) { send({k: 'call0_fault', r: CALL0, msg: e.toString(), addr: (e.address || '').toString()}); }
        }
        inTeardown = true;
      }
      send({k: 'enter', n: name, ra: this.returnAddress.toString()});
    },
    onLeave: function (rv) { send({k: 'leave', n: name, rv: rv.toString()}); }
  });
}
Process.setExceptionHandler(function (d) {
  var m = d.memory ? (d.memory.operation + ' ' + d.memory.address) : '-';
  var fm = Process.findModuleByAddress(d.address);
  send({k: 'exception', type: d.type, addr: d.address.toString(), mod: fm ? (fm.name + '+0x' + d.address.sub(fm.base).toString(16)) : '-', mem: m, ra_esp: d.context.esp.readU32().toString(16)});
  return false;
});
hook('AppDestroy_00402a40', '0x00402a40');
hook('FUN_0045b930', '0x0045b930');
send({k: 'hooked'});
'''.replace('%CALL0%', CALL0)

lines = []
def log(s):
    lines.append(s); print(s, flush=True)

def on_msg(m, _d):
    log(('MSG ' + repr(m['payload'])) if m['type'] == 'send' else ('ERR ' + repr(m)))

pid = frida.spawn([EXE], cwd=EXE.rsplit('\\', 1)[0] if '\\' in EXE else None)
log('spawned pid %d call0=%s' % (pid, CALL0 or '-'))
sess = frida.attach(pid)
sess.on('detached', lambda reason, crash: log('detached %s %s' % (reason, crash.report if crash else '')))
sc = sess.create_script(AGENT); sc.on('message', on_msg); sc.load()
frida.resume(pid)
time.sleep(WAIT)

user32 = ctypes.WinDLL('user32', use_last_error=True)
WNDENUMPROC = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
hwnds = []
def cb(h, _l):
    p = wintypes.DWORD(); user32.GetWindowThreadProcessId(h, ctypes.byref(p))
    if p.value == pid and user32.IsWindowVisible(h): hwnds.append(h)
    return True
user32.EnumWindows(WNDENUMPROC(cb), 0)
log('WM_CLOSE to %d window(s)' % len(hwnds))
for h in hwnds: user32.PostMessageW(h, 0x0010, 0, 0)
try:
    rc = psutil.Process(pid).wait(timeout=90)
    log('exited rc %s' % rc)
except psutil.TimeoutExpired:
    log('timeout: killing own pid %d' % pid)
    psutil.Process(pid).kill()
except psutil.NoSuchProcess:
    log('exited (already gone)')
time.sleep(1)
open(OUT, 'w').write('\n'.join(lines) + '\n')
