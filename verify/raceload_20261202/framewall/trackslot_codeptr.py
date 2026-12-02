# RACE-FRAME-WALL-00426030: per-track hook records at 0x005f33f8 (stride 0x48 = name[0x10], Course_Id, slot[13]; count at
# 0x005f37a0; memory per-track-hook-table-0x005f33f8) against re/tools/image/CODEPTR_IMAGE.tsv. A non-zero slot with no row
# keeps the original's .text address on the exe (MASHED_OT_CODEPTR does not rewrite it), and a call through it lands inside the
# exe's own image (base 0x00010000), not in a trap.
#   py -3.12 trackslot_codeptr.py [MASHED.exe] [out.tsv]
import os, struct, sys

W = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
exe = sys.argv[1] if len(sys.argv) > 1 and sys.argv[1] else r'C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched'
out = sys.argv[2] if len(sys.argv) > 2 else None
b = open(exe, 'rb').read()
pe = struct.unpack_from('<I', b, 0x3c)[0]
nsec = struct.unpack_from('<H', b, pe + 6)[0]
opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 24 + 28)[0]
secs = []
for i in range(nsec):
    o = pe + 24 + opt + i * 40
    vsz = struct.unpack_from('<I', b, o + 8)[0]
    va = struct.unpack_from('<I', b, o + 12)[0]
    rsz = struct.unpack_from('<I', b, o + 16)[0]
    rp = struct.unpack_from('<I', b, o + 20)[0]
    secs.append((base + va, vsz, rp, rsz))


def rd(va, n):
    for s, vsz, rp, rsz in secs:
        if s <= va < s + max(vsz, rsz):
            off = va - s
            return b[rp + off: rp + off + n] if off + n <= rsz else bytes(n)
    raise ValueError(hex(va))


rows = {}
for l in open(os.path.join(W, 're/tools/image/CODEPTR_IMAGE.tsv')):
    p = l.rstrip('\n').split('\t')
    if p[0].startswith('0x'):
        rows[int(p[0], 16)] = p
cnt = struct.unpack('<I', rd(0x005f37a0, 4))[0]
lines = ['slot\trecord\tslot_index\ttarget\tcodeptr_row\tbind']
miss = 0
for i in range(cnt):
    rec = 0x005f33f8 + i * 0x48
    name = rd(rec, 0x10).split(b'\0')[0].decode('ascii', 'replace')
    for k in range(13):
        sl = rec + 0x14 + 4 * k
        t = struct.unpack('<I', rd(sl, 4))[0]
        if not t:
            continue
        r = rows.get(sl)
        if not r:
            miss += 1
        lines.append('0x%08x\t%s\t%d\t0x%08x\t%s\t%s' % (sl, name, k, t, 'yes' if r else 'no', r[7] if r else '-'))
print('records', cnt, 'non-zero slots', len(lines) - 1, 'without a CODEPTR_IMAGE row', miss)
for l in lines[1:]:
    if '\tno\t' in l and ('\ttraining\t' in l):
        print('  ', l)
if out:
    open(out, 'w', newline='\n').write('\n'.join(lines) + '\n')
