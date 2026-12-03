# RO_RFWA-h1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_1ec339637.exe = object build of 1ec339637, clean build (sha256 21b30c46506c1c47c19c336946b10e4850d7fd7dd964d86f2ca0cd4fc11c2640)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 0, 'fails': 0}
race {'kind': 'race', 'n': 0, 'tick': None, 'reached': False, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)
race anchor reached with the end-of-load path (0x0040d110) not executed
stop/trap/AV lines: 2
  11: [code-trap] partial: 0x00401000..0x00431FFF (49 pages) is exe image below the B17 pad 0x00431480, not trapped
  12: [code-trap] armed: 0x00432000..0x005CBFFF (410 pages) PAGE_NOACCESS, was 0x4; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 410/410
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00432000: faulted 1 kind execute va 0x00432000 slot 0x01067EF8 (want 0x01067EF8) ret 001F3374 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01067EF8 (want 0x01067EF8) ret 001F3374 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01067EF8; page restored 1 ok
  20: [code-trap] self-test exe-data     0x01067EFC: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01067EFC ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  283: [ORIG_TOP] rva 0x00544BF0: race-load stop (PORT-OT-RACE), call 1, callers 0x0048ae00, return 0007BD6C, exits
  284: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00544BF0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 0007BD6C
full-run ref1 compare: fd_ref1_RO_RFWA-h1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWA-h1_aligned.md
