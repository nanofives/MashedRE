# RO_RFWA-k1 (RACE-TICK-BULK-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-TICK-BULK-BIND-62_data/exes/ddk_clean_55506f376.exe = object build of 55506f376, clean build (sha256 194f14b40134e1f7f4ca39d92b9d76297056cc1720ba0b3b4896d1d76ecf9d7c)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
stop/trap/AV lines: 2
  11: [code-trap] partial: 0x00401000..0x0043EFFF (62 pages) is exe image below the B17 pad 0x0043E9C0, not trapped
  12: [code-trap] armed: 0x0043F000..0x005CBFFF (397 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 397/397
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x0043F000: faulted 1 kind execute va 0x0043F000 slot 0x01075438 (want 0x01075438) ret 001FCD74 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01075438 (want 0x01075438) ret 001FCD74 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01075438; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107543C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107543C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  292: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  293: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  636: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  638: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  641: [ORIG_TOP] rva 0x00487DE0: frame-render stop (PORT-TOP-RENDERFRAME-492E90), call 1, callers 0x0040bde0, return 0004F3E3, exits
  642: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00487DE0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 0004F3E3
full-run ref1 compare: fd_ref1_RO_RFWA-k1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWA-k1_aligned.md
placeholders on path: inventory pending (rule 46)
boot: 0x00402750 path in this arm: [ORIG_TOP] 0x00402750 AppInitialiseOnBootup (matched) returned 1
