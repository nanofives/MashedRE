# Rule 56 display check (RACE-TICK-STACK-63, 2026-12-03 13:35)

Primary screen at 13:33 ([System.Windows.Forms.Screen]::AllScreens): \.\DISPLAY1 1536x864 primary=True, \.\DISPLAY5 1920x1080
primary=False. No arm launched after the check.

Values read from each run's tick-1 dump (ckpt00.data.bin, offset = address - 0x005ea000), raw hex:

Times: the tick-1 dump's file time (ckpt00.data.bin mtime = when tick 1 was reached, a few seconds after launch). The first version of
this table gave the queue start times of the command lines (13:02 / 13:10 / 13:21 / 13:24 / 13:27) instead: corrected 13:45.

| run | tick 1 at | run end (RUNLOG / last file) | 0x00911f80 | 0x00911f8c | 0x00616028 | 0x007d40b0 | verdict |
|---|---|---|---|---|---|---|---|
| RO_RFWAD-y1 (census) | 13:10:18 | 13:10:28 | 0x12 | 0x3c | 0x280 | 0x780 | 0x00911f80 / 0x007d40b0 = refs |
| RO_RFWA-y1 (census) | 13:20:36 | 13:20:49 | 0x9 | 0x3c | 0x280 | 0x780 | 0x00911f80 differs (after the ~13:20 display change) |
| RO_RFWAD-v1 | 13:23:32 | 13:23:41 | 0x9 | 0x3c | 0x280 | 0x780 | D3D Reset 0x8876086C, discarded |
| RO_RFWAD-v2 (baseline) | 13:25:27 | 13:25:33 | 0x1f6 | 0x3c | 0x280 | 0xf00 | display mismatch: re-run |
| RO_RFWAD-w1 (stack tip) | 13:28:24 | 13:29:10 | 0x302 | 0x3c | 0x280 | 0xf00 | display mismatch: re-run |

Offset mapping used here: an exe ckptNN.data.bin (MASHED_REPLAY_TRACE_CKPT) holds the bytes of the original-address range starting at
DATA_LO = 0x005ea000 (re/frida/detorig.py:23), 3,321,864 B, taken after tick record k (ckpt00 = tick 1); dword at address A = the 4
bytes at file offset A - 0x005ea000, little-endian. ref1 (D:/MashedWT/RO-REF-NAME_data/ref1/ckpt00.data.bin, the old board) read the
same way: 0x00911f80 0x2b4, 0x00911f8c 0x78, 0x00616028 0x280, 0x007d40b0 0xf00.
How REF-REFRESH read 0x00616028 = 0x400 for the new refs (tick, dump or live read): not known to this row.
[UNCERTAIN] 0x00616028 reads 0x280 in every run and in ref1, where L0's rule 56 gives 0x400 for the refs: the dump time (tick 1) or the offset
mapping of the exe dump may differ from where the refs were read. Test: read the same addresses from a new ref's ckpt00 with this
script's mapping.
Both v2 and w1 are display-mismatch runs (rule 56): their stops (v2: OT_TIMER call of 0x005b1260; w1: OT_TIMER call of 0x005ab090)
are not findings until re-run with DISPLAY5 primary.

## v3 (18:03, DISPLAY5 the only screen, 1920x1080 at 0,0, checked before and after)

| run | tick 1 at | 0x00911f80 | 0x00911f8c | 0x00616028 | 0x007d40b0 | verdict |
|---|---|---|---|---|---|---|
| RO_RFWAD-v3 (baseline, ad4d8c56c) | 18:03 | 0x9 | 0x3c | 0x280 | 0x780 | port gate FAIL on 0x00911f80 (want 0x12); stop unchanged (OT_TIMER call of 0x005b1260); sent to L0, stack arm held |

## After the display release (L0 18:0x): rule 56a port gate = DISPLAY5 the only screen at launch and after + 0x007d40b0 = 0x780; 0x00911f80 recorded, not gated (RO-PORT-BOARDWORD-911F80)

| run | exe | launched | screens before / after | 0x00911f80 | 0x00911f8c | 0x00616028 | 0x007d40b0 | gate |
|---|---|---|---|---|---|---|---|---|
| RO_RFWAD-v3 (baseline) | ddk_clean_ad4d8c56c | 18:03 | DISPLAY5 only / DISPLAY5 only | 0x9 | 0x3c | 0x280 | 0x780 | pass |
| RO_RFWAD-x1 (stack) | ddk_clean_344fb552d | 18:03-18:04 | DISPLAY5 only / DISPLAY5 only | 0x12 | 0x3c | 0x280 | 0x780 | pass |
| RO_RFWAD-x2 (stack) | ddk_clean_344fb552d | 18:04:32 | DISPLAY5 only / DISPLAY5 only | 0x9 | 0x3c | 0x280 | 0x780 | pass |
| RO_RFWAD-z1 (census) | ddk_clean_344fb552d | 18:06:10 | DISPLAY5 only / DISPLAY5 only | - | - | - | - | census, not a score |

Port 0x00911f80 under DISPLAY5-only: 0x9 in v3 and x2, 0x12 in x1 (two consecutive launches of the same exe, same layout), so the port value is not stable run to run: [UNCERTAIN] the cause sits in the port enumeration path (RO-PORT-BOARDWORD-911F80); the original (REF c4, 18:04) reads 0x12. 0x00616028 = 0x280 on every port run: port value (original 0x400 on DISPLAY5).
| RO_RFWAD-x3 (stack c3ca47deb) | ddk_clean_c3ca47deb | 18:49:17 | DISPLAY5 only / DISPLAY5 only | 0x12 | 0x3c | 0x280 | 0x780 | pass |
| RO_RFWAD-x4 (stack e9f0482e7, 3 demoted binds unbound) | ddk_clean_e9f0482e7 | 19:44:55 | DISPLAY5 only / DISPLAY5 only | 0x12 | 0x3c | 0x280 | 0x780 | pass |
| RO_RFWAD-x5 (stack b3c397cc6) | ddk_clean_b3c397cc6 | 20:17:28 | DISPLAY5 only / DISPLAY5 only | 0x12 | 0x3c | 0x280 | 0x780 | pass |
| RO_RFWAD-x6 (stack 80def5651) | ddk_clean_80def5651 | 20:47:37 | DISPLAY5 only / DISPLAY5 only | 0x12 | 0x3c | 0x280 | 0x780 | pass |
| RO_RFWAD-x7 (stack 3513e261e) | ddk_clean_3513e261e | 22:23:50 | DISPLAY5 only / DISPLAY5 only | 0x12 | 0x3c | 0x280 | 0x780 | pass |
