"""RO-AUDIOINIT-45D460-REACH-7: the --watch-write leg (REACH-5 [UNCERTAIN]: which .data code-pointer slot of the 0x006350cc
record family feeds the 0x005a6d60 / 0x005a6d90 table call). Spawns one exe with a knob env under Frida, sets ONE hardware
watchpoint (read+write, 4 bytes) on <slot> on every thread (existing ones at load, new ones through attachThreadObserver),
and records for the first N hits: the pc after the access, 4 return addresses (backtrace) and the slot's value. One slot per
run, so every hit belongs to that slot. Kills only the PID it spawned. Run inside test-slot -> mashed_lock.py run.
usage: py -3.12 watch_slot.py <label> <exe> <root> <timeout_s> 0x<slot> [KEY=VALUE ...]"""
import json, os, sys, time
import frida

D = os.path.dirname(os.path.abspath(__file__))
JS = r'''
var SLOT = ptr('%(slot)s'), N = 40, hits = 0, armed = {};
function arm(t) {
  if (armed[t.id]) return;
  try { t.setHardwareWatchpoint(0, SLOT, 4, 'rw'); armed[t.id] = true; }
  catch (e) { send({type: 'arm-error', tid: t.id, err: String(e)}); }
}
Process.enumerateThreads().forEach(arm);
Interceptor.attach(Process.getModuleByName('kernel32.dll').getExportByName('ExitProcess'), { onEnter: function (args) {
  send({type: 'exit', code: '0x' + (args[0].toUInt32() >>> 0).toString(16), hits: hits, per_pc: seen});
  Thread.sleep(0.5);
}});
Process.attachThreadObserver({ onAdded: function (t) { arm(t); } });
// Only 'single-step' is a data-watchpoint hit. Everything else (the code trap's own AV and int3 probes, its stops) goes to
// the process's handlers (return false). Hits are counted per pc; the first hit of each pc is sent with 4 return addresses.
var seen = {};
Process.setExceptionHandler(function (d) {
  if (d.type !== 'single-step') {
    send({type: 'exception', kind: d.type, addr: d.address.toString(),
          mem: d.memory ? {op: d.memory.operation, addr: d.memory.address.toString()} : null});
    return false;
  }
  hits++;
  var pc = d.context.pc.toString();
  if (seen[pc] === undefined) {
    seen[pc] = 0;
    var bt = [];
    try { bt = Thread.backtrace(d.context, Backtracer.FUZZY).slice(0, 4).map(function (a) { return a.toString(); }); } catch (e) {}
    if (Object.keys(seen).length <= N) send({type: 'hit', n: hits, tid: Process.getCurrentThreadId(), pc: pc, bt: bt});
  }
  seen[pc]++;
  return true;
});
send({type: 'ready', threads: Object.keys(armed).length});
'''


def main():
    label, exe, root, tmo, slot = sys.argv[1:6]
    env = dict(kv.split('=', 1) for kv in sys.argv[6:])
    env['MASHED_ROOT'] = root
    full = dict(os.environ)
    full.update(env)
    dev = frida.get_local_device()
    pid = dev.spawn([exe], cwd=root, env=full)
    print('spawned pid', pid, 'slot', slot, flush=True)
    s = dev.attach(pid)
    got = []
    sc = s.create_script(JS % {'slot': slot})
    sc.on('message', lambda m, data: got.append(m.get('payload', m)))
    sc.load()
    dev.resume(pid)
    t0 = time.time()
    ended = False
    # end when the process is gone (a STOP exits) or on the ExitProcess message: an armed code trap runs its own AV /
    # breakpoint probes at boot (handled by its VEH), so an exception alone is not the end
    while time.time() - t0 < float(tmo):
        if any(isinstance(g, dict) and g.get('type') == 'exit' for g in got):
            break
        try:
            if pid not in [p.pid for p in dev.enumerate_processes()]:
                ended = True
                break
        except Exception:
            pass
        time.sleep(0.5)
    time.sleep(1.0)
    out = os.path.join(D, 'watch_%s.json' % label)
    json.dump({'label': label, 'exe': exe, 'slot': slot, 'env': env, 'events': got, 'ended': ended,
               'secs': round(time.time() - t0, 1)}, open(out, 'w'), indent=1)
    for g in got[:60]:
        print(json.dumps(g)[:300])
    try:
        dev.kill(pid)   # only the PID this script spawned
    except Exception as e:
        print('kill:', e)
    print('wrote', out)


if __name__ == '__main__':
    main()
