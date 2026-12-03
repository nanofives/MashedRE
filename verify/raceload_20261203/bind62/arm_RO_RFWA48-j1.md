# RO_RFWA48-j1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_c73bd6ede.exe = object build of c73bd6ede, clean build (sha256 9290011af9c27c36505d17b3efd704cb10a0f0683f6cd74465d1c8d67a643526)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 0, 'fails': 0}
race {'kind': 'race', 'n': 0, 'tick': None, 'reached': False, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)
race anchor reached with the end-of-load path (0x0040d110) not executed
stop/trap/AV lines: 2
  11: [code-trap] partial: 0x00401000..0x0043EFFF (62 pages) is exe image below the B17 pad 0x0043EA00, not trapped
  12: [code-trap] armed: 0x0043F000..0x005CBFFF (397 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 397/397
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x0043F000: faulted 1 kind execute va 0x0043F000 slot 0x01075478 (want 0x01075478) ret 001FD2E4 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01075478 (want 0x01075478) ret 001FD2E4 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01075478; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107547C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107547C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  294: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  295: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  344: [ORIG_TOP] rva 0x00430250: race-load stop (PORT-OT-RACE), call 1, callers 0x0047b280, return 00058AF6, exits
  345: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00430250 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 00058AF6
full-run ref1 compare: fd_ref1_RO_RFWA48-j1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWA48-j1_aligned.md
