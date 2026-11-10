"""NEARMATCH-555360 (L-111 step 1, L-115 / L-117 = (a)): BINDINGS.tsv rows for 0x00555360 on its unedited 94.4% source as a
near-match body under MASHED_ORIG_TOP with MASHED_ORIG_TOP_RWMOD=1, and the two callees it brings onto the path.

Base chain = update_bindings_hudinit_b.py (the tip of orch/HUDINIT-B). Then this row's FIXED rows, then the APPEND notes.

usage: py -3.12 verify/portorigtop_20261109/update_bindings_nearmatch_555360.py [--check-base]
  --check-base  run the base chain only, compare with the file as it was, restore it; exit 1 when they differ.
"""
import os, subprocess, sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
TOP = os.path.join(os.path.dirname(HERE), 'porttop_20261108')
TSV = os.path.join(TOP, 'BINDINGS.tsv')
T = 'NEARMATCH-555360: '
EV = ' (verify/portorigtop_20261109/RESULT_NEARMATCH-555360.md)'

FIXED = {  # rva -> (name or None, kind, symbol, note, level, caller)
    0x00555360: (None, 'near-match', 'Orig_00555360',
                 T + 'L-115/L-117, byte table RESULT_L115-HUDINIT-PROOFS.md. Match/PortTop_00555360.cpp = the unedited '
                 're/match/s24/00555360.c (94.4%, 55 differing bytes, all explained: return-block layout and its shift, '
                 'two-store order), port axis only, never C4: font freelists 0x00912a08 / 0x00912a14, path 0x00912a0c, index '
                 'table 0x00912700, dictionary 0x00912a1c / 0x00912a20, reader 0x00913100' + EV, 4, 0x00552b60),
    0x004c5890: ('RwTexDictionaryCreate', 'bound', 'MashedRw_TexDictionaryCreate_004c5890',
                 T + 'LibRw/RwApiBind.cpp: RwTexDictionaryCreate -> rw::TexDictionary::create (HUDINIT-A binding, reached now '
                 'from 0x00555360). librw owns the exe dictionaries; no RW 3.x-layout dictionary' + EV, 5, 0x00555360),
    0x00555910: (None, 'stand-in', 'PortTop_StandInNM_00555910',
                 T + 'Match/PortTop_00555360.cpp (logs, returns 0): the font-file reader 0x00555360 stores at 0x00913100, '
                 'not called on this path. re/match/s24/00555910.c is 100%, its callees are the font-read chain (HUDINIT-C)'
                 + EV, 5, 0x00555360),
}

APPEND = {  # rva -> text appended to the existing note
    0x004cc9e0: ' ' + T + 'also called by the near-match 0x00555360 (headers 0x007dc7a0, 0x007dc7c4)' + EV,
}


def apply(table, append):
    lines = open(TSV, encoding='utf-8').read().splitlines()
    head, rows = lines[0], [ln.split('\t') for ln in lines[1:] if ln.strip()]
    idx = {int(r[0], 16): r for r in rows}
    for rva, (name, kind, sym, note, lvl, caller) in table.items():
        r = idx.get(rva)
        if r is None:
            r = ['0x%08x' % rva, name or 'FUN_%08x' % rva, '', '', '', '', '']
            rows.append(r)
            idx[rva] = r
        if name:
            r[1] = name
        r[2], r[3], r[4], r[5], r[6] = kind, sym, note, str(lvl), '0x%08x' % caller
    for rva, extra in append.items():
        r = idx[rva]
        if T not in r[4]:
            r[4] += extra
    open(TSV, 'w', encoding='utf-8', newline='\n').write('\n'.join([head] + ['\t'.join(r) for r in rows]) + '\n')
    return rows


def main():
    check = '--check-base' in sys.argv
    before = open(TSV, 'rb').read()
    subprocess.check_call([sys.executable, os.path.join(HERE, 'update_bindings_hudinit_b.py')])
    if check:
        # the checkout is CRLF under core.autocrlf, the scripts write LF (= the git blob)
        same = open(TSV, 'rb').read() == before.replace(b'\r\n', b'\n')
        open(TSV, 'wb').write(before)
        print('base chain reproduces BINDINGS.tsv byte for byte:', same)
        sys.exit(0 if same else 1)
    rows = apply(FIXED, APPEND)
    print(len(rows), dict(Counter(r[2] for r in rows)))


if __name__ == '__main__':
    main()
