census done, no class A: 0x00539ec0, 0x00547230 and 0x00539900 are all class B (0 calls in the window race anchor -> first race tick on ref1); first calls at race tick 2 (tick 301), race tick 3 (tick 302) and tick 1195; no source work (rule 26), three B rows added; no stop moved, no build, no port arm

# RESULT RACE-TICK-SIBLINGS-538C80 (run 61, G1, rule 26 census)

Worker claude-opus-5-5 high on claude3 (moved from claude2 at the lead's request). Branch `orch/RACE-TICK-SIBLINGS-538C80`
from orch/integration 5d850fb38. Worktree `D:\MashedWT\RACE-TICK-SIBLINGS-538C80` (D:, no object build / match.py / relocheck
ran). Arm root `D:\MashedWT\RACE-TICK-SIBLINGS-538C80_root` (made with `scripts/mashedwt_cleanup.py prep`: original\ + original\
mashed_image.bin sha256 81CC7775..., MASHED.exe b9977dab = ref1). Raw data `D:\MashedWT\RACE-TICK-SIBLINGS-538C80_data\census`
(hashes: `siblings538c80/RAW_SHA256.txt`).

UNCERTAIN_REGISTER / VERDICTS hits (L-189): UNCERTAIN_REGISTER.md has no line for 0x00539900, 0x00539ec0 or 0x00547230.
verify/provinsitu_ref1_20261121/VERDICTS.tsv:29: 0x00539ec0, re/match/rwl03/00539ec0.c 12.4%, 36865 census calls, CRASH confirmed
2 of 2 (read 0x35f6fc at body+0xc1). VERDICTS.tsv:129: 0x00539900, re/match/rwl03/00539900.c 12.4%, 1745 calls, CRASH 2 of 2
(read 0xc0c00000 at body+0x2d). VERDICTS.tsv:174: 0x00547230, re/match/rwl04/00547230.c 28.4%, 132 calls, DIVERGED@302 2 of 2
(block 0x6c3400). None of the three is in ADMITTED.tsv, PROVISIONAL.tsv or REFUSED_UNITS.tsv; hooks.csv: all three C2 mapped.

## 1. Static facts (Ghidra pool slot Mashed_pool10, MASHED.exe, read only)

| rva | references to [rva, rva+4] (Ghidra reference_to) | caller function |
|---|---|---|
| 0x00539900 | 1: call at 0x00538ceb | 0x00538c80 |
| 0x00539ec0 | 2: calls at 0x00538ccc, 0x00538d32 | 0x00538c80 |
| 0x00547230 | 3: calls at 0x0048742b, 0x0044d67d, 0x0044d6a4 | 0x00487280; 0x0044d5e0 (DepthChargePathSafetyCheck) |

Patch-window check: every reference lands on the entry (+0); none lands in +1..+4, so the entry counters are safe.

## 2. Census (original side, one count-mode arm)

Script `siblings538c80/sib_census.py` = the ref1 recipe of `framewall/frame_census.py` (itself `stop563020/slot_census.py`) with
this row's root, data folder and lock label. Counters (`count_targets.txt`): the three owned RVAs plus context counters 0x00538c80,
0x00538d60, 0x00487280. Snaps: 0x00426e10 enter (track loader), 0x004111c0 enter / leave / enter#2 (race frame; enter#2 closes
the window race anchor -> first race tick, the RACE-FRAME-WALL-00426030 window) and the first enter of each owned RVA.
Classifier `siblings538c80/classify.py` (classes as in framewall/classify.py: A = called in the window, L = race load only,
B = later only, C = 0 calls, M = before the warp only).

Arm `c1`: tick cap 600, install 6 sites / 0 failed, warp N 3523, race anchor N 3631 at tick 300, dn_warp 108 (ref1 108), rc 0,
21 checkpoints. Launched as `test-slot py -3.12 sib_census.py c1 600` (mashed_lock inside).

Counter copies at each snap (`siblings538c80/snaps_c1.tsv`):

| snap | N | tick | 0x00539900 | 0x00539ec0 | 0x00547230 | 0x00538c80 | 0x00538d60 | 0x00487280 |
|---|---|---|---|---|---|---|---|---|
| 0x00426e10 enter | 3531 | 300 | 0 | 0 | 0 | 0 | 0 | 0 |
| 0x004111c0 enter (race tick 1 starts) | 3631 | 300 | 0 | 0 | 0 | 0 | 0 | 0 |
| 0x004111c0 leave (race tick 1 ends) | 3631 | 300 | 0 | 0 | 0 | 36 | 36 | 36 |
| 0x004111c0 enter#2 (window end) | 3642 | 301 | 0 | 0 | 0 | 36 | 36 | 36 |
| 0x00539ec0 first enter | 3642 | 301 | 0 | 1 | 0 | 74 | 73 | 72 |
| 0x00547230 first enter | 3664 | 302 | 0 | 20 | 1 | 105 | 85 | 73 |
| 0x00539900 first enter | 13498 | 1195 | 1 | 12623 | 30 | 17169 | 4545 | 102 |

Classes (`siblings538c80/classes_c1.tsv`):

| rva | size B (brief) | match % | before warp / to anchor / at window end / total | first call | class |
|---|---|---|---|---|---|
| 0x00539ec0 | 2033 | 12.4 | 0 / 0 / 0 / 36865 | tick 301 (race tick 2), N 3642 | **B** |
| 0x00547230 | 529 | 28.4 | 0 / 0 / 0 / 132 | tick 302 (race tick 3), N 3664 | **B** |
| 0x00539900 | 1469 | 12.4 | 0 / 0 / 0 / 1745 | tick 1195, N 13498 | **B** |
| 0x00538c80 (context, not owned) | | | 0 / 0 / 36 / 53488 | | A |
| 0x00538d60 (context, not owned) | | | 0 / 0 / 36 / 14878 | | A |
| 0x00487280 (context, not owned) | | | 0 / 0 / 36 / 276 | | A |

Result: class A 0, class B 3, class C 0. In race tick 1 (first 0x004111c0 call, enter to leave) 0x00487280, 0x00538c80 and
0x00538d60 each run 36 times and none of the three owned siblings runs. 0x00539ec0 is the first owned sibling reached: its first call
is the first counted event after the window closes (same N 3642, snap seq 4 after enter#2), with 0x00538c80 at 74 calls, so it is
reached in race tick 2. The census matches the T2-RACETICK census (verify/census_20261116/census_T2-RACETICK-CENSUS.tsv lines
3804, 3805, 3934: phase race-tick, 1745 / 36865 / 132 calls) and RACE-FRAME-WALL-00426030's 0x00547230 row
(framewall/classes_w2_w1.tsv:255, class B, 0 window calls).

## 3. What follows (rule 26)

- No class A: no source work in this row, so no C: worktree is needed (the 4th C: slot is not requested).
- B becomes rows (roadmap.ps1 add, section RACE), ordered by first-call tick:
  RACE-TICK-SRC-00539EC0 (race tick 2; 36865 calls; ref1 g2s source CRASH 2 of 2),
  RACE-TICK-SRC-00547230 (race tick 3; 132 calls; DIVERGED@302 2 of 2),
  RACE-TICK-SRC-00539900 (tick 1195; 1745 calls; CRASH 2 of 2).
  Expected order on a port arm, from the ref1 counts above: once race tick 1 completes (0x00538d60 bound), race tick 2 reaches
  0x00539ec0 before any other owned sibling, so RACE-TICK-SRC-00539EC0 is the next one to staff.
- C: none.

## 4. Checks run

| check | result |
|---|---|
| mashed_lock status before the arm | free |
| test-slot --status before the arm | slots free, 20.2 GB committed of 63.9 GB, CPU 14% |
| ensure-display / D3D 0x8876086C | not needed (the original arm booted and reached the anchor) |
| census arm c1 | rc 0, install 6 / 0 failed, anchor N 3631 tick 300, dn_warp 108 |
| Ghidra patch-window check | 0 references into +1..+4 of any owned RVA |
| builds, ddkobj check, binder selftest, port arm, replay | not run: census-only row with no class A (no source or bind change) |
| G-CTRL / B gates | not run: no exe change |
| frida-<hash> folders | 0 before; 2 new after; 1 from this arm (frida-24fb..., created 13:21:52 during this row's lock hold) deleted; 1 (frida-c76f..., 13:23:25, created after this arm's log closed at 13:23:23, when RACE-TICK-SRC-00538D60 took the lock at 13:23:24) left |

Raw files cited (SHA-256 in siblings538c80/RAW_SHA256.txt): census/c1/prov.json, c1/meta.json, c1/prov_anchor.json,
c1/prov_warp.json, census/c1.log.
