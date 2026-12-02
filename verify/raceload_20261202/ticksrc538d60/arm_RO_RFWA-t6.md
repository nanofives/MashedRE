# RO_RFWA-t6 (RACE-TICK-SRC-00538D60): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/ddk_6.exe = object build of d25d39ccc (sha256 bab4dcf015888dd3a5c7df8843288b5076b9ba29868b7349e95ecedfd6a3f65f)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
stop/trap/AV lines: 2
  607: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  609: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  611: [ORIG_TOP] rva 0x00559EE0: race-load stop (PORT-OT-RACE), call 1, callers 0x0047d080, return 00032EA4, exits
  612: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00559EE0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 00032EA4
race ticks completed: 0 (the stop is inside the first call of the bound race frame 0x004111c0)
full-run ref1 compare: fd_ref1_RO_RFWA-t6.md
