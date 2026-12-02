## gates_c2/H_DEF.log: default exe, combined 062472ae7
raw sha256 5ff7d232a16e1cd5f6605b6e761150c999fc751bc6dc8b8fcec9fe6c9e8d3ca6
  178: Milestone B16: standalone RVA thunks — map_text=1 map_scale=1 scale_ok=1 thunks=3/3 (f40=1 30b0=1 2c60=1; 0x0042b8b0 / 0x0042b8c0 / 0x0042d5a0 called directly, no thunk)
  179: Milestone B16: MenuChromeShellA ready = YES (real MASHED menu chrome via the B15 bridge)
  279: B17-SUMMARY reached-main-loop chrome=YES thunks=3/3

## gates_h/H_DEF.log: default exe, head + fix
raw sha256 ceb7ee86013c9d2139fdf5ed96b7845f155e75ec4a00d25c6f030481c2efdbbf
  180: Milestone B16: standalone RVA thunks — map_text=1 map_scale=1 scale_ok=1 thunks=3/3 (f40=1 30b0=1 2c60=1; 0x0042b8b0 / 0x0042b8c0 / 0x0042d5a0 called directly, no thunk)
  181: Milestone B16: MenuChromeShellA ready = YES (real MASHED menu chrome via the B15 bridge)
  281: B17-SUMMARY reached-main-loop chrome=YES thunks=3/3

## arms/RO_RFWA-c1.log: knob trap-1 RO_RFWA, object build of 841d8a609 (before the 0x0042d5a0 routing: exercises the INFO path)
raw sha256 29546578d55a196411d2e6d3c58bb99565b4cc0cf07e5825f01498e75a72f529
  20: [code-trap] self-test exe-data     0x01064D3C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01064D3C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  292: [ORIG_TOP] [B16] MapRange 0x00420000+0x60000: 15 own-image pages below the B17 pad left at their section protection, 0 disagree with their section (first 0x00000000 live 0x0 characteristics 0x00000000)
  293: [code-trap] B16 probe 0x0042D5A0: handler at head 1, resumed 1, seh 0, kind execute-exe-data va 0x0042D5A0
  294: [ORIG_TOP] [B16] INFO: B16 REFUSED 0x0042D5A0 in .data (characteristics 0xC0000040, no MEM_EXECUTE; page protect 0x4; DEP on; NX_COMPAT 1; a probe call faulted and the code trap named it: execute-exe-data 0x0042D5A0) -> 000A87C0, B17 pad starts 0x0042E2C0
  298: Milestone B16: standalone RVA thunks — map_text=1 map_scale=1 scale_ok=1 thunks=3/4 (d5a0=0 f40=1 30b0=1 2c60=1; 0x0042b8b0 / 0x0042b8c0 called directly, no thunk)
  299: Milestone B16: MenuChromeShellA ready = NO (missing dependency — see flags above)
  403: B17-SUMMARY reached-main-loop chrome=NO thunks=3/4
  614: [RWC_CORE] AV at 00454A20 (exe+0x444A20) write 00454A20; eax 00000009 ecx 098D2E90 edx 00000500 ebx 00000000 esi 00000001 edi 005F9A00 esp 0156FE40
  658: [code-trap] execute original 0x00454A20 slot 0x005F9A00 via "call [edi]" ret 000781C4 (ddk_c1.exe+0x681C4) esp 0156FE40; exit

## arms/RO_RFWA-c2.log: knob trap-1 RO_RFWA, object build of 062472ae7 (combined, final)
raw sha256 9352bd34bd23ecefd313ed60ab49214cb14a28c3d4e473dd2bfa76aea25951dc
  20: [code-trap] self-test exe-data     0x01064D3C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01064D3C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  292: [ORIG_TOP] [B16] MapRange 0x00420000+0x60000: 15 own-image pages below the B17 pad left at their section protection, 0 disagree with their section (first 0x00000000 live 0x0 characteristics 0x00000000)
  296: Milestone B16: standalone RVA thunks — map_text=1 map_scale=1 scale_ok=1 thunks=3/3 (f40=1 30b0=1 2c60=1; 0x0042b8b0 / 0x0042b8c0 / 0x0042d5a0 called directly, no thunk)
  297: Milestone B16: MenuChromeShellA ready = YES (real MASHED menu chrome via the B15 bridge)
  401: B17-SUMMARY reached-main-loop chrome=YES thunks=3/3
  612: [RWC_CORE] AV at 00454A20 (exe+0x444A20) write 00454A20; eax 00000009 ecx 0EC07948 edx 00000500 ebx 00000000 esi 00000001 edi 005F9A00 esp 0156FE40
  656: [code-trap] execute original 0x00454A20 slot 0x005F9A00 via "call [edi]" ret 000781C4 (ddk_c2.exe+0x681C4) esp 0156FE40; exit

## arms/RO_RFWA-s0.log: knob trap-1 RO_RFWA, the stack's own object build of bec7f83df (baseline, no fix)
raw sha256 e46f839f3909e4d032bf3a706a9a21f8bdb4e86f2b1d0b316af9c67cf74286dd
  20: [code-trap] self-test PASS (0 of 6 checks failed)
  291: [ORIG_TOP] [B16] thunk 0x0042B8B0 -> 001D5100 refused: inside the exe's own sections (B17 pad starts 0x0042C2C0); STOP: a call of this RVA would run exe data (fail-closed)
  292: [ORIG_TOP] [B16] thunk 0x0042B8C0 -> 001D50F0 refused: inside the exe's own sections (B17 pad starts 0x0042C2C0); STOP: a call of this RVA would run exe data (fail-closed)
  297: Milestone B16: standalone RVA thunks — map_text=1 map_scale=1 scale_ok=1 thunks=4/6 (b8b0=0 b8c0=0 d5a0=1 f40=1 30b0=1 2c60=1)
  298: Milestone B16: MenuChromeShellA ready = NO (missing dependency — see flags above)
  402: B17-SUMMARY reached-main-loop chrome=NO thunks=4/6
  613: [RWC_CORE] AV at 00454A20 (exe+0x444A20) write 00454A20; eax 00000009 ecx 0EC08A70 edx 00000500 ebx 00000000 esi 00000001 edi 005F9A00 esp 0156FE40
  657: [code-trap] execute original 0x00454A20 slot 0x005F9A00 via "call [edi]" ret 000781C4 (ddk_stack_bec7f83df.exe+0x681C4) esp 0156FE40; exit

## arms/RO_RFWA-h1.log: knob trap-1 RO_RFWA, object build of c80fd9610 (head + fix)
raw sha256 452407eb4abab8b4cba0080ed5bcb4ed411f24cd1a41fa29a70e4d51502032e6
  20: [code-trap] self-test exe-data     0x01063CFC: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01063CFC ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  292: [ORIG_TOP] [B16] MapRange 0x00420000+0x60000: 14 own-image pages below the B17 pad left at their section protection, 0 disagree with their section (first 0x00000000 live 0x0 characteristics 0x00000000)
  296: Milestone B16: standalone RVA thunks — map_text=1 map_scale=1 scale_ok=1 thunks=3/3 (f40=1 30b0=1 2c60=1; 0x0042b8b0 / 0x0042b8c0 / 0x0042d5a0 called directly, no thunk)
  297: Milestone B16: MenuChromeShellA ready = YES (real MASHED menu chrome via the B15 bridge)
  401: B17-SUMMARY reached-main-loop chrome=YES thunks=3/3
  612: [ORIG_TOP] rva 0x00559EE0: race-load stop (PORT-OT-RACE), call 1, callers 0x0047d080, return 00032EA4, exits
  613: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00559EE0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 00032EA4
