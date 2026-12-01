"""T2-COURSE-STATE-OWNER: MEASURED writers of course-state dwords on a knob-on arm of mashed_re.exe.

Spawns the exe under Frida with the arm's environment (the env `A4_PLAN=1 run_arms.py <arm>` prints), cwd = the private
root, sets up to 4 x86 hardware write watchpoints (Thread.setHardwareWatchpoint, 4-byte, 'w') on the main thread before
resume, and records the pc of every write trap (data breakpoints trap after the writing instruction, so the pc is the next
instruction; the symbol containing pc-1 is reported). Each pc is mapped to the containing function from the build's .map
(Rva+Base column). Each watch stops recording after --cap hits (the watch is then cleared). Up to 4 addresses per run.

    py -3.12 verify/t2_course_state_20261201/watch_writes.py <exe> <map> <root> <timeout_s> <out.txt> <addr,addr,..> KEY=VAL ...
Wrap it as test-slot (outside) + mashed_lock.py run (inside).
"""
import bisect
import re
import sys
import threading
import time

import frida

CAP = 64


def load_map(path):
    base, syms = None, []
    for ln in open(path, encoding='utf-8', errors='replace'):
        m = re.search(r'Preferred load address is ([0-9a-fA-F]+)', ln)
        if m:
            base = int(m.group(1), 16)
        f = ln.split()
        if len(f) >= 3 and re.fullmatch(r'[0-9a-fA-F]{4}:[0-9a-fA-F]{8}', f[0]) and re.fullmatch(r'[0-9a-fA-F]{8}', f[2]):
            va = int(f[2], 16)
            if va:
                syms.append((va, f[1]))
    syms.sort()
    return base, syms


def sym_of(syms, keys, va):
    i = bisect.bisect_right(keys, va) - 1
    if i < 0:
        return '?'
    s, n = syms[i]
    return '%s+0x%x' % (n, va - s)


def main():
    exe, mp, root, tmo, outp, addrs = sys.argv[1:7]
    watch = [int(a, 16) for a in addrs.split(',')]
    assert 1 <= len(watch) <= 4
    env = {}
    for kv in sys.argv[7:]:
        k, v = kv.split('=', 1)
        env[k] = v
    env['MASHED_ROOT'] = root
    base, syms = load_map(mp)
    keys = [s for s, _ in syms]
    lines = ['exe %s' % exe, 'map %s preferred base 0x%08x, %d symbols' % (mp, base, len(syms))]
    for a in watch:
        lines.append('watch 0x%08x (4 bytes, write)' % a)
    for k in sorted(env):
        lines.append('env %s=%s' % (k, env[k]))
    dev = frida.get_local_device()
    pid = dev.spawn([exe], env=env, cwd=root)
    sess = dev.attach(pid)
    done = threading.Event()
    state = {'detach': None, 'hits': [], 'info': []}
    sess.on('detached', lambda reason, crash: (state.__setitem__('detach', (reason, crash)), done.set()))
    js = """
var watch = %s;
var cap = %d;
var m = Process.enumerateModules()[0];
var th = Process.enumerateThreads();
var main = th[0];
var hits = {};
send({info: 'module ' + m.name + ' base ' + m.base + ' threads ' + th.length + ' main ' + main.id});
Process.setExceptionHandler(function (e) {
  if (e.type !== 'single-step' && e.type !== 'breakpoint') return false;
  var pc = e.context.pc;
  // which watch fired is not exposed here: report the pc and every watched value
  var vals = watch.map(function (a) { return ptr(a).readU32(); });
  var key = pc.toString();
  hits[key] = (hits[key] || 0) + 1;
  var total = 0; Object.keys(hits).forEach(function (k) { total += hits[k]; });
  var bt = Thread.backtrace(e.context, Backtracer.FUZZY).slice(0, 8).map(function (a) { return a.sub(m.base).toInt32(); });
  send({pc: pc.sub(m.base).toInt32(), vals: vals, tid: Process.getCurrentThreadId(), bt: bt});
  if (total >= cap * watch.length) {
    for (var j = 0; j < watch.length; j++) { try { main.unsetHardwareWatchpoint(j); } catch (x) {} }
    send({info: 'cap reached, watches cleared'});
  }
  return true;
});
for (var i = 0; i < watch.length; i++) {
  main.setHardwareWatchpoint(i, ptr(watch[i]), 4, 'w');
}
send({info: 'watches set: ' + watch.length, vals: watch.map(function (a) { return ptr(a).readU32(); })});
""" % ([('0x%08x' % a) for a in watch], CAP)

    def on_msg(msg, data):
        if msg['type'] != 'send':
            state['info'].append('script %s' % msg)
            return
        p = msg['payload']
        if 'pc' in p:
            state['hits'].append(p)
        else:
            state['info'].append('%s %s' % (p.get('info'), p.get('vals', '')))
    scr = sess.create_script(js)
    scr.on('message', on_msg)
    scr.load()
    t0 = time.time()
    dev.resume(pid)
    done.wait(float(tmo))
    secs = time.time() - t0
    if state['detach'] is None:
        lines.append('timeout after %.0f s, killing pid %d' % (secs, pid))
        try:
            dev.kill(pid)
        except Exception as ex:
            lines.append('kill: %s' % ex)
    else:
        lines.append('detached after %.0f s: %s crash=%s' % (secs, state['detach'][0], state['detach'][1]))
    lines += state['info']
    lines.append('hits %d' % len(state['hits']))
    agg = {}
    for h in state['hits']:
        va = base + h['pc']
        s = sym_of(syms, keys, va - 1)
        lines.append('pc 0x%08x %s vals %s' % (va, s, ' '.join('%08x' % (v & 0xffffffff) for v in h['vals'])))
        for r in h.get('bt', []):
            lines.append('    bt 0x%08x %s' % (base + r, sym_of(syms, keys, base + r - 1)))
        fn = s.rsplit('+', 1)[0]
        agg[fn] = agg.get(fn, 0) + 1
    lines.append('-- writers (function: trap count)')
    for fn in sorted(agg):
        lines.append('writer %s %d' % (fn, agg[fn]))
    open(outp, 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines[-(len(agg) + 3):]))


if __name__ == '__main__':
    main()
