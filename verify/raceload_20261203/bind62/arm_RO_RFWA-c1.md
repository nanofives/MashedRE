# RO_RFWA-c1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_5320a9f66.exe = object build of 5320a9f66, clean build (sha256 0a1cac49e07d3ef0647d92cebf241dc0b56855abb7d929059fc898fa08d1fb38)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
stop/trap/AV lines: 1
  11: [code-trap] partial: 0x00401000..0x0042DFFF (45 pages) is exe image below the B17 pad 0x0042D300, not trapped
  12: [code-trap] armed: 0x0042E000..0x005CBFFF (414 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 414/414
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x0042E000: faulted 1 kind execute va 0x0042E000 slot 0x01063D78 (want 0x01063D78) ret 001F0A04 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01063D78 (want 0x01063D78) ret 001F0A04 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01063D78; page restored 1 ok
  20: [code-trap] self-test exe-data     0x01063D7C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01063D7C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  293: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  294: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  617: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  619: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  622: [RWC_CORE] STOP: rva 0x004721E0 called, no body on the RW core path (kind missing or stop in verify/rwccorerun_20261111/RwCore_Bodies.tsv); exit 0x52570023
full-run ref1 compare: fd_ref1_RO_RFWA-c1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWA-c1_aligned.md
