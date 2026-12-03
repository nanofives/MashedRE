# RO_RFWAD-s1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_6d89772f9.exe = object build of D:/MashedWT/RACE-BIND-62_data/arms/RO_RFWAD-s1, clean build (sha256 3b75c2d0c70cce13f0956138b72b6c5b83d0233b0abbb8020d313bb504137954)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3339, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: yes (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 2
  11: [code-trap] partial: 0x00401000..0x00441FFF (65 pages) is exe image below the B17 pad 0x00441B00, not trapped
  12: [code-trap] armed: 0x00442000..0x005CBFFF (394 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 394/394
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00442000: faulted 1 kind execute va 0x00442000 slot 0x01078578 (want 0x01078578) ret 001FEBD4 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01078578 (want 0x01078578) ret 001FEBD4 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01078578; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107857C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107857C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  294: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  295: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  669: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  671: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  686: [ORIG_TOP] rva 0x005AA180: race-load stop (RACE-BIND-C4-BULK), call 1, callers 0x005a9ff0, return 0023E914, exits
  687: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x005AA180 (DAT_006904e8 = 1, DAT_006904ec = 1); the exe has no body for it. Return address 0023E914
full-run ref1 compare: fd_ref1_RO_RFWAD-s1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-s1_aligned.md
