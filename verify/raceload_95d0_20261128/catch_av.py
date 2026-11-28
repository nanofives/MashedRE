"""RACE-LOAD-005595D0: first-chance access violation catcher for an exe arm (Frida exception handler, no Interceptor).

Spawns the exe with the arm's env (KEY=VAL args, as `A4_PLAN=1 run_arms.py <arm>` prints), cwd = the private root, and on
the first access violation records EIP, the access address, registers, and every dword on the stack (first 0x400 bytes)
that points into the exe's module, each symbolized against the build's .map (nearest symbol at or below the Rva+Base).

    py -3.12 verify/raceload_95d0_20261128/catch_av.py <exe> <map> <root> <timeout_s> <out.txt> KEY=VAL ...
Wrap it as test-slot (outside) + mashed_lock.py run (inside).
"""
import bisect
import re
import sys
import threading
import time

import frida


def load_map(path):
    base, rows = None, []
    for ln in open(path, encoding='utf-8', errors='replace'):
        m = re.search(r'Preferred load address is ([0-9a-fA-F]+)', ln)
        if m:
            base = int(m.group(1), 16)
        f = ln.split()
        if len(f) >= 3 and re.fullmatch(r'[0-9a-fA-F]{4}:[0-9a-fA-F]{8}', f[0]) and re.fullmatch(r'[0-9a-fA-F]{8}', f[2]):
            rows.append((int(f[2], 16), f[1]))
    rows.sort()
    return base, rows


def sym(rows, keys, va):
    i = bisect.bisect_right(keys, va) - 1
    if i < 0:
        return '?'
    return '%s+0x%x' % (rows[i][1], va - rows[i][0])


def main():
    exe, mp, root, tmo, outp = sys.argv[1:6]
    env = dict(kv.split('=', 1) for kv in sys.argv[6:])
    env['MASHED_ROOT'] = root
    base, rows = load_map(mp)
    keys = [r[0] for r in rows]
    dev = frida.get_local_device()
    pid = dev.spawn([exe], env=env, cwd=root)
    sess = dev.attach(pid)
    done = threading.Event()
    st = {'av': None, 'mod': None, 'detach': None}
    sess.on('detached', lambda reason, crash: (st.__setitem__('detach', (reason, crash)), done.set()))
    js = r"""
var m = Process.enumerateModules()[0];
send({mod: m.base.toString(), size: m.size});
Process.setExceptionHandler(function (d) {
  if (d.type !== 'access-violation') return false;
  var c = d.context, sp = ptr(c.esp.toString()), st = [];
  for (var i = 0; i < 0x400; i += 4) {
    try { var v = sp.add(i).readU32(); if (v >= m.base.toUInt32() && v < m.base.toUInt32() + m.size) st.push([i, v]); } catch (e) { break; }
  }
  send({av: {eip: c.eip.toString(), addr: d.memory ? d.memory.address.toString() : null, op: d.memory ? d.memory.operation : null,
        eax: c.eax.toString(), ebx: c.ebx.toString(), ecx: c.ecx.toString(), edx: c.edx.toString(), esi: c.esi.toString(),
        edi: c.edi.toString(), ebp: c.ebp.toString(), esp: c.esp.toString()}, stack: st});
  return false;
});
"""
    sc = sess.create_script(js)

    def on_msg(msg, data):
        if msg.get('type') == 'send':
            p = msg['payload']
            if 'mod' in p:
                st['mod'] = int(p['mod'], 16)
            elif 'av' in p and st['av'] is None:
                st['av'] = p
        else:
            print('script message', str(msg)[:300])
    sc.on('message', on_msg)
    sc.load()
    t0 = time.time()
    dev.resume(pid)
    if not done.wait(float(tmo)):
        dev.kill(pid)
        done.wait(30)
    lines = ['exe %s' % exe, 'map %s preferred base 0x%08x module base %s' % (mp, base, hex(st['mod'] or 0))]
    for k in sorted(env):
        lines.append('env %s=%s' % (k, env[k]))
    delta = (st['mod'] or base) - base
    p = st['av']
    if p:
        a = p['av']
        eip = int(a['eip'], 16)
        lines.append('AV eip %s = %s  %s %s' % (a['eip'], sym(rows, keys, eip - delta), a['op'], a['addr']))
        lines.append('regs ' + ' '.join('%s=%s' % (r, a[r]) for r in ('eax', 'ebx', 'ecx', 'edx', 'esi', 'edi', 'ebp', 'esp')))
        for off, v in p['stack']:
            lines.append('  [esp+0x%03x] 0x%08x %s' % (off, v, sym(rows, keys, v - delta)))
    else:
        lines.append('no access violation caught')
    r = st['detach']
    lines.append('ended after %.1f s: detach %s%s' % (time.time() - t0, r[0] if r else None,
                                                    (' crash ' + str(r[1].summary)) if r and r[1] else ''))
    open(outp, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
    print('\n'.join(lines[:60]), flush=True)


if __name__ == '__main__':
    main()
