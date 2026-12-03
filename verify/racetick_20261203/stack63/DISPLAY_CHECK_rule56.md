# Rule 56 display check (RACE-TICK-STACK-63, 2026-12-03 13:35)

Primary screen at 13:33 ([System.Windows.Forms.Screen]::AllScreens): \.\DISPLAY1 1536x864 primary=True, \.\DISPLAY5 1920x1080
primary=False. No arm launched after the check.

Values read from each run's tick-1 dump (ckpt00.data.bin, offset = address - 0x005ea000), raw hex:

| run | start | 0x00911f80 | 0x00911f8c | 0x00616028 | 0x007d40b0 | verdict |
|---|---|---|---|---|---|---|
| RO_RFWAD-y1 (census) | 13:02 | 0x12 | 0x3c | 0x280 | 0x780 | 0x00911f80 / 0x007d40b0 = refs |
| RO_RFWA-y1 (census) | 13:10 | 0x9 | 0x3c | 0x280 | 0x780 | 0x00911f80 differs |
| RO_RFWAD-v1 | 13:21 | 0x9 | 0x3c | 0x280 | 0x780 | D3D Reset 0x8876086C, discarded |
| RO_RFWAD-v2 (baseline) | 13:24 | 0x1f6 | 0x3c | 0x280 | 0xf00 | display mismatch: re-run |
| RO_RFWAD-w1 (stack tip) | 13:27 | 0x302 | 0x3c | 0x280 | 0xf00 | display mismatch: re-run |

[UNCERTAIN] 0x00616028 reads 0x280 in every run, where L0's rule 56 gives 0x400 for the refs: the dump time (tick 1) or the offset
mapping of the exe dump may differ from where the refs were read. Test: read the same addresses from a new ref's ckpt00 with this
script's mapping.
Both v2 and w1 are display-mismatch runs (rule 56): their stops (v2: OT_TIMER call of 0x005b1260; w1: OT_TIMER call of 0x005ab090)
are not findings until re-run with DISPLAY5 primary.
