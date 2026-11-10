"""HUDINIT-B (L-111 step 1, chain 2 of 0x00427ca0): BINDINGS.tsv rows for the 0x00427ca0 body on its matched source under
MASHED_ORIG_TOP with MASHED_ORIG_TOP_RWMOD=1, the brush create 0x00556d70 and its callees, and 0x00556cc0.

Base chain = update_bindings_hudinit_a.py (the tip of orch/HUDINIT-A: update_bindings_tripool.py, then the HUDINIT-A rows).
Then this row's FIXED rows, then the APPEND notes.

usage: py -3.12 verify/portorigtop_20261109/update_bindings_hudinit_b.py [--check-base]
  --check-base  run the base chain only, compare with the file as it was, restore it; exit 1 when they differ.
"""
import os, subprocess, sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
TOP = os.path.join(os.path.dirname(HERE), 'porttop_20261108')
TSV = os.path.join(TOP, 'BINDINGS.tsv')
T = 'HUDINIT-B: '
EV = ' (verify/portorigtop_20261109/RESULT_HUDINIT-B.md)'
HUD = 0x00427ca0

FIXED = {  # rva -> (name or None, kind, symbol, note, level, caller)
    HUD: (None, 'matched', 'FUN_00427ca0 (via PortTop_00402750_Call00427ca0)',
          T + 'Match/MatchS06_00427ca0.cpp = re/match/s06/00427ca0.c (100%, relocheck OK), its exe callees now bound by name '
          '(0x00552b60 PortTop_FontSysInit_00552b60, 0x00556cc0 Orig_00556cc0, 0x00556d70 Orig_00556d70, 0x00556e90 and '
          '0x00427880 stand-ins, 0x0042a6b0 FUN_0042a6b0). The selector PortTop_00402750_Call00427ca0 '
          '(Match/PortTop_00552b60.cpp) runs it with MASHED_ORIG_TOP_RWMOD=1, the stand-in PortTop_StandIn04E_00427ca0 '
          'otherwise' + EV, 2, 0x00402750),
    0x00556cc0: ('SetDat00912a20', 'matched', 'Orig_00556cc0', T + 'Match/PortTop_00556cc0.cpp = re/match/s24/00556cc0.c '
                 '(BYTE-IDENTICAL 10 B): DAT_00912a20 = the fgdc20.txd dictionary. ORIGTOP-ONLY DUP-IN-TARGET vs the hand '
                 'SetDat00912a20 (Frontend/BatchAA_s3.cpp, both targets), so no hand body runs on the knob path' + EV,
                 3, HUD),
    0x00556d70: (None, 'matched', 'Orig_00556d70', T + 'Match/PortTop_00556d70.cpp = re/match/rwl05/00556d70.c '
                 '(BYTE-IDENTICAL 195 B, relocheck OK 5/5): brush create, one 0x78-byte entry from DAT_00912a00 through '
                 'RwGlobals +0x118' + EV, 3, HUD),
    0x00557110: (None, 'matched', 'Orig_00557110', T + 'Match/PortTop_00557110.cpp = re/match/s24/00557110.c '
                 '(BYTE-IDENTICAL 169 B, relocheck OK 4/4). ORIGTOP-ONLY CROSS-TARGET vs .asi-only Util/PromoLoop_sessionB.cpp'
                 + EV, 4, 0x00556d70),
    0x00556e90: (None, 'stand-in', 'PortTop_StandInHIB_00556e90', T + 'Match/PortTop_StandInsHIB.cpp (logs, returns 0). '
                 're/match/s24/00556e90.c is 97.5%: 35 differing bytes, integer moves scheduled across x87 instructions, '
                 'outside L-115 (SIB order only). Brush colours stay zero' + EV, 3, HUD),
    0x00427880: (None, 'stand-in', 'PortTop_StandInHIB_00427880', T + 'Match/PortTop_StandInsHIB.cpp (logs, returns 0): the '
                 'font-file loader, chain C (its callee 0x00554390 is 33.5%). DAT_0067d838 stays 0' + EV, 3, HUD),
}

APPEND = {  # rva -> text appended to the existing note
    0x0042a6b0: ' ' + T + 'also called by the matched 0x00427ca0 (fgdc20.txd -> 0x00556cc0)' + EV,
    0x004c5a60: ' ' + T + 'also named by the matched 0x00556d70, on the +0x68 != 0 branch the zeroed entry never takes' + EV,
    0x00556e40: ' ' + T + 'the four handles 0x0067d83c..0x0067d848 are built by the matched 0x00427ca0 now, and the RWMOD '
                'boot takes the matched branch for each' + EV,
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
    subprocess.check_call([sys.executable, os.path.join(HERE, 'update_bindings_hudinit_a.py')])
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
