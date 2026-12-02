# RO_RFWA-t2 (RACE-TICK-SRC-00538D60): STOP REPORT, not a score (rule 29: stop lines present)

exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/ddk_2.exe = object build of dabc9810a (sha256 516577e2fea25e7a2c83908efb13abbe18e99cfdf4cb592601ea73df5efdae0a)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
trap execute lines: 0
stop lines: 2
  611: [ORIG_TOP] rva 0x00412190: race-frame stop (PORT-TOP-06), call 1, callers 0x0040bd80, return 00042D25, exits
  612: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00412190 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 00042D25
race ticks completed: 0 (stop inside the first call of the bound race frame 0x004111c0)
full-run ref1 compare: fd_ref1_RO_RFWA-t2.md
