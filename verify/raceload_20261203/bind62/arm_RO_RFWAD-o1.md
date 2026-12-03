# RO_RFWAD-o1 (RACE-BIND-62): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_ff2545fd1.exe = object build of ff2545fd1, clean build (sha256 82cfc1fa46d9fc1f31d3cdebea310b75e1a79571f44958b7b5939d942fd5a7f1)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 0, 'tick': None, 'reached': False, 'witness': []}
own-image data pages executable: no (measured: B16-GUARD-SECTION-CLASS MapRange fix in the tree, execute-exe-data trap kind armed)
placeholders on path: inventory pending (rule 46; verify/raceload_20261203/placeholders/PLACEHOLDERS_RFWA.tsv not committed yet)
end-of-load path: 0x0040d110 executed (MASHED_OT_RL_D110=1)
stop/trap/AV lines: 2
  11: [code-trap] partial: 0x00401000..0x00441FFF (65 pages) is exe image below the B17 pad 0x00441AC0, not trapped
  12: [code-trap] armed: 0x00442000..0x005CBFFF (394 pages) PAGE_NOACCESS, was 0x8; mode 1 (report the first trap, exit)
  13: [code-trap] self-test pages PAGE_NOACCESS 394/394
  14: [code-trap] self-test read         0x00500000: faulted 1 kind read va 0x00500000 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  15: [code-trap] self-test write        0x00500004: faulted 1 kind write va 0x00500004 slot none 0x00000000 (want 0x00000000) ret 00000000 ok
  16: [code-trap] self-test execute      0x00442000: faulted 1 kind execute va 0x00442000 slot 0x01078538 (want 0x01078538) ret 001FEBA4 ok
  17: [code-trap] self-test execute-null 0x00000000: faulted 1 kind execute-null va 0x00000000 slot 0x01078538 (want 0x01078538) ret 001FEBA4 ok
  18: [code-trap] carved page 0x005CB000 (RWX, 0xCC-filled) for a B16 thunk
  19: [code-trap] self-test breakpoint   0x005CB010: faulted 1 kind execute va 0x005CB010 slot 0x01078538; page restored 1 ok
  20: [code-trap] self-test exe-data     0x0107853C: page protect 0x4 DEP 1 faulted 1 kind execute-exe-data va 0x0107853C ok
  21: [code-trap] self-test PASS (0 of 7 checks failed)
  294: [code-trap] carved page 0x00472000 (RWX, 0xCC-filled) for a B16 thunk
  295: [code-trap] carved page 0x00473000 (RWX, 0xCC-filled) for a B16 thunk
  644: [RWC_CORE] AV at 0057C210 (exe+0x56C210) write 0057C210; eax 0057C210 ecx 1233C5C0 edx 10608E28 ebx 0063FB90 esi 00000000 edi 10608E28 esp 0156FCF4
  688: [code-trap] execute original 0x0057C210 slot ? via "call rel32 -> tail-jump chain" ret 000125BD (ddk_clean_ff2545fd1.exe+0x25BD) esp 0156FCF4; exit
full-run ref1 compare: fd_ref1_RO_RFWAD-o1.md
anchor-aligned ref1 compare: fd_ref1_RO_RFWAD-o1_aligned.md
