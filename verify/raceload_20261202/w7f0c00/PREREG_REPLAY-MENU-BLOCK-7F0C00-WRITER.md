# PREREG REPLAY-MENU-BLOCK-7F0C00-WRITER (run 60, G1, diagnosis; committed alone before the arms below)

## Measured so far (no build)

- Block 0x007f0c00 has one differing dword from record 1 on (ref1 against RO_ROLOADRWCA-b2, ticks.bin raw words,
  `rawdiff.py`): **0x007f0ffc**, ref1 0x000184ac (99500), port 0x00014ff0 (86000) at record 1, then the same decrements
  (-2 / tick) on both. Records 0: equal (0).
- Writer, watch on both sides: original arm o1 (ref1 recipe + `--watch 0x007f0ffc,0x007f1030 --watch-from install`): store at
  0x004933b1 (watch pc 0x004933b7) in 0x00493390, tick 1, value 0x184ac; port arm RO_ROLOADRWCA-w2 (object build exe of
  9d642df10, mashedmod identical to ff689c541): exe pc 0x18f17 = PortTop_Body_00493390 (DDK object of 0x00493390), tick 1,
  value 0x14ff0.
- 0x00493390 stores 0x007f0ffc = clamp(now + [0x00771984] - [0x007f1030]) (0x00493392..0x004933c6). At tick 1
  [0x00771984] = 0 on both. [0x007f1030] was stored by 0x00495110 (0x00495115; original caller MainLoopInit 0x00492779; port
  exe pc 0x18caa twice). So 0x007f0ffc - 50000 = 4500 x (virtual-clock steps between the 0x00495110 read and the tick-1 read):
  original 11 (99500), port 8 (86000).
- Original reads in that window (ref1 calllog_boot.bin, `ref1_bootcalls.tsv`, same in o1): 0x00492d30 x2, 0x00492e90 x5,
  0x004926c0 x2 through 0x004950b0, and 1 QPC at 0x005ab052 (return 0x005ab058) reached from 0x0049270a in 0x004926c0.
- Port (arm RO_ROLOADRWCAQL-q1, diagnostic qpclog, first form): 7 wrapped reads in the window; the log line
  `[OT_TIMER] MASHED_OT_AUDIOTICK off: 0x004926c0 stays a no-op`; QPC calls from PortTop_Bound_005ab040 / 005aafb0 pass to
  the real API (`Replay_QPC` wraps only the QpcTimeScaledTo3Mhz call site; detorig.js `qpcStub` wraps every main-thread QPC).

## Change (default OFF, harness only, ORIGTOP-ONLY)

`Match/PortTop_Replay.cpp`: `MASHED_REPLAY_QPCLOG=1` (diagnostic log, run-length keyed by return address and the caller's
return address) and `MASHED_REPLAY_QPCWRAP=1` (the QPC calls inside PortTop_Bound_005ab040 and PortTop_Bound_005aafb0 get the
virtual Q as the 0x004950b0 call site does). No game body changes. Stacks `ROLOADRWCAQL`, `ROLOADRWCAQLAT`, `ROLOADRWCAQLATW`.

## Arms (object build of this branch, root D:\MashedWT\REPLAY-MENU-BLOCK-7F0C00-WRITER_root, ROAUDINIT knobs in every arm)

| arm | stack | frames | prediction |
|---|---|---|---|
| q2 | ROLOADRWCAQL | 60 | the 7 window reads are 0x00492d30 x2 and RwCore_00492e90 x5; no 0x004926c0 read; record 1 0x007f0ffc = 86000 |
| a1 | ROLOADRWCAQLAT (+ MASHED_OT_AUDIOTICK=1) | 60 | 2 more wrapped reads from AudioTickAndAvg and 1 passed QPC from PortTop_Bound_005ab040 in the window; record 1 0x007f0ffc = 95000 (0x17318); or the arm exits at a named audio stop (then reported as the stop) |
| w1 | ROLOADRWCAQLATW (+ MASHED_REPLAY_QPCWRAP=1) | 60 | the PortTop_Bound_005ab040 read is wrapped; record 1 0x007f0ffc = 99500 (0x184ac) = ref1; block 0x007f0c00 equal to ref1 at records 0..58 |
| w2 | ROLOADRWCAQLATW | 600 | race anchor reached or a stop named; `detorig_firstdiv.py ref1` no longer reports 0x007f0c00 as the first NEW block at record 1; the new IDENTICAL-FOR-N and first NEW block are reported as measured |

A prediction that fails is reported as failed with its numbers. The default gates are not run (row kind; knob path only).
