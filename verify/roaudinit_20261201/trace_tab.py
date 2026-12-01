"""RO-AUDIOINIT-45D460-REACH-7: spawn one exe under Frida with a knob env and record, for the first N calls of
PortTop_Bound_005a6d90 (exe address from the .map), param_1, param_2 and the table entry it will call
(param_1->b (+4) ->tab (+8) [param_2] {fn, arg}); count calls of the extra exe symbols given; catch the first access
violation (address, EAX, 24 stack words). Kills only the PID it spawned. Run inside test-slot -> mashed_lock.py run.
usage: py -3.12 trace_tab.py <label> <exe> <map> <root> <timeout_s> <sym,sym,...> [KEY=VALUE ...]"""
import json, os, re, sys, time
import frida

D = os.path.dirname(os.path.abspath(__file__))


def map_syms(mp):
    pref, out = None, {}
    for line in open(mp, encoding='latin-1'):
        m = re.search(r'Preferred load address is ([0-9a-fA-F]+)', line)
        if m:
            pref = int(m.group(1), 16)
        m = re.match(r'\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s', line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return pref, out


JS = r'''
var A = %(addrs)s, N = 64, ntab = 0, cnt = {};
Object.keys(A).forEach(function (k) {
  cnt[k] = 0;
  Interceptor.attach(ptr(A[k]), { onEnter: function (args) {
    cnt[k]++;
    if (k === '_PortTop_Bound_005a6d90' && ntab < N) {
      ntab++;
      var p1 = this.context.esp.add(4).readPointer(), p2 = this.context.esp.add(8).readU32(), r = {p1: p1.toString(), p2: p2};
      try { var b = p1.add(4).readPointer(), t = b.add(8).readPointer(), e = t.add(p2 * 8);
            r.b = b.toString(); r.tab = t.toString(); r.fn = e.readPointer().toString(); r.arg = e.add(4).readU16(); }
      catch (x) { r.err = String(x); }
      send({type: 'tab', r: r, cnt: cnt});
    }
  }});
});
// a named STOP / code-trap stop ends with ExitProcess(<rva>): report the counts there
Interceptor.attach(Process.getModuleByName('kernel32.dll').getExportByName('ExitProcess'), { onEnter: function (args) {
  send({type: 'exit', code: '0x' + (args[0].toUInt32() >>> 0).toString(16), cnt: cnt});
  Thread.sleep(0.5);   // let the message reach the host before the process ends
}});
Process.setExceptionHandler(function (d) {
  if (d.type === 'system') return false;
  var c = d.context, st = [];
  try { for (var i = 0; i < 24; i++) st.push(c.esp.add(i * 4).readU32().toString(16)); } catch (e) {}
  send({type: d.type, addr: d.address.toString(), mem: d.memory ? {op: d.memory.operation, addr: d.memory.address.toString()} : null,
        eax: c.eax.toString(), ecx: c.ecx.toString(), esi: c.esi.toString(), stack: st, cnt: cnt});
  return false;
});
'''


def main():
    label, exe, mp, root, tmo, syms = sys.argv[1:7]
    env = dict(kv.split('=', 1) for kv in sys.argv[7:])
    env['MASHED_ROOT'] = root
    pref, sy = map_syms(mp)
    names = ['_PortTop_Bound_005a6d90'] + ['_' + s.lstrip('_') for s in syms.split(',') if s]
    addrs = {n: '0x%x' % sy[n] for n in names}   # the exe loads at its preferred base (no ASLR on this build)
    full = dict(os.environ)
    full.update(env)
    dev = frida.get_local_device()
    pid = dev.spawn([exe], cwd=root, env=full)
    print('spawned pid', pid, 'preferred base 0x%x' % pref, addrs, flush=True)
    s = dev.attach(pid)
    got = []
    sc = s.create_script(JS % {'addrs': json.dumps(addrs)})
    sc.on('message', lambda m, data: got.append(m.get('payload', m)))
    sc.load()
    dev.resume(pid)
    t0 = time.time()
    # end on the ExitProcess message or when the process is gone: an armed code trap runs its own AV / breakpoint probes
    # at boot (handled by its VEH), so an exception alone is not the end
    while time.time() - t0 < float(tmo) and not any(g.get('type') == 'exit' for g in got if isinstance(g, dict)):
        try:
            if pid not in [p.pid for p in dev.enumerate_processes()]:
                break
        except Exception:
            pass
        time.sleep(0.2)
    time.sleep(1.0)
    out = os.path.join(D, 'trace_%s.json' % label)
    json.dump({'label': label, 'exe': exe, 'env': env, 'addrs': addrs, 'events': got, 'secs': round(time.time() - t0, 1)},
              open(out, 'w'), indent=1)
    for g in got:
        print(json.dumps(g)[:400])
    try:
        dev.kill(pid)   # only the PID this script spawned
    except Exception as e:
        print('kill:', e)
    print('wrote', out)


if __name__ == '__main__':
    main()
