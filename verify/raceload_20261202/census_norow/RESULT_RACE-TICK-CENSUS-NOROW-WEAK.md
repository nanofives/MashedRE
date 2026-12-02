Class A, ordered by window calls (largest first): 0x00484360 (24), 0x004c52f0 (10), 0x005a8680 (4), 0x00451460 (1), 0x004514f0 (1). All five are class A, none is B or C.

# RESULT RACE-TICK-CENSUS-NOROW-WEAK (run 61, G2, census row)

Scope: the rule-26 census of the run-61 staffing table's no_row rows 0x00484360, 0x00451460 (slot 0x005f3414),
0x004514f0 (slot 0x005f3434), 0x005a8680 (audio OT_TIMER callee stop) and the weak source 0x004c52f0 (12.6%).
The 0x00538c80 siblings (0x00539900, 0x00539ec0, 0x00547230) belong to RACE-TICK-SIBLINGS-538C80 and are not
censused here. No source work, no build.

Branch orch/RACE-TICK-CENSUS-NOROW-WEAK, base 5d850fb38. Every number below comes from a file committed on this
branch: either inherited from the base (path + last commit that touched it) or added by this row's commit (path).

## 1. Window and class definition (the template's)

Same as verify/raceload_20261202/framewall/classify.py (3aab3dd29), which is the rule-26 template of
verify/raceload_20261201/RESULT_RACE-LOAD-STOP-00563020.md sections 1-2 applied to the race frame:

- window = race anchor -> snap `0x004111c0:enter#2` (the second enter of the race frame 0x004111c0, so the window
  holds the first race tick and the first render frame after the anchor);
- A = called in that window; L = called warp -> anchor only; B = not in the window, called later in 600 ticks;
  C = 0 calls in 600 ticks; M = before the warp only. A wall called both in the load and in the window counts as A.

## 2. Census table

| rva | kind (staffing row) | before warp | to anchor | at window end | total (600 ticks) | window calls | class | source of the number |
|---|---|---|---|---|---|---|---|---|
| 0x00484360 | frame-render stop, caller 0x00484580 (row 12) | 0 | 0 | 24 | 50879 | 24 | A | classes_w2_w1.tsv (3aab3dd29); n1 (this commit) same |
| 0x004c52f0 | race-load stop, caller 0x004c1480, source 12.6% (row 39) | 0 | 104 | 114 | 90225 | 10 | A (also L) | classes_w2_w1.tsv (3aab3dd29); n1 same |
| 0x005a8680 | audio-tick callee stop, OT_TIMER (row 41) | 0 | 0 | 4 | 4 | 4 | A | **n1 only (this commit)**; census_T2-RACETICK-CENSUS.tsv (9172afaf3) race-tick 4, agrees |
| 0x00451460 | image code pointer, slot 0x005f3414 index 2 (row 13) | 0 | 0 | 1 | 2725 | 1 | A | trackslot_classes.tsv (881ca96ed); n1 same |
| 0x004514f0 | image code pointer, slot 0x005f3434 index 10 (row 17) | 0 | 0 | 1 | 2725 | 1 | A | trackslot_classes.tsv (881ca96ed); n1 same |

Paths: verify/raceload_20261202/framewall/classes_w2_w1.tsv, verify/raceload_20261202/framewall/trackslot_classes.tsv,
verify/census_20261116/census_T2-RACETICK-CENSUS.tsv, this row's verify/raceload_20261202/census_norow/census_norow_n1.tsv.

Notes on the table:
- The staffing table verify/raceload_20261202/restack/run61_staffing.tsv (43f79b020) gives row 17 as "slot ?". The
  slot is 0x005f3434, index 10 of the TRAINING hook-record table 0x005f33f8, per
  verify/raceload_20261202/framewall/trackslot_codeptr.tsv (base) and trackslot_classes.tsv (881ca96ed).
- The staffing table's ref1_class / ref1_window_calls for rows 12, 13, 17 and 39 (A 24, A 1, A 1, A 10) equal the
  committed census files above; row 41 (0x005a8680) had "-" and is now A 4.
- 0x005a8680: all 4 calls fall inside the window (4 at window end, 4 in 600 ticks, 0 to the anchor). It is not called
  again in ticks 302-599 of n1.
- 0x004c52f0 runs 104 times in the race load (warp -> anchor) and 10 more in the window, so it is class A under the
  template's rule, and also on the load path.

## 3. The arm (n1)

Original-side census arm, the ref1 recipe of verify/raceload_20261202/framewall/frame_census.py (itself
stop563020/slot_census.py), copied as verify/raceload_20261202/census_norow/norow_census.py with this row's root,
data folder, lock label and counter list (count_norow.txt: the five RVAs). 600-tick cap, the same six snaps as that
row's w3 arm. The four RVAs with committed counts ride along as a control.

- Launch: `test-slot py -3.12 verify/raceload_20261202/census_norow/norow_census.py n1 600` (test-slot outside,
  mashed_lock inside: the log shows WAITING behind RACE-TICK-SRC-00538D60, then HELD pid 21488, then released).
- Exe: D:\MashedWT\RACE-TICK-CENSUS-NOROW-WEAK_root\original\MASHED.exe (the patched original, sha256
  b9977dab70607720cf58bc7832937c203b1e0b33ff5896da586baf56aa79fe87), root made with
  `scripts/mashedwt_cleanup.py prep` (original\ plus original\mashed_image.bin, sha256 81CC7775...AFCD8, rule 15).
- Result: detorig rc 0, 600 ticks, 21 checkpoints, `prov install 5 sites, 0 failed`, `prov rows 5 executed 5
  install_fail 0`, warp at N=3525, race anchor N=3633 dn_warp=108, window snap 0x004111c0:enter#2 at seq 5 N=3644
  tick 301. 0 lines matching trap / stop / crash / exception / access violation in n1.log.
- Control: every count of the four control RVAs equals the committed census files cell by cell (section 2).
- Rule 29 (code trap) and rule 21 (ROAUDINIT knobs) govern port-exe knob arms. n1 runs the original MASHED.exe under
  detorig with counters only (0 bodies), so neither applies. This is a census arm, not a load / frame / tick result.
- Classes: `py -3.12 verify/raceload_20261202/census_norow/classify_norow.py n1 verify/raceload_20261202/census_norow/census_norow_n1.tsv`.

Raw files (not committed, D:\MashedWT\RACE-TICK-CENSUS-NOROW-WEAK_data\census\), sha256 in RAW_SHA256.txt:
n1.log aedbedcf...b800f4, n1/prov.json 8c011895...63a036, n1/meta.json 4720129a...475632.

## 4. Checks

| check | result |
|---|---|
| mashed_lock status before the arm | HELD by RACE-TICK-SRC-00538D60 (no PRIORITY-HOLD, no SOLO); the arm queued inside the lock |
| test-slot --status before the arm | 20.8 GB committed of 63.9 GB, CPU 24%; C: 137 GB free, D: 561 GB free |
| arm n1 | rc 0, 600 ticks, 5/5 counters installed and executed, 0 trap/stop/crash lines |
| control (4 RVAs vs committed counts) | identical in every cell |
| 0x005a8680 vs census_T2-RACETICK-CENSUS.tsv (race-tick 4) | agrees (4) |
| frida-<hash> folders | before 2 (frida_before.txt), after 5 (frida_after.txt), 4 new. Deleted 3 (befd08f6, 6afbcee5, feb42395: created while this arm held the machine lock, not in use). Left 1: frida-efd5958b..., in use by RACE-TICK-SRC-00538D60's live detorig b3 (helper PIDs 13944, 5156, 18668), not this row's |
| [UNCERTAIN] claims from reading code | none made; no UNCERTAIN_REGISTER line |

## 5. Unfinished scope

None of the census scope is left. Per rule 26 the five class-A RVAs become source rows (L0 / the lead files them):
0x00484360, 0x004c52f0 (source exists at re/match/s19/004c52f0.c, 12.6%), 0x005a8680, 0x00451460, 0x004514f0.
The 0x00538c80 siblings are RACE-TICK-SIBLINGS-538C80's.

## 6. Files (this commit)

verify/raceload_20261202/census_norow/: RESULT_RACE-TICK-CENSUS-NOROW-WEAK.md, census_norow_n1.tsv, norow_census.py,
count_norow.txt, classify_norow.py, RAW_SHA256.txt, frida_before.txt, frida_after.txt.
