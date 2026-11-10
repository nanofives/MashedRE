"""HUDINIT-A (L-111 step 1, chain 1 of 0x00427ca0): BINDINGS.tsv rows for the Rt2d open 0x00552b60 and its callees on exe
bodies under MASHED_ORIG_TOP with MASHED_ORIG_TOP_RWMOD=1, and the 0x00427ca0 call-site selector.

Base chain = the updater tip on orch/integration 3f1efb22b: update_bindings_tripool.py (update_bindings_powerupinit_a.py,
then the RENDER-2 FIXED rows of update_bindings_otrender2.py, then the TRIPOOL rows). Then this row's FIXED rows, then
the APPEND notes.

usage: py -3.12 verify/portorigtop_20261109/update_bindings_hudinit_a.py [--check-base]
  --check-base  run the base chain only, compare with the file as it was, restore it; exit 1 when they differ.
                Run it on a tree whose Match/PortTop_00402750.cpp is orch/integration's (update_bindings_top04e.py re-reads
                that file's callee #defines, and this step renames the 0x00427ca0 one).
"""
import importlib.util, os, subprocess, sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
TOP = os.path.join(os.path.dirname(HERE), 'porttop_20261108')
TSV = os.path.join(TOP, 'BINDINGS.tsv')
T = 'HUDINIT-A: '
EV = ' (verify/portorigtop_20261109/RESULT_HUDINIT-A.md)'
RW = ', run only with MASHED_ORIG_TOP_RWMOD=1'
OPEN = 0x00552b60

FIXED = {  # rva -> (name or None, kind, symbol, note, level, caller)
    0x00427ca0: (None, 'stand-in', 'PortTop_00402750_Call00427ca0 -> PortTop_StandIn04E_00427ca0',
                 'PORT-TOP-04E: Match/PortTop_00402750_Pieces.cpp (logs its first call, returns 0). ' + T + 'the call site in '
                 'the matched 0x00402750 binds to the selector PortTop_00402750_Call00427ca0 (Match/PortTop_00552b60.cpp): with '
                 'MASHED_ORIG_TOP_RWMOD=1 it runs the Rt2d open 0x00552b60(0), the body\'s first call, then the stand-in; without '
                 'it the stand-in only. The body swaps in HUDINIT-B' + EV, 2, 0x00402750),
    OPEN: ('FontSys_InitSeq', 'matched', 'Orig_00552b60 (via PortTop_FontSysInit_00552b60)',
           T + 'Match/PortTop_00552b60.cpp = re/match/s24/00552b60.c (BYTE-IDENTICAL 45 B, relocheck OK). The entry keeps the '
           'camera argument the tail jmp at 0x00552b88 hands to 0x00552a60' + RW + '. Owner of the Rt2d globals '
           '0x00912500..0x0091320c and the freelist headers 0x007dc77c..0x007dc887 in the exe' + EV, 3, 0x00427ca0),
    0x00557250: ('FontSys_InitDataPools', 'matched', 'Orig_00557250', T + 'Match/PortTop_00557250.cpp = re/match/s24/00557250.c '
                 '(BYTE-IDENTICAL 83 B): freelists 0x007dc864 -> DAT_00912a34, 0x007dc840 -> DAT_00912a38' + EV, 4, OPEN),
    0x005540d0: ('FontCanvas_Init', 'matched', 'Orig_005540d0', T + 'Match/PortTop_005540d0.cpp = re/match/rwl04/005540d0.c '
                 '(BYTE-IDENTICAL 122 B): freelist 0x007dc77c -> DAT_00912a24, one entry through RwGlobals +0x118 -> '
                 'DAT_00912a28, 0x00553f40 twice' + EV, 4, OPEN),
    0x00556d20: ('FontSys_InitBuffers', 'matched', 'Orig_00556d20', T + 'Match/PortTop_00556d20.cpp = re/match/rwl05/00556d20.c '
                 '(BYTE-IDENTICAL 73 B): RwGlobals +0x108 0x2400 bytes -> DAT_00912a04, freelist 0x007dc7e8 (0x78-byte '
                 'entries) -> DAT_00912a00' + EV, 4, OPEN),
    0x00555360: (None, 'port', 'PortTop_Port_00555360', T + 'Match/PortTop_00555360.cpp: port body written from '
                 're/match/s24/00555360.c (94.4%, residual = the three failed-check returns, not the L-115 class, so the source '
                 'does not run): freelists 0x007dc7a0 -> DAT_00912a08, 0x007dc7c4 -> DAT_00912a14, path buffer DAT_00912a0c '
                 '"fonts\\\\", index table 0x00912700, DAT_00912a1c = DAT_00912a20 = RwTexDictionaryCreate() (librw), '
                 'DAT_00913100 = the 0x00555910 stand-in' + EV, 4, OPEN),
    0x005571e0: ('FontSys_InitFontPool', 'matched', 'Orig_005571e0', T + 'Match/PortTop_005571e0.cpp = re/match/s24/005571e0.c '
                 '(BYTE-IDENTICAL 49 B): freelist 0x007dc81c -> DAT_00912a2c' + EV, 4, OPEN),
    0x00552c10: ('FontSys_InitRenderState', 'matched', 'Orig_00552c10', T + 'Match/PortTop_00552c10.cpp = '
                 're/match/s24/00552c10.c (BYTE-IDENTICAL 254 B): matrix stack 0x00912a84 ([0] = RwMatrixCreate), 0x00912a44, '
                 '0x00912500. ORIGTOP-ONLY CROSS-TARGET vs .asi-only HUD/FontCtx.cpp' + EV, 4, OPEN),
    0x00552a60: ('FontSys_SetActiveCamera', 'matched', 'Orig_00552a60', T + 'Match/PortTop_00552a60.cpp = '
                 're/match/s24/00552a60.c (BYTE-IDENTICAL 236 B). Camera 0 on this path: DAT_00912c0c = 0, returns 0' + EV,
                 4, OPEN),
    0x00552b50: (None, 'matched', 'Orig_00552b50', T + 'Match/PortTop_00552b50.cpp = re/match/s24/00552b50.c (new source, '
                 'BYTE-IDENTICAL 6 B, relocheck OK 1/1): jmp dword ptr [0x00912c58]. Installed at camera +0x1c only for a '
                 'non-zero camera, so not called on this path' + EV, 5, 0x00552a60),
    0x00552750: ('FontCtx_ResetTransform', 'matched', 'Orig_00552750', T + 'Match/PortTop_00552750.cpp = '
                 're/match/s24/00552750.c (BYTE-IDENTICAL 238 B). ORIGTOP-ONLY CROSS-TARGET vs .asi-only HUD/TextCluster.cpp'
                 + EV, 5, 0x00552c10),
    0x00553f40: ('FontGlyph_UploadData', 'matched', 'Orig_00553f40', T + 'Match/PortTop_00553f40.cpp = '
                 're/match/rwl04/00553f40.c (BYTE-IDENTICAL 205 B): one 0x005c4ad0 list for the 0x005540d0 node' + EV,
                 5, 0x005540d0),
    0x005c4ad0: (None, 'port', 'PortTop_Port_005c4ad0', T + 'Match/PortTop_005c4ad0.cpp: port body written from '
                 're/match/s28/005c4ad0.c (96.7%, ops 100%, residual = register allocation, not the L-115 class, so the source '
                 'does not run): RwGlobals +0x108 header {list, 0, 0x14, count} and list' + EV, 6, 0x00553f40),
    0x005c4c60: (None, 'stand-in', 'PortTop_StandInHIA_005c4c60', T + 'Match/PortTop_StandInsHIA.cpp (logs, returns 0): '
                 're/match/s28/005c4c60.c is 93.0%; 0x00553f40 calls it only for a node with a non-zero count, and the only '
                 'node on this path has 0' + EV, 6, 0x00553f40),
    0x0055deb0: (None, 'stand-in', 'PortTop_StandInHIA_0055deb0', T + 'Match/PortTop_StandInsHIA.cpp (logs, returns 0): no '
                 'matched source; 0x00553f40 calls it only for +0x4 == -1 inside a test that needs +0x4 != -1' + EV,
                 6, 0x00553f40),
    0x004cc9e0: ('thunk_FUN_004cc820', 'matched', 'Orig_004cc9e0', T + 'Match/PortTop_004cc9e0.cpp = '
                 're/match/rwl01/004cc9e0.c (BYTE-IDENTICAL 5 B): jmp 0x004cc820' + EV, 5, 0x00557250),
    0x004cc820: ('RwFreeListCreate', 'port', 'PortTop_RwFreeListCreate_004cc820', T + 'Match/PortTop_004cc820.cpp: port '
                 'body onto the exe freelist (RwGlobals +0x118 / +0x11c, one allocation per entry): header +0x0 rounded '
                 'entry size, +0x4, +0x8, +0xc alignment, +0x10 empty block list, +0x18 2 / 3. re/match/rwl01/004cc820.c is '
                 '74.5% and does not run. Deviations, no reader on this path: no block preallocation, no link into '
                 'DAT_007d45cc (BSS in the exe)' + EV, 6, 0x004cc9e0),
    0x004c5890: ('RwTexDictionaryCreate', 'bound', 'MashedRw_TexDictionaryCreate_004c5890', T + 'LibRw/RwApiBind.cpp: '
                 'RwTexDictionaryCreate -> rw::TexDictionary::create. librw owns the exe\'s dictionaries (lead decision for '
                 'HUDINIT-A); no RW 3.x-layout dictionary' + EV, 5, 0x00555360),
    0x00555910: (None, 'stand-in', 'PortTop_StandInHIA_00555910', T + 'Match/PortTop_StandInsHIA.cpp (logs, returns 0): the '
                 'font-file reader 0x00555360 stores at 0x00913100. re/match/s24/00555910.c is 100%, its callees are the '
                 'font-read chain (HUDINIT-C). Not called on this path' + EV, 5, 0x00555360),
}

APPEND = {  # rva -> text appended to the existing note
    0x004c57a0: ' ' + T + 'also called by the matched 0x00552c10 (Rt2d open, matrix stack [0])' + EV,
    0x005c4d30: ' ' + T + 'also named by the matched 0x00553f40, on a branch that cannot run there' + EV,
    0x004d7ff0: ' ' + T + 'also called by the 0x005c4ad0 port body on a failed malloc' + EV,
    0x004d8480: ' ' + T + 'also called by the 0x005c4ad0 port body on a failed malloc' + EV,
}


def load(name):
    spec = importlib.util.spec_from_file_location(name, os.path.join(HERE, name + '.py'))
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


def apply(table, append=None):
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
    for rva, extra in (append or {}).items():
        r = idx[rva]
        if T not in r[4]:
            r[4] += extra
    open(TSV, 'w', encoding='utf-8', newline='\n').write('\n'.join([head] + ['\t'.join(r) for r in rows]) + '\n')
    return rows


def main():
    check = '--check-base' in sys.argv
    before = open(TSV, 'rb').read()
    subprocess.check_call([sys.executable, os.path.join(HERE, 'update_bindings_tripool.py')])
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
