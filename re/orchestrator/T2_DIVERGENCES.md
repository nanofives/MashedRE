# T2 known divergences (ROADMAP.md "T2", Exit: every divergence filed with its first tick, address and cause)

One row per divergence the replay oracle shows on the menu-less race against ref1. A row here is a known divergence,
not a race-code fault. Remove a row only when the oracle no longer shows it.

| word | first tick | writer on the original (address, function, tick) | cause | effect on the knob-on arm | evidence | follow-up |
|---|---|---|---|---|---|---|
| `0x0067e9f8` | 16 (menu phase, before the warp) | `0x0043d7a3` in `0x0043d2a0`, tick 16 | menu body is the L-168 stand-in (`0x0043dfd0` hand-menu stand-in allowed while MATCH-43DFD0-RAISE runs) | the knob-on IDENTICAL-FOR-N count stops at record 16 until the menu body lands | `verify/racewriter_20261121/RESULT_RACE-WRITER-0067E9F8-E848.md` (branch orch/RACE-WRITER-0067E9F8-E848 f52ef86be) | RO-READERS-0067E9F8-E848 (run 55): read-watch from the warp to the end of ref1 |
| `0x007f0ffc` | 1 (record 1, menu phase) | `0x004933b1` in `0x00493390` (C4), tick 1, ref1 `0x184ac` (99500); port `0x14ff0` (86000) | harness, not game code: 0x00493390 stores now - [0x007f1030]; between MainLoopInit's 0x00495110 read and the tick-1 read the original takes 11 virtual-clock steps, the port 8: 0x004926c0 is a no-op without `MASHED_OT_AUDIOTICK=1` (2 reads) and `Replay_QPC` passed the 0x005ab040 read to the real API (1) | ROLOADRWCA arms stop IDENTICAL-FOR-N at 1 (first NEW block 0x007f0c00 at record 1); with `MASHED_OT_AUDIOTICK=1` + `MASHED_REPLAY_QPCWRAP=1` the block is equal and the count reaches 16 (first NEW block 0x0067e800) | `verify/raceload_20261202/w7f0c00/RESULT_REPLAY-MENU-BLOCK-7F0C00-WRITER.md` | REPLAY-QPCWRAP-ADOPT (stack adoption, L0), REPLAY-BOOT-CLOCK-BASE-7F1030 (block 0x007f1000 from record 0) |
| `0x0067e848` | 162 (menu phase, before the warp) | `0x0042e6ad` in `0x0042e5b0`, tick 162 | menu body is the L-168 stand-in (same as above) | as above, after record 16 | same RESULT | RO-READERS-0067E9F8-E848 (run 55) |

Neither word is seeded and no T1 row is opened for them (parent, run 54): a seed is a mask-class change for Mariano with
reader evidence, and a T1 replacement of `0x0043dfd0` runs into L-168. A seed or a T1 row becomes a decision only if
RO-READERS-0067E9F8-E848 names a race-load or race-tick reader.
