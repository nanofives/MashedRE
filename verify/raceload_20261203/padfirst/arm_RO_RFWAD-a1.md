# RO_RFWAD-a1 (PAD-FIRST-LINK-LAYOUT): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/PAD-FIRST-LINK-LAYOUT_data/exes/ddk_clean_4f44e463b.exe = object build of 4f44e463b, clean build (sha256 bb445022ff575c2d09227800a9c9e0aaf14f8b3cc22ac12db0fdd04ec7f66227)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3339, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 1
  11: [code-trap] armed: 0x00401000..0x005CBFFF (459 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  12: [code-trap] self-test pages PAGE_NOACCESS 459/459
  13: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  14: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test execute      0x00401000: faulted 1 kind execute va 0x00401000 slot 0x01A78578 (want 0x01A78578) ret 001FEC34 ok
  16: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01A78578 (want 0x01A78578) ret 001FEC34 ok
  17: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  18: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01A78578; page restored 1 ok
  19: [code-trap] self-test exe-data     0x01A7857C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01A7857C ok
  20: [code-trap] self-test PASS (0 of 7 checks failed)
  289: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  290: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  664: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  666: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  681: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x005B1260 (DAT_006904e8 = 1, DAT_006904ec = 1); the exe has no body for it. Return address 000840F9
full-run ref1 compare: fd_ref1_RO_RFWAD-a1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-a1_aligned.md
