# RO_RFWA-s61 (RACE-TICK-SRC-00538D60): STOP REPORT, not a score (rule 29)

exe D:/MashedWT/RACE-TICK-SRC-00538D60_data/exes/ddk_head_79c9f235e.exe = object build of 79c9f235e (sha256 15bd31c983e316e2cbee9b64784d98a0cf8d568c5060f2d5326d2870f888d1a6)
code_trap {'mode': 1, 'armed': True, 'off': False}  rc 1  selftest {'checks': 16647, 'fails': 0}
race {'kind': 'race', 'n': 3335, 'dn_warp': 3, 'tick': 300, 'frames_7f101c': 0, 'clk_7f0ff0': 50, 'clk_7f0ff4': 0, 'witness': []}
stop/trap/AV lines: 2
  607: [ORIG_TOP] [REPLAY] race anchor at tick 300 (warp + 0), 1 input rows at anchor + 0
  609: [ORIG_TOP] PORT-TOP-06: first call of the bound race frame 0x004111c0 (arg 50)
  611: [ORIG_TOP] rva 0x00559EE0: race-load stop (PORT-OT-RACE), call 1, callers 0x0047d080, return 00032EA4, exits
  612: [ORIG_TOP] [OT_TIMER] STOP: the matched 0x00000000 called original 0x00559EE0 (DAT_006904e8 = 1, DAT_006904ec = 0); the exe has no body for it. Return address 00032EA4
race ticks completed: 0 (the stop is inside the first call of the bound race frame 0x004111c0)
full-run ref1 compare: fd_ref1_RO_RFWA-s61.md
anchor-aligned ref1 compare (--align-anchor): 0 of 0 records (no exe record after the anchor; ref dn_warp 108 vs run 3), fd_ref1_RO_RFWA-s61_aligned.md
full-run ref1 compare: IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16, first divergent record 0 (tick 1)
_rand calls by the anchor: 202 (ref1 202): ddkcrt holdrand before 0xCEB0657A at the anchor pin (log line 605) = 202 LCG steps from 0x12345678 (rand_steps.py)
load length dn_warp 3 (ref1 108), measured on this committed object build
object build: IDENTICAL 2588/2732, DIFFERENT 92 (= the drain-2 train build); B17 pad start 0x0042B280 (below 0x0042b8b0)
next stop 0x00559ee0 (race-load stop, caller 0x0047d080): its PROVISIONAL bind is orch/RACE-TICK-SRC-00538D60 @ b8d951ce7 (drain 3)
compare command: detorig_firstdiv.py ref1 <arm> --masks re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv --ignore 0x00614400-0x00614800,0x00771800-0x00771c00 [--align-anchor]
