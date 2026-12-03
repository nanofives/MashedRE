# RO_RFWASR-e1 (REPLAY-SIMRETURN-COMPARE-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/REPLAY-SIMRETURN-COMPARE-62_data/exes/ddk_clean_dce52ee7c.exe = object build of dce52ee7c, clean build (sha256 7080153e638aa588f551e58e879b5b64af4fdd5f3f4e18e6bbfce3580847168e)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 22196, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
stop/trap/AV lines: 1
  11: [code-trap] partial: 0x00401000..0x00431FFF (49 pages) is exe image below the B17 pad 0x004313C0, not trapped
  12: [code-trap] armed: 0x00432000..0x005CBFFF (410 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 410/410
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00432000: faulted 1 kind execute va 0x00432000 slot 0x01067E38 (want 0x01067E38) ret 001F1864 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01067E38 (want 0x01067E38) ret 001F1864 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01067E38; page restored 1 ok
  20: [code-trap] self-test exe-data     0x01067E3C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x01067E3C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  294: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  295: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  619: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  621: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  625: [RWC_CORE] AV at 00049F5E (exe+0x39F5E) read 00000004; eax 00000000 ecx 00000080 edx 01794418 ebx 00000000 esi 00000004 edi 14181511 esp 0156FE3C
full-run ref1 compare: fd_ref1_RO_RFWASR-e1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWASR-e1_aligned.md
