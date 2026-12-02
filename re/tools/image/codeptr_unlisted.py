"""CODEPTR-FAIL-CLOSED: every image dword that points at an original function entry and has no listed row.

Input : the file-backed image bytes (.rdata, .data, _rwdseg of MASHED.exe.unpatched, the bytes extract_image.py stages),
        re/tools/image/CODEPTR_IMAGE.tsv, verify/portorigtop_20261109/CODEPTR_SLOTS.tsv, re/tools/image/CODEPTR_EXTRA.tsv
        (listed slots), re/console/pc_funcs.csv (function entries).
Rule  : a 4-aligned dword whose value is an entry of pc_funcs.csv and whose slot is in no listed set is UNLISTED.
        A dword that points into original .text with no pointer-table neighbour (run gap <= 0x10 holding a listed slot or an
        entry pointer) is noise (strings, constants) and gets no stop.
Output: re/tools/image/CODEPTR_UNLISTED.tsv {slot, target, section, table} and, with --write,
        mashedmod/src/mashed_re/Compat/PortTopCodePtrUnlisted.inc (CP_UNL(slot, target), CP_UNL_TARGET(target)).
        The runtime (Compat/PortTopCodePtr.cpp) rewrites each such slot to a stop thunk that ends the process with the
        target RVA (fail closed), only when the image dword still equals the target and no listed row names the slot.
usage: py -3.12 re/tools/image/codeptr_unlisted.py [--write] [--exe <unpatched exe>]
"""
import csv
import os
import struct
import sys

import pefile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
EXE = os.environ.get('MASHED_UNPATCHED', r'C:\Users\maria\Desktop\Proyectos\Mashed\original\MASHED.exe.unpatched')
if '--exe' in sys.argv:
    EXE = sys.argv[sys.argv.index('--exe') + 1]
TLO, THI = 0x00401000, 0x005CB452          # .text + _rwcseg (mashed_image.py EXPECTED_SECTIONS)
SECTIONS = ('.rdata', '.data', '_rwdseg')
OUT_TSV = os.path.join(HERE, 'CODEPTR_UNLISTED.tsv')
OUT_INC = os.path.join(ROOT, 'mashedmod', 'src', 'mashed_re', 'Compat', 'PortTopCodePtrUnlisted.inc')
GAP = 0x40
TGAP = 0x10


def tsv(path, col):
    out = set()
    if not os.path.exists(path):
        return out
    for r in csv.DictReader((l for l in open(path, encoding='utf-8') if not l.startswith('#')), delimiter='\t'):
        out.add(int(r[col], 16))
    return out


def main():
    pe = pefile.PE(EXE, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    entries = {int(r['entry'], 16) for r in csv.DictReader(open(os.path.join(ROOT, 're', 'console', 'pc_funcs.csv'),
                                                                encoding='utf-8'))}
    listed = (tsv(os.path.join(HERE, 'CODEPTR_IMAGE.tsv'), 'slot')
              | tsv(os.path.join(ROOT, 'verify', 'portorigtop_20261109', 'CODEPTR_SLOTS.tsv'), 'slot')
              | tsv(os.path.join(HERE, 'CODEPTR_EXTRA.tsv'), 'slot'))
    # Every 4-aligned dword into original .text: (slot, value, section, listed?, entry?).
    allp = []
    for s in pe.sections:
        n = s.Name.rstrip(b'\x00').decode()
        if n not in SECTIONS:
            continue
        d = s.get_data()[:s.SizeOfRawData]
        va = base + s.VirtualAddress
        for off in range(0, len(d) - 3, 4):
            v = struct.unpack_from('<I', d, off)[0]
            if TLO <= v < THI:
                allp.append((va + off, v, n, (va + off) in listed, v in entries))
    # A pointer table is a run of such dwords (gap <= TGAP) holding at least one listed slot or entry pointer. An unlisted
    # member of a pointer table is a code pointer ("entry" when its target is a pc_funcs entry, else "neighbour": the target
    # is a function Ghidra holds no entry for, e.g. the 0x005f33f8 hook table). Anything else is noise (strings, constants).
    rows, in_listed, noise = [], 0, 0
    runs, cur = [], []
    for r in allp:
        if cur and r[0] - cur[-1][0] <= TGAP and r[2] == cur[-1][2]:
            cur.append(r)
        else:
            cur = [r]
            runs.append(cur)
    nent = nnb = 0
    for run in runs:
        anchored = any(r[3] or r[4] for r in run)
        for r in run:
            if r[3]:
                in_listed += 1
            elif anchored:
                rows.append((r[0], r[1], r[2]))
                if r[4]:
                    nent += 1
                else:
                    nnb += 1
            else:
                noise += 1
    rows.sort()
    tables, cur = [], []
    for r in rows:
        if cur and r[0] - cur[-1][0] <= GAP:
            cur.append(r)
        else:
            cur = [r]
            tables.append(cur)
    tid = {}
    for i, t in enumerate(tables):
        for r in t:
            tid[r[0]] = 'T%02d_%08x' % (i, t[0][0])
    print('image dwords into original .text: %d (listed %d, unlisted code pointers %d = entry-target %d + neighbour-in-table %d, noise %d)'
          % (in_listed + len(rows) + noise, in_listed, len(rows), nent, nnb, noise))
    print('unlisted entry pointers: %d across %d tables (cluster gap <= 0x%x), %d distinct targets'
          % (len(rows), len(tables), GAP, len({r[1] for r in rows})))
    for t in tables:
        print('  %s %-6s 0x%08x..0x%08x n=%d' % (tid[t[0][0]], t[0][2], t[0][0], t[-1][0], len(t)))
    if '--write' not in sys.argv:
        return
    with open(OUT_TSV, 'w', encoding='utf-8', newline='\n') as f:
        f.write('slot\ttarget\tsection\ttable\n')
        for slot, v, n in rows:
            f.write('0x%08x\t0x%08x\t%s\t%s\n' % (slot, v, n, tid[slot]))
    L = ['// GENERATED by re/tools/image/codeptr_unlisted.py --write (CODEPTR-FAIL-CLOSED). Do not edit.',
         '// Image dwords that point at an original function entry and have no row in CODEPTR_IMAGE.tsv / CODEPTR_SLOTS.tsv /',
         '// CODEPTR_EXTRA.tsv: %d slots in %d tables, %d distinct targets (re/tools/image/CODEPTR_UNLISTED.tsv).' %
         (len(rows), len(tables), len({r[1] for r in rows})),
         '// Consumer: Compat/PortTopCodePtr.cpp. Each slot becomes a stop thunk that exits with the target RVA, only when',
         '// the image dword still equals the target. A slot named by a listed row (a later merge adds rows) is not here.',
         '#define PORTTOP_CODEPTR_UNL_SLOTS %d' % len(rows),
         '#define PORTTOP_CODEPTR_UNL_TARGETS %d' % len({r[1] for r in rows}),
         '#ifdef CP_UNL_TARGET']
    L += ['CP_UNL_TARGET(0x%08x)' % t for t in sorted({r[1] for r in rows})]
    L += ['#endif', '#ifdef CP_UNL']
    L += ['CP_UNL(0x%08x, 0x%08x)   // %s' % (slot, v, tid[slot]) for slot, v, n in rows]
    L.append('#endif')
    with open(OUT_INC, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(L) + '\n')
    print('wrote', OUT_TSV, 'and', OUT_INC)


if __name__ == '__main__':
    main()
