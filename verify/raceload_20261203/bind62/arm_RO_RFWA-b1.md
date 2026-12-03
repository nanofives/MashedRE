# RO_RFWA-b1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_33d89abf0.exe = object build of 33d89abf0, clean build (sha256 292f9b088ef156f10cad24299889b1465ffe17c3b110f3a91fa4f6e3c8d907e6)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
stop/trap/AV lines: 1
  11: [code-trap] partial: 0x00401000..0x0042DFFF (45 pages) is exe image below the B17 pad 0x0042D300, not trapped
  12: [code-trap] armed: 0x0042E000..0x005CBFFF (414 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 414/414
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x0042E000: faulted 1 kind execute va 0x0042E000 slot 0x01063D78 (want 0x01063D78) ret 001F0934 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01063D78 (want 0x01063D78) ret 001F0934 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01063D78; page restored 1 ok
  20: [code-trap] self-test exe-data     0x01063D7C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01063D7C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  293: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  294: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  608: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  610: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  612: [RWC_CORE] AV at 0003BF04 (exe+0x2BF04) read 00000018; eax 00000000 ecx 00000000 edx 00000001 ebx 00000000 esi 0063C8D0 edi 00000000 esp 0156FDDC
full-run ref1 compare: fd_ref1_RO_RFWA-b1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWA-b1_aligned.md
