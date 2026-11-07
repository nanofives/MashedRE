# RESULT D4-FLIP-ST5-LEG2 (2026-11-06)

**Status: measured, row at `decision` (L-92 open with Mariano). Flip: G-CTRL / B / D2 3/3 / 13 tracks GREEN, (b) RED and (e) RED.
With option (c) (dump only): (e) PASS 3/3, (b) still RED (car1 K0/K1, K26 0/3). Not enqueued, merge_train.json not edited.**

Decided flip L-91 (a) (Mariano 2026-11-06): `MASHED_ST5_LEG2` default ON, opt-out `MASHED_NO_ST5_LEG2=1`
(`MASHED_ST5_LEG2=0` is an explicit off too). Evidence of the knob itself: `verify/d4dc77b0st5ring_20261106/RESULT_D4-DC-77b0-ST5-RING.md`.

Branch `orch/D4-FLIP-ST5-LEG2` from main `ac2e9ed63`. Flip commit `968f67b8d`. Exe (worktree, `MASHED_NO_DEPLOY=1`)
`mashed_re.exe` sha256 `a7905657a2da4133...`. Private roots `D:/MashedWT/D4-FLIP-ST5-LEG2_root` (arms) and `_root13`
(13 tracks, created, not used yet). Arm outputs `D:/MashedWT/D4-FLIP-ST5-LEG2_data/arms` (runner
`verify/savelink_20261023/run_arms.py`, wrapper `D:/MashedWT/D4-FLIP-ST5-LEG2_data/arms.sh`, test slot outside,
mashed_lock inside).

## Code

- `D3d9Render/TrackRenderer.cpp` `St5Leg2Enabled` and `Ai/AiStandalone.cpp` (FUN_00418860 mode-5 branch, `s_mode5`): same
  parse, ON unless `MASHED_NO_ST5_LEG2` is set non-0 or `MASHED_ST5_LEG2` starts with `0`. `MASHED_MODE5_RESET` unchanged.
- The ring audio pass (`RingAudioPassEnabled`) follows the knob, so it is default ON. `MASHED_NO_RING_AUDIO_PASS=1` still opts out.
- `TrackRenderer.h` / `.cpp` comments: "default OFF" -> default ON since this row.
- `run_arms.py`: new stack `NST5L2` = `MASHED_NO_ST5_LEG2=1`.

## Gates (sha8, `SHA256_raw_20261106.txt`)

| arm | step | gates | ptrace | expected |
|---|---|---|---|---|
| H_DEF (flip) | a6ec3b06 | **09882e44** | 85b28ac8 | a6ec3b06 / 2adf0572 / 85b28ac8 |
| H_DEF-2 (repeat) | a6ec3b06 | 09882e44 | 85b28ac8 | stable |
| H_NPSR (flip + `MASHED_NO_PORTSTATE_RECORDS=1`) | a6ec3b06 | **2adf0572** | 85b28ac8 | = the L-91 expected value |
| H_NST5L2 (opt-out) | 8284be46 | 67931834 | 31fe043e | today's refs: exact |
| B_DEF_K0 / K1 / K26 (flip) | ebc6afd1 / 3acd6e97 / a0903356 | | | exact |
| B_NST5L2_K0 / K1 / K26 (opt-out) | 1d5bf4f9 x3 | | | exact |

**gates.csv composition (accepted by the conductor, no new decision).** 2adf0572 was measured on `adf5ff69b`, before
the L-88 PORTSTATE_RECORDS flip. H_NPSR reproduces it exactly. A column diff of flip H_DEF.gates.csv against the ring
branch's H_ST5L2.gates.csv shows only `rec_x_abs` / `rec_z_abs` / `veh_type_abs`, the same 3 columns that separate the
opt-out H_NST5L2 (67931834) from the ring branch's H_DEF (ba407a16), i.e. the L-88 move. So 09882e44 = L-88 + L-91.

## D2 x3 (D2_DEFH, `verify/d2band42_20261029/score_d2_v2.py`, `SCORE_d2_20261106.txt`): 3/3 in band

| arm | motion_diag lines | slip1500 | slip2000 | drvmed | H1 |
|---|---|---|---|---|---|
| D2_DEFH_1 | 1742 | 0.1924 in | 0.2515 in | 1946.19 in | 398/400, median 1324.6 |
| D2_DEFH_2 | 1750 | 0.1924 in | 0.2521 in | 1948.69 in | 398/400, median 1324.6 |
| D2_DEFH_3 | 1750 | 0.1924 in | 0.2521 in | 1948.69 in | 398/400, median 1324.6 |

## Full-gate (b) / (e) on the B arms: RED on the flip, filed as L-92

The flip touches `Ai/`, so the train runs (b) `vsum.py` and (e) `ai_speed_env.py --check` (MERGE_TRAIN.md:32-33).

| | (b) vsum | (e) launch v1 / v2 / v3 |
|---|---|---|
| flip B_DEF | K0 2/3, K1 2/3, K26 0/3 (`SCORE_vsum_b_flip_20261106.txt`) | 1280.5 / 1801.2 / 1793.9: FAIL (`SCORE_e_flip_20261106.txt`) |
| opt-out B_NST5L2 | 3/3 x3 (`SCORE_vsum_b_optout_20261106.txt`) | 1425.7 / 2052.5 / 2055.0: PASS (`SCORE_e_optout_20261106.txt`) |

Flip (b) detail: car1 regime A FAIL on K0/K1 (c1_distinct 16/19 [21,70], steer_distinct 28/31 [33,96],
abs_steer_median 0.5/0.0 [7,23]). K26: car1 and car2 NOT SCORED (207 of 220 calls), car3 FAIL (c0_distinct 36 [13,35],
abs_steer_median 25 [7,23]). ft_median_m0 stays inside its band on the flip (2562.8 / 2066.9 / 2301.1).

Facts (offline, no new original runs):
1. The (e) references are the original's: `re/tools/ai_speed_env.py:45-55` ("REFERENCE = the original's measured value",
   12 original captures, zero spread, 2% band inherited). The (b) envelopes in `re/tools/b_envelopes.json` are built from
   original captures (`runs`: `verify/d3_bscore_20261009/o_breg_r*.msd.aistep.csv`, `verify/d3_drive_20260928/e3/e4`,
   `verify/d3_regimes_20261013/o_reg_r*`). The pre-flip port matched the (e) launch values exactly.
2. The window (both checks) is the first 220 calls from the first call with c4 != 0 (`ai_ctrl_window.py:3-4,46`).
3. The flip's (e) miss is a one-call offset in the port's dump. Car 1, window idx 0..11: flip 180, 370.5 .. 1425.7,
   1460.5. Opt-out 0, 180 .. 1425.7. The same sequence shifted by one call, so 1460.5 - 180 = 1280.5. With
   one-call alignment, cars 1 and 2 of the flip equal the opt-out for 179 and 159 calls. Car 3 differs from call 0
   at either alignment. Its cause is not measured [UNCERTAIN: no per-call diff of car 3 yet].
4. Cause: `TrackRenderer::St5Leg2` (`TrackRenderer.cpp:5281`) runs `Ai_Standalone_Tick` and the physics step on every
   sub-state-5 call, the exit call included, but never calls `AiStepDump()`. Only the racing frame dumps
   (`TrackRenderer.cpp:5836`). On the exit call leg 1 has already stored 6 (0x004104e3), the AI step writes c4 != 0, and
   the car goes from speed 0 to 180. The port dump misses that call, while the original capture records it. With the row
   present, car 1 launch = 1425.7 - 0 = 1425.7 = the original's value. (b) moves by the same one-call shift. How much of
   car1's (b) FAIL that removes is not measured yet.

L-92 options (conductor's filing): (a) merge the flip, rebase `e_launch`, record (b) as a known move. (b) hold the flip.
(c) (added by the conductor 2026-11-06): add `AiStepDump()` to St5Leg2's exit call, measurement only. St5Leg2 runs only
with the knob on, so the opt-out dump is unchanged. Then re-measure (b), (e), G-CTRL and B.
Patch: `option_c_exitcall_stepdump.patch`, applied as commit `aac8e1545` and measured below.

## Option (c), measured 2026-11-06 after the reboot

Commit `aac8e1545` (patch above, separate commit). Exe `ff540119ca43d92a...` (`MASHED_NO_DEPLOY=1`), frozen copy
`D:/MashedWT/D4-FLIP-ST5-LEG2_data/exe_c`, arms in `.../arms_c` (`RUNLOG_c_20261106.txt`, `SHA256_raw_c_20261106.txt`).
Every arm exit=0, self_exited.

### The three hash sets (sha8)

| set | G-CTRL step / gates / ptrace | B K0 / K1 / K26 |
|---|---|---|
| flip without (c) (exe a7905657) | a6ec3b06 / 09882e44 / 85b28ac8 | ebc6afd1 / 3acd6e97 / a0903356 |
| flip with (c) (exe ff540119) | **fe16f189** / 09882e44 / 85b28ac8 | **454264d0 / ec76458a / 9eece8f9** |
| opt-out with (c) (exe ff540119, `MASHED_NO_ST5_LEG2=1`) | 8284be46 / 67931834 / 31fe043e | 1d5bf4f9 x3 |

- The opt-out is byte-identical to the opt-out without (c) and to today's refs: (c) does not reach it.
- With the flip, (c) moves only the step dumps. G-CTRL gates.csv and ptrace.log are unchanged (09882e44 / 85b28ac8), so
  the extra dump writes nothing the game reads. H_DEF.step.csv has 14233 lines against 14230: 3 more rows, the exit
  call of cars 1-3. Each B step.csv has 3 more lines (967 / 967 / 739 against 964 / 964 / 736).

### (e) with (c): PASS 3/3 on the flip (`SCORE_e_flip_c_20261106.txt`, `SCORE_e_optout_c_20261106.txt`)

| | launch v1 / v2 / v3 | verdict |
|---|---|---|
| flip with (c) | 1425.7 / 2052.5 / 2037.0 | v1 PASS, v2 PASS, v3 PASS |
| opt-out with (c) | 1425.7 / 2052.5 / 2055.0 | PASS x3 |

Cars 1 and 2 now equal the original's reference exactly. Car 3 is 2037.0 against 2055.0 (-0.9%, inside the 2% band).

### (b) with (c): still RED on the flip (`SCORE_vsum_b_flip_c_20261106.txt`)

| | K0 | K1 | K26 |
|---|---|---|---|
| flip with (c) | 2/3, car1 A FAIL (c1_distinct 15 [21,70], steer_distinct 27 [33,96], abs_steer_median 0.0 [7,23]) | 2/3, car1 A FAIL (18 / 30 / 0.0) | 0/3, car1 and car2 NOT SCORED (208 of 220 calls), car3 A FAIL (c0_distinct 36 [13,35], abs_steer_median 24.5 [7,23]) |
| opt-out with (c) | 3/3 | 3/3 | 3/3 |

So (c) removes the (e) miss (fact 3 above) but not the (b) FAIL. The (b) FAIL is a behaviour difference, not dump alignment:

Per-call controls inside the window, flip-with-(c) B_DEF_K0 against opt-out B_NST5L2_K0 (`car_diverge.py`, plus the
column scan below):

| car | c0 | c1 | c4 | ai_mode |
|---|---|---|---|---|
| 1 | identical for 220 calls | first diff idx 180 (0 vs 255) | idx 180 (0 vs 255) | idx 180 (7 vs 0) |
| 2 | idx 203 | idx 160 (190 vs 106) | idx 191 | idx 160 (3 vs 0) |
| 3 | idx 1 (0 vs 4) | idx 1 (22 vs 0) | idx 0 (64 vs 255) | idx 0 (7 vs 0) |

`ai_mode == 7` count inside the window, against the original's 7 B captures (`verify/d3_bscore_20261009/o_breg_r{1,2,3,4,5,7,8}`):

| source | car1 mode-7 calls (first idx) | car2 | car3 |
|---|---|---|---|
| original r1, r3, r4, r5, r7, r8 | 80 (100) | 0 | 0 |
| original r2 | 49 (100) | 0 | 0 |
| opt-out with (c) | 80 (100) | 0 | 0 |
| flip with (c) | **90 (100)** | 0 | **2 (0)** |

- Car 1: in the original (o_breg_r1, frames 1056-1058) and in the opt-out, mode 7 ends at idx 179 and c4 goes to 255 at
  idx 180. On the flip mode 7 holds through idx 189 and c4 goes to 255 at idx 190. Those 10 extra calls at c1 = 0 are
  what drives car1's c1_distinct / steer_distinct / abs_steer_median below the envelope.
- Car 3: the original and the opt-out start the window at ai_mode 0, c4 = 255. The flip starts at ai_mode 7, c4 = 64
  for idx 0-1. That is car3's K26 c0 / steer move.
- Every port row also differs at idx 0 in own_z by about 9.2e-5 (car1 -0.901938975 vs -0.902031064). That is the
  sub-state-5 physics step the flip runs. Whether the original's own_z at that call equals the flip's or the
  opt-out's is not measured here.
- [UNCERTAIN] Which write holds `ai_mode` 7 ten calls longer for car 1 and sets it at the window start for car 3 on the
  flip. Memory `mode7-gated-by-held-word-not-refdist`: mode 7 is gated by the held word. Missing: a per-call dump of the
  held word, flip against opt-out, over car1 idx 170-190 and car3's sub-state-5 calls.

## 13 tracks on the flip (exe a7905657): identical to the reference

`verify/rsky_20261016/run13.py run` on a frozen copy of exe a7905657 (`D:/MashedWT/D4-FLIP-ST5-LEG2_data/exe_flip`),
root `D:/MashedWT/D4-FLIP-ST5-LEG2_root13`, out `D:/MashedWT/D4-FLIP-ST5-LEG2_data/tracks`, solo (test slot outside,
mashed_lock `--solo` inside). 13 of 13 tracks OK after 1 attempt. Scored with `--cite verify/rres_20261016/cites_rres.json`
(merge_train.json `run13_cites`): `tracks_score_flip_20261106.txt` sha256 **2431afb1**da35f95d..., byte-identical to
`verify/run13p3_20261029/tracks_score_sub_p3.txt` (39 of 39 CITED, 0 RED, INSTRUMENT GATES: PASS). The reference does
not move. The 13 tracks were not re-run on the (c) exe: (c) leaves gates.csv and ptrace.log unchanged (above).

## Refs for merge_train.json (pending L-92)

| key | flip without (c) | flip with (c) |
|---|---|---|
| gctrl | a6ec3b06 / 09882e44 / 85b28ac8 | fe16f189 / 09882e44 / 85b28ac8 |
| b | ebc6afd1 / 3acd6e97 / a0903356 | 454264d0 / ec76458a / 9eece8f9 |
| e_launch | 1280.5 / 1801.2 / 1793.9 (FAIL against the original's reference) | 1425.7 / 2052.5 / 2037.0 (PASS, reference unchanged) |
| (b) | K0 2/3, K1 2/3, K26 0/3 | K0 2/3, K1 2/3, K26 0/3 |
| d2 | 3/3 in band | not re-run ((c) is dump only) |
| run13_reference | 2431afb1 (unchanged) | not re-run |

Opt-out refs (both exes): 8284be46 / 67931834 / 31fe043e, B 1d5bf4f9 x3, (b) 9/9, (e) 1425.7 / 2052.5 / 2055.0.
