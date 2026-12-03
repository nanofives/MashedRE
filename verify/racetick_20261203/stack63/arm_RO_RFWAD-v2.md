# RO_RFWAD-v2 (RACE-TICK-STACK-63): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-63_data/exes/ddk_clean_ad4d8c56c.exe = object build of ad4d8c56c, clean build (sha256 f4c86ea0ea6402603ded5dcb6f809b21363773c93e439200c53783d56b4d980a)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3339, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: 43 (verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWAD.tsv: 44 rows by the table rule, 0x0040d110 runs its bound body on RFWAD; census RO_RFWAD-y1 on the same exe; was 41 in run 62 x4, +2 = the CRT hand stand-ins printf 0x004a2cbd and acos 0x004a3384 now listed; vs2022-lib rows 0, the qhull lib rules are not on this tree)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 1
  11: [code-trap] partial: 0x00401000..0x00441FFF (65 pages) is exe image below the B17 pad 0x00441B00, not trapped
  12: [code-trap] armed: 0x00442000..0x005CBFFF (394 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 394/394
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00442000: faulted 1 kind execute va 0x00442000 slot 0x01078578 (want 0x01078578) ret 001FEC34 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01078578 (want 0x01078578) ret 001FEC34 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01078578; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107857C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107857C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  294: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  295: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  669: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  671: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  686: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x005B1260 (DAT_006904e8 = 1, DAT_006904ec = 1); the exe has no body for it. Return address 000840F9
full-run ref1 compare: fd_ref1_RO_RFWAD-v2.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-v2_aligned.md
