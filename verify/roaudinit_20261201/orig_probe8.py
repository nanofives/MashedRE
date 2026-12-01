"""RO-AUDIOINIT-45D460-REACH-8: on the ORIGINAL MASHED.exe (root copy), count calls of 0x005ba7f0, of the 0x005bc750 call site 0x005ba9cb, and of 0x005baa60
and record, for the first calls of 0x005ba7f0, the object p (arg 1), dword [p+0x78] (flags), [p+0xa8], [p+0x3c], [p+0x30];
for 0x005bc750, arg 1 (= p+0xa8) and the dword it points to. Interceptor on per-frame audio functions only (well under the
1000 calls/s hot-path limit). Spawns one process, kills only that PID. Run inside test-slot -> mashed_lock.py run.
usage: py -3.12 orig_probe8.py <label> <root> <secs>"""
import json, os, sys, time
import frida

JS = r'''
var rec = {ba7f0: 0, bc750: 0, baa60: 0, first: [], bc: []};
function rd(a) { try { return ptr(a).readU32(); } catch (e) { return -1; } }
Interceptor.attach(ptr('0x005ba7f0'), { onEnter: function (args) {
  rec.ba7f0++;
  var p = args[0].toUInt32();
  var f = rd(p + 0x78);
  if (rec.first.length < 12 || ((f & 0x80) && rec.first.length < 40)) {
    rec.first.push({n: rec.ba7f0, p: p.toString(16), f78: (f >>> 0).toString(16), a8: (rd(p + 0xa8) >>> 0).toString(16),
                    v3c: (rd(p + 0x3c) >>> 0).toString(16), v30: (rd(p + 0x30) >>> 0).toString(16)});
  }
}});
// 0x005bc750 itself cannot be hooked on the patched reference (skip_audio_com: 33 c0 c3); hook the call site in 0x005ba7f0
// instead: 0x005ba9cb (lea ecx,[edi+0x44]) runs only on the branch that calls 0x005bc750 (0x005ba9d6).
Interceptor.attach(ptr('0x005ba9cb'), function () {
  rec.bc750++;
  var p = this.context.edi.toUInt32();
  if (rec.bc.length < 20) rec.bc.push({n: rec.bc750, tick: rec.ba7f0, p: p.toString(16), f78: (rd(p + 0x78) >>> 0).toString(16),
                                       a8: (rd(p + 0xa8) >>> 0).toString(16)});
});
Interceptor.attach(ptr('0x005baa60'), { onEnter: function (args) { rec.baa60++; }});
rpc.exports = { get: function () { return rec; } };
'''


def main():
    label, root, secs = sys.argv[1], sys.argv[2], float(sys.argv[3])
    exe = os.path.join(root, 'original', 'MASHED.exe')
    dev = frida.get_local_device()
    pid = dev.spawn([exe], cwd=os.path.join(root, 'original'))
    print('spawned pid', pid, flush=True)
    s = dev.attach(pid)
    gone = []
    s.on('detached', lambda reason, crash=None: gone.append(str(reason)))
    msgs = []
    sc = s.create_script(JS)
    sc.on('message', lambda m, data: msgs.append(m))
    sc.load()
    dev.resume(pid)
    t0 = time.time()
    rec = None
    while time.time() - t0 < secs and not gone:
        time.sleep(1.0)
        try:
            rec = sc.exports_sync.get()
        except Exception as e:
            msgs.append({'get-error': str(e)})
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'origprobe_%s.json' % label)
    json.dump({'label': label, 'exe': exe, 'secs': round(time.time() - t0, 1), 'detached': gone, 'rec': rec, 'msgs': msgs[:20]},
              open(out, 'w'), indent=1)
    try:
        dev.kill(pid)   # only the PID this script spawned
    except Exception as e:
        print('kill:', e)
    print(json.dumps(rec)[:2500])
    print('wrote', out)


if __name__ == '__main__':
    main()
