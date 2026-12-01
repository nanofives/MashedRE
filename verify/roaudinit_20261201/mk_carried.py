# RO-AUDIOINIT-45D460-REACH-7: sources for the targets of the carried code pointers 0x006350b4 (0x005bb800),
# 0x006350e4 (0x005bb750) and 0x0063603c (0x005c8050), from the capstone listings verify/roaudinit_20261201/listing_<rva>.txt,
# plus their re/console/pc_funcs.csv extent rows (inserted in address order). Preamble copied from re/match/s28/005c78c0.c.
import re
src = open('re/match/s28/005c78c0.c', encoding='utf-8').read()
pre = src[src.index('/* ---- MATCH-S11 preamble'):src.index('/* ---- end preamble ---- */') + len('/* ---- end preamble ---- */')]
HDR = ('/* RO-AUDIOINIT-45D460-REACH-7 (2026-12-01): new source from the listing of MASHED.exe.unpatched 0x%(lo)s..0x%(hi)s\n'
       '   (%(n)d B; no Ghidra function, no hooks.csv row, no source before this row; verify/roaudinit_20261201/listing_%(rva)s.txt).\n'
       '   Its address is stored in .data at %(slot)s (file dword, a record of the 0x006350cc shape; carried from\n'
       '   RO-AUDIOINIT-45D460-REACH-6 section 3). %(body)s */\n')
F = {
    '005bb800': dict(lo='005bb800', hi='005bb816', n=23, slot='0x006350b4', dir='s27',
                     body='Body: pushes [esp+0xc] (param_3, 0x005bb800 / 0x005bb809) and param_1 (0x005bb805 / 0x005bb80a), calls\n'
                          '   0x005bb000 (0x005bb80b), pops 8 (0x005bb810), returns param_1 (0x005bb813). cdecl.',
                     code='''void FUN_005bb000(undefined4 *param_1, undefined4 *param_2);   /* re/match/s27/005bb000.c:75 */

// MATCH: 0x005bb800 FUN_005bb800
undefined4 *FUN_005bb800(undefined4 *param_1, undefined4 param_2, undefined4 *param_3)
{
  FUN_005bb000(param_1, param_3);
  return param_1;
}
'''),
    '005bb750': dict(lo='005bb750', hi='005bb75d', n=14, slot='0x006350e4', dir='s27',
                     body='Body: EAX = param_1 (0x005bb750), ECX = param_3 (0x005bb754), fld [param_1+0x38] (0x005bb758),\n'
                          '   fstp [param_3] (0x005bb75b), ret with EAX = param_1 (0x005bb75d). cdecl.',
                     code='''// MATCH: 0x005bb750 FUN_005bb750
int FUN_005bb750(int param_1, undefined4 param_2, float *param_3)
{
  *param_3 = *(float *)(param_1 + 0x38);
  return param_1;
}
'''),
    '005c8050': dict(lo='005c8050', hi='005c805d', n=14, slot='0x0063603c', dir='s28',
                     body='Body: EAX = param_1 (0x005c8050), EDX = param_3 (0x005c8054), ECX = [param_1+0x30] (0x005c8058),\n'
                          '   [param_3] = ECX (0x005c805b), ret with EAX = param_1 (0x005c805d). cdecl.',
                     code='''// MATCH: 0x005c8050 FUN_005c8050
int FUN_005c8050(int param_1, undefined4 param_2, undefined4 *param_3)
{
  *param_3 = *(undefined4 *)(param_1 + 0x30);
  return param_1;
}
'''),
}
for rva, d in F.items():
    d['rva'] = rva
    out = ('// FLAGS: /O2 /Ob1 /G5\n/* MATCH-S%s 0x%s: RO-AUDIOINIT-45D460-REACH-7, see below. */\n' % (d['dir'][1:], rva) + pre + '\n'
           + HDR % d + '\n' + d['code'])
    p = 're/match/%s/%s.c' % (d['dir'], rva)
    open(p, 'w', encoding='utf-8', newline='\n').write(out)
    print('wrote', p)
# pc_funcs.csv rows
p = 're/console/pc_funcs.csv'
b = open(p, 'rb').read()
nl = b'\r\n' if b'\r\n' in b else b'\n'
lines = b.split(nl)
have = {l.split(b',')[0] for l in lines if l}
for rva, d in F.items():
    key = ('0x' + rva).encode()
    if key in have:
        continue
    row = ('0x%s,0x%s,%d,FUN_%s' % (rva, d['hi'], d['n'], rva)).encode()
    for i in range(1, len(lines)):
        if lines[i] and int(lines[i].split(b',')[0], 16) > int(rva, 16):
            lines.insert(i, row)
            break
    print('pc_funcs +', row.decode())
open(p, 'wb').write(nl.join(lines))
