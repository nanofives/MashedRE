# RO_RFWADSR-hw1 (REPLAY-SIMRETURN-COMPARE-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/exes/ddk_clean_8691b82b7.exe = object build of 8691b82b7, clean build (sha256 5b305c7a78ffec2baeb158118d29d211eb11d0cd8d9d1434659e275fabf780bf)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 22196, 'fails': 0}
race {'kind': 'race', 'n': 3339, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
stop/trap/AV lines: 1
  11: [code-trap] partial: 0x00401000..0x00443FFF (67 pages) is exe image below the B17 pad 0x00443B00, not trapped
  12: [code-trap] armed: 0x00444000..0x005CBFFF (392 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 392/392
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00444000: faulted 1 kind execute va 0x00444000 slot 0x0107A578 (want 0x0107A578) ret 001FEC44 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x0107A578 (want 0x0107A578) ret 001FEC44 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x0107A578; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107A57C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107A57C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  297: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  298: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  672: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  674: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  691: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x005B1260 (DAT_006904e8 = 1, DAT_006904ec = 1); the exe has no body for it. Return address 000840F9
full-run ref1 compare: fd_ref1_RO_RFWADSR-hw1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWADSR-hw1_aligned.md
