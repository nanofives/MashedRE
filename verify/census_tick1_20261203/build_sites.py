# RACE-TICK-CENSUS-TICK1-ORIG: INT3 site list for detorig.py --census-sites.
# Sites = every hooks.csv RVA (base-relative rows + 0x00400000) UNION every re/console/pc_funcs.csv entry, kept only when
# the VA is in an executable section of <root>/original/MASHED.exe and is an instruction start: a pc_funcs entry, or
# reached by a capstone linear sweep from the entry of the pc_funcs body that holds it. Others are listed as excluded.
#   py -3.12 build_sites.py <root>/original/MASHED.exe <out sites.tsv> <out excluded.tsv>
import csv, re, sys
from pathlib import Path
import pefile, capstone

W = Path(__file__).resolve().parents[2]
IMG = 0x00400000
exe, out, exc = sys.argv[1], sys.argv[2], sys.argv[3]
pe = pefile.PE(exe, fast_load=True)
data = pe.get_memory_mapped_image()
xr = [(IMG + s.VirtualAddress, IMG + s.VirtualAddress + s.Misc_VirtualSize) for s in pe.sections if s.Characteristics & 0x20000000]
hooks = set()
with open(W / 'hooks.csv', encoding='utf-8', errors='replace') as f:
    for r in csv.reader(f):
        if r and re.match(r'^(0x)?[0-9a-fA-F]{8}$', r[0]):
            v = int(r[0], 16); hooks.add(v + IMG if v < IMG else v)
bodies = []
for l in open(W / 're/console/pc_funcs.csv'):
    if l.startswith('0x'):
        e, be = l.split(',')[:2]; bodies.append((int(e, 16), int(be, 16)))
entries = {e for e, _ in bodies}
bodies.sort()
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.skipdata = False


def boundary(va):
    import bisect
    i = bisect.bisect_right(bodies, (va, 0xffffffff)) - 1
    if i < 0: return None
    e, be = bodies[i]
    if not (e <= va < be): return None
    a = e
    for ins in md.disasm(data[e - IMG:be - IMG], e):
        if ins.address == va: return True
        if ins.address > va: return False
        a = ins.address + ins.size
    return False


keep, drop = [], []
for va in sorted(hooks | entries):
    org = ('h' if va in hooks else '') + ('p' if va in entries else '')
    if not any(lo <= va < hi for lo, hi in xr):
        drop.append((va, org, 'not in an executable section')); continue
    # a pc_funcs-only entry whose dword is a .text address is switch-table data (0x0040e430 = the table of
    # jmp [eax*4 + 0x40e430] at 0x0040e3a9; an int3 there sent case 1 to 0x0040e3cc, mid-instruction, run c3)
    if org == 'p' and any(lo <= int.from_bytes(data[va - IMG:va - IMG + 4], 'little') < hi for lo, hi in xr):
        drop.append((va, org, 'pc_funcs-only entry whose dword is a .text address (jump-table data)')); continue
    if va in entries:
        keep.append((va, data[va - IMG], org)); continue
    b = boundary(va)
    if b is True: keep.append((va, data[va - IMG], org))
    elif b is None: drop.append((va, org, 'in no pc_funcs body'))
    else: drop.append((va, org, 'not an instruction start in its pc_funcs body'))
with open(out, 'w', newline='\n') as f:
    f.write('# va\tbyte\torigin (h hooks.csv, p pc_funcs.csv)\n')
    for va, b, o in keep: f.write('%08x\t%02x\t%s\n' % (va, b, o))
with open(exc, 'w', newline='\n') as f:
    f.write('va\torigin\treason\n')
    for va, o, why in drop: f.write('%08x\t%s\t%s\n' % (va, o, why))
print('sites', len(keep), 'excluded', len(drop), 'hooks', len(hooks), 'pc_funcs', len(entries), 'exec sections', [(hex(a), hex(b)) for a, b in xr])
assert 0x004111c0 in {k[0] for k in keep}
