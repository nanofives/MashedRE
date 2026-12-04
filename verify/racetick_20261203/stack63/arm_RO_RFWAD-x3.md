# RO_RFWAD-x3 (RACE-TICK-STACK-63): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-63_data/exes/ddk_clean_c3ca47deb.exe = object build of c3ca47deb, clean build (sha256 3670c78ce634d528e239b775bf1363caf6497fe16ab8587387434cd70e25426e)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 22196, 'fails': 0}
race {'kind': 'race', 'n': 3339, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: 43 (verify/racetick_20261203/stack63/PLACEHOLDERS_RFWAD_c3ca47deb.tsv: 44 rows by the table rule, 0x0040d110 runs its bound body; census RO_RFWAD-z2 on the same exe; vs2022-lib (qhull) entered 0)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 1
  11: [code-trap] armed: 0x00401000..0x005CBFFF (459 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  12: [code-trap] self-test pages PAGE_NOACCESS 459/459
  13: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  14: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test execute      0x00401000: faulted 1 kind execute va 0x00401000 slot 0x01A795B8 (want 0x01A795B8) ret 001FFC14 ok
  16: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01A795B8 (want 0x01A795B8) ret 001FFC14 ok
  17: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  18: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01A795B8; page restored 1 ok
  19: [code-trap] self-test exe-data     0x01A795BC: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01A795BC ok
  20: [code-trap] self-test PASS (0 of 7 checks failed)
  289: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  290: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  664: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  666: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  682: [RWC_CORE] STOP: rva 0x0057C3A0 called, no body on the RW core path (kind missing or stop in verify/rwccorerun_20261111/RwCore_Bodies.tsv); exit 0x52570083
full-run ref1 compare: fd_ref1_RO_RFWAD-x3.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-x3_aligned.md
