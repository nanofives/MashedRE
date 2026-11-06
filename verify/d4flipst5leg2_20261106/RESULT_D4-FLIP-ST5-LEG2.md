# RESULT D4-FLIP-ST5-LEG2 (2026-11-06) — DRAFT, paused for the LIVING-PC reboot

**Status: DRAFT. Row at `decision` (L-92 open with Mariano). Owed: 13 tracks, option (c) measurement.**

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
Patch: `option_c_exitcall_stepdump.patch` (not applied on the branch, not built, not measured).

## Owed after the reboot

1. 13 tracks on exe a7905657 (merge_train.json `run13` recipe, root `D:/MashedWT/D4-FLIP-ST5-LEG2_root13`, out
   `D:/MashedWT/D4-FLIP-ST5-LEG2_data/tracks`, solo), then score against `verify/run13p3_20261029/tracks_score_sub_p3.txt`.
   If the table moves, write a new reference here with every moved row and its cause.
2. Option (c): `git apply option_c_exitcall_stepdump.patch`, build (`MASHED_NO_DEPLOY=1`), commit separately, then run
   H_DEF, B_DEF_K0/K1/K26, H_NST5L2, B_NST5L2_K0/K1/K26 and (b)/(e) on both. Report three hash sets: flip without (c)
   (above), flip with (c), opt-out with (c).
3. Finish this RESULT, commit, message the conductor (cmw4cxp880bsdo21cyoqk2t6z). Do not enqueue, do not edit merge_train.json.

## Refs for merge_train.json (pending L-92)

- gctrl: a6ec3b06 / 09882e44 / 85b28ac8 (without (c)).
- b: ebc6afd1 / 3acd6e97 / a0903356 (without (c)).
- e_launch: depends on L-92. Without (c) the flip's values are 1280.5 / 1801.2 / 1793.9.
- run13_reference: owed.
