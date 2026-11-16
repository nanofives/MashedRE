# RESULT NAVDEMO-KNOBPATH-INPUT (run 50, section D4, harness row)

Verdict: RED. One attempt. The input-globals fix did not move the ON walk, and the diagnostic shows the stop is not input.

Branch: `orch/NAVDEMO-KNOBPATH-INPUT`, based on `901108550` (the head of `orch/NAVDEMO-KNOBPATH`, unmerged), not on integration.
Commits on it, exe_main.cpp only: `911d469a1` (fix), `739146ea4` (NAV_FADE diagnostic). Default path unchanged: both additions are gated on `g_navphase_orig`.

## What was run

- Fix: `NavDemoTap` calls `PortTop_HandFrameInputGlobals` when `g_navphase_orig` is set (exe_main.cpp), so the injected key edge reaches the input words (0x007f1044 area) at once.
- Test build: the base has no 0x0043dfd0 body (`6f9a43106` is not an ancestor of `901108550`), so the ON arm cannot run on the branch. Scratch branch `scratch/NAVDEMO-KNOBPATH-INPUT-43DFD0` = `scratch/NAVDEMO-KNOBPATH-43DFD0` @ 2cc5aee62 (body + hand-phase raise) + the two commits above (cherry-picked as 499a6e0e0 and d0be4df71). Not merged anywhere.
- Build: default VS2022, OK (`D:/MashedWT/NAVDEMO-KNOBPATH-INPUT_data/build_default2.log`).
- Walk: `verify/porttopbody43dfd0_20261114/walk.py` (from the body branch), arms ONT / OFFT, MASHED_DET_MPG_PIN=0 via knob_boot.py, root `D:/MashedWT/NAVDEMO-KNOBPATH_root` (reused, no run was live in it), test-slot outside, mashed_lock inside.

## Results

| arm | build | rc | captures | walk_01 |
|---|---|---|---|---|
| ONT (fix only) | default | 1 | 1/12 | a6ff748a2c1b3868, 02..12 MISSING |
| OFFT | default | 0 | 12/12 | a6ff748a2c1b3868, 288a27f369a4f666, feb2c803554cd028, 2360013921cb73ba, a8f156a67d33933b, d8c2aeb1457e2b99, 38acee4fd2f3e202, 843e3fc49d166754, 95b6c6f6dc991cfd, 5d08a0c3c12e617d, 536f710d21e50619, 6d41bc3ac8ad8d8a |
| ONT (fix + NAV_FADE log) | default | 1 | 1/12 | a6ff748a2c1b3868, 02..12 MISSING |

GREEN bar (ON and OFF 12/12, rc 0) not met: ON 1/12 rc 1. OFF hashes equal run 49's. Tables: `walk_input_pair1.tsv`, `walk_input_diag.tsv`.

## Where the ON walk stops (measured)

NAV_FADE lines in the diagnostic ONT log (every 300 calls, phase `DAT_0067eca4` = 1 throughout):
- call 0: `DAT_0067eca8=0 DAT_007f1004=0`
- calls 300 to 3000: `DAT_0067eca8=0 DAT_007f1004=0.0166667`

`re/match/s08/0043dfd0.c` lines 317-325 (0x0043e0a7): while `DAT_0067eca4 == 1`, `DAT_0067eca8 += (int)(DAT_007f1004 * _DAT_005cc9fc)`, and phase 2 is set only when the sum reaches 0xff. Phase 1 is a time-driven fade, not a key read. `DAT_0067eca8` stays 0 for 3000+ calls, so the fade accumulator never advances and phase 2 / 3 never come. The Return the nav demo injects at the title therefore has no phase-3 reader to reach. This replaces run 49's "input delivery" reading: the input mirror is delivered (this run) and nothing changes.

Value of `_DAT_005cc9fc` in `original/MASHED.exe.unpatched`: raw `00 00 7a 44` = 1000.0f (`.rdata`). At 1000.0 and dt 0.0166667 the step is 16 per call, 0xff in 16 calls.

## Not established [UNCERTAIN]

1. Why the sum stays 0. Two candidates, neither proven: (a) the exe's copy of `_DAT_005cc9fc` is not 1000.0 (the rdata seed in the log reports strings only, "46/46 strings written", so a float constant may be unseeded and read 0); (b) the branch at 0x0043e0a7 is not reached because of an earlier return in the body (`DAT_0067f19c == 2`, line 311-313 of the source). Evidence missing: the runtime float at 0x005cc9fc and `DAT_0067f19c` in the ON arm.
2. Run 49's claim that the body replaces the stand-in key copy stays [UNCERTAIN]: this run delivered the globals and the walk did not change, which does not show the original reader is unaffected later in phase 3.

## Not run

- Object build (MASHED_DDKOBJ=1) and `ddkobj.py check`: not run. The change is harness code in exe_main.cpp and the lead stopped the row after one attempt.
- Self-test: none for this row (harness only).
- G-CTRL / B: not run (top-down row).

## Proposed next row (NAVDEMO-KNOBPATH-FADE)

Log in the ON arm (a) the float read at 0x005cc9fc and (b) `DAT_0067f19c` next to the existing NAV_FADE line, then re-run ONT. If (a) reads 0, seed the `.rdata` float constants the body reads (0x005cc9fc, 0x005cda88 = -500.0f in the original image) the way the string seed does. Test: ONT 12/12 rc 0 with OFFT unchanged.

## Raw data (not committed), D:/MashedWT/NAVDEMO-KNOBPATH-INPUT_data
- default/walk_r01_ONT.log aeb49c2bf36bd3d74ed442e6bfb6c5596801b696776cd7e84f805391b4c01b7a
- default/walk_r02_OFFT.log cfe439fdea15616527b551f2f2b790985327bc96cd43afd3509e55fd847dda83
- default2/walk_r01_ONT.log 80946a82b1689b66caf3ed7abf1d0d156a0b03257014fd05d2bd6c8b52e6b752
