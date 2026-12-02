# RO_RFWA-t1 (RACE-TICK-SRC-00538D60): STOP REPORT, not a score (rule 29: stop lines present)

exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/ddk_1.exe = object build of 606ca2c16 (sha256 8886d62c67383890106b0d68f6fe393933712e1f7f6972f205bdadba3e0558dc)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
trap execute lines: 0
stop lines: 2
  611: [ORIG_TOP] rva 0x0046B1C0: race-frame stop (PORT-TOP-06), call 1, callers 0x0040e590 0x004111c0, return 00044BCB, exits
  612: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x0046B1C0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 00044BCB
race ticks completed: 0 (stop inside the first call of the bound race frame 0x004111c0)
full-run ref1 compare: fd_ref1_RO_RFWA-t1.md (IDENTICAL-FOR-N 16 of 300)
