# RO_RFWAD-n1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_d3bdcbd39.exe = object build of d3bdcbd39, clean build (sha256 d8ce5ddea86051a7b4ae796394d1cb99b95153963e6bbb84629c65a9318dbc4e)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 0, 'tick': None, 'reached': False, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 2
  11: [code-trap] partial: 0x00401000..0x00441FFF (65 pages) is exe image below the B17 pad 0x00441AC0, not trapped
  12: [code-trap] armed: 0x00442000..0x005CBFFF (394 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 394/394
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00442000: faulted 1 kind execute va 0x00442000 slot 0x01078538 (want 0x01078538) ret 001FE8A4 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01078538 (want 0x01078538) ret 001FE8A4 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01078538; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107853C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107853C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  294: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  295: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  632: [ORIG_TOP] rva 0x005C24E0: race-load stop (PORT-OT-RACE), call 1, callers 0x0053dea0, return 002B17D6, exits
  633: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x005C24E0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 002B17D6
full-run ref1 compare: fd_ref1_RO_RFWAD-n1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-n1_aligned.md
