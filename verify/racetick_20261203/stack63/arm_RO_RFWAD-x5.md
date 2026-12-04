# RO_RFWAD-x5 (RACE-TICK-STACK-63): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-63_data/exes/ddk_clean_b3c397cc6.exe = object build of b3c397cc6, clean build (sha256 06e4e50f19267501859d33e2624ee8ef9390ff70527ef713aba1f614b193e655)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3339, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: 42 (verify/racetick_20261203/stack63/PLACEHOLDERS_RFWAD_b3c397cc6.tsv: 43 rows by the table rule, 0x0040d110 runs its bound body; census RO_RFWAD-z4 on the same exe; qhull entered 0). Demoted binds bound in this exe: none (0x00407be0, 0x00538d60, 0x00539ec0 are named stops; no PortTop_Bound_ symbol for them in the map)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 2
  11: [code-trap] armed: 0x00401000..0x005CBFFF (459 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  12: [code-trap] self-test pages PAGE_NOACCESS 459/459
  13: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  14: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test execute      0x00401000: faulted 1 kind execute va 0x00401000 slot 0x01A78578 (want 0x01A78578) ret 001FF864 ok
  16: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01A78578 (want 0x01A78578) ret 001FF864 ok
  17: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  18: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01A78578; page restored 1 ok
  19: [code-trap] self-test exe-data     0x01A7857C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01A7857C ok
  20: [code-trap] self-test PASS (0 of 7 checks failed)
  289: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  290: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  664: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  666: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  667: [ORIG_TOP] rva 0x00538D60: race-load stop (PORT-OT-RACE), call 1, callers 0x00538c80, return 00077461, exits
  668: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00538D60 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 00077461
full-run ref1 compare: fd_ref1_RO_RFWAD-x5.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-x5_aligned.md
