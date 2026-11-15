# RESULT NAVDEMO-KNOBPATH (run 49, section D4, harness row)

Verdict: RED for the ON arm, GREEN for the OFF (stand-in) arm. One attempt, stopped as instructed.

## What was measured

Build: default VS2022 only (scratch branch `scratch/NAVDEMO-KNOBPATH-43DFD0` @ 2cc5aee62 = orch/PORT-TOP-BODY-43DFD0 @ 6f9a43106
+ merge of orch/integration d21abc196 + the fix, cherry-picked; not merged anywhere). The object build (MASHED_DDKOBJ=1) was not run:
the change is harness code in exe_main.cpp that the object build links unchanged.
Walk: `verify/porttopbody43dfd0_20261114/walk.py`, arms ONT / OFFT, MASHED_DET_MPG_PIN=0 (knob_boot.py), private root
D:\MashedWT\NAVDEMO-KNOBPATH_root, test-slot outside, mashed_lock inside.

1. The hand-path `g_frontend_phase` hypothesis was only half right. With the nav demo reading DAT_0067eca4 (0x0067eca4)
   the log shows `NAV_PHASE orig(0x0067eca4)=1 hand=0` at the title (exe_main.cpp NavDemoPhase). The original word is 1 at the title and
   the hand word is 0. Pair 1 (phase read from the original only): ONT and OFFT both stop after capture 1, rc=1, 11/12 missing.
   So OFF stalled too, which the row text did not say.
2. Cause on the OFF arm: the hand menu stand-in is still in charge, and with hand=0 the injected Return hit the hand splash branch
   (exe_main.cpp phase 0 -> 1, `if (g_frontend_phase == 0)`), not the title confirm. Fix: the nav demo raises the hand phase to the original's value
   (max of the two). Pair 2: OFFT 12/12 captures, rc=0.
3. ON arm still stops after capture 1 (rc=1, 11/12 missing), and now the cause is not the phase gate. In ON the matched body of 0x0043dfd0
   runs (`[prov-43dfd0] call N: DAT_0067eca4 1 -> 1`, 34200 calls) and DAT_0067eca4 stays 1 for the whole run. The stand-in that copies the
   injected key edges (g_keys) into the original's input globals (HandTop_FrameInputGlobals, called by PortTop_StandIn05_0043dfd0)
   is replaced by the body, so the Return never reaches the input words the original reads (0x007f1044 area). [UNCERTAIN] This is read from
   source and logs (no call of the original's input read was traced); its test is a separate row: call PortTop_HandFrameInputGlobals
   (exe_main.cpp, exported) from the nav demo after NavDemoTap on the ON path and re-run ONT.

## Pair (pair 2, final, hashes are sha256[:16] of walk_01..12)

| arm | rc | captures | walk_01 |
|---|---|---|---|
| ONT | 1 | 1/12 | a6ff748a2c1b3868, 02..12 MISSING |
| OFFT | 0 | 12/12 | a6ff748a2c1b3868, 288a27f369a4f666, feb2c803554cd028, 2360013921cb73ba, a8f156a67d33933b, d8c2aeb1457e2b99, 38acee4fd2f3e202, 843e3fc49d166754, 95b6c6f6dc991cfd, 5d08a0c3c12e617d, 536f710d21e50619, 6d41bc3ac8ad8d8a |

ON and OFF hashes cannot be compared past capture 1 (ON has none). Capture 1 is identical (a6ff748a2c1b3868).
Tables: `walk_pair1_before_hand_sync.tsv`, `walk_pair2_final.tsv` in this folder.

## Raw data (not committed), D:/MashedWT/NAVDEMO-KNOBPATH_data
- pair1/walk_r01_ONT.log c7fc8d96ba6bb80ef49f2d4249404ad00e06f033e3bab018ba010827b540284f
- pair2/walk_r01_ONT.log dacd1158063b1f8b82bea6da99c817819d15545e3609a104ce383b43406a9602
- pair2/walk_r02_OFFT.log 0f8ba5ae8d12eed95bec66a4283c3e1917e9eeae7a2b7143b69aacba74ac2747

## Deliverable branch
`orch/NAVDEMO-KNOBPATH`: two commits touching only exe_main.cpp: NavDemoPhase (original phase on the MASHED_ORIG_TOP path, hand path
unchanged, logs NAV_PHASE on change) and the hand-phase raise. Default path: `g_navphase_orig` is false, so NavDemoPhase returns g_frontend_phase as before.

## Next
New row: nav demo feeds the original's input words on the ON path (see item 3), then re-run ONT/OFFT.
