# RO_RFWAD-m1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_cf2be3c04.exe = object build of cf2be3c04, clean build (sha256 6bd98b0e252e5a1c2792ad560158fc671c58eede2f0f13caec2b3c8c5aee9d17)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 0, 'tick': None, 'reached': False, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 2
  11: [code-trap] partial: 0x00401000..0x00440FFF (64 pages) is exe image below the B17 pad 0x00440AC0, not trapped
  12: [code-trap] armed: 0x00441000..0x005CBFFF (395 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 395/395
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00441000: faulted 1 kind execute va 0x00441000 slot 0x01077538 (want 0x01077538) ret 001FE8A4 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01077538 (want 0x01077538) ret 001FE8A4 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01077538; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107753C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107753C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  294: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  295: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  632: [ORIG_TOP] rva 0x0053DEA0: race-load stop (PORT-OT-RACE), call 1, callers 0x0053dba0, return 002B144E, exits
  633: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x0053DEA0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 002B144E
full-run ref1 compare: fd_ref1_RO_RFWAD-m1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-m1_aligned.md
