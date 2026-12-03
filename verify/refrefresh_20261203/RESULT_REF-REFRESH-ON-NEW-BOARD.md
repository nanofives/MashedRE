# RESULT REF-REFRESH-ON-NEW-BOARD (run 63, claude3, Opus 5.5 high) — DRAFT

state (2026-12-03 12:33): recipe --tick-raw extended (79059c515, ORACLE-ALLOWED-SET-62 383bcccde: + 0x0068bc00-0x0068c000,
0x00773c00-0x00774000, 0x00911c00-0x00912000, 0x00912800-0x00912c00; RAW_OLD kept in ref_arms.py, RAWSET=old selects it). p4..p6
captured on it 12:27-12:31, same boot, root RO-REF-FIXED-LOAD_root: prov_compare (20aba9d30, git-archive copy) 3 of 3 IDENTICAL-FOR-N
600 (pre_prov.tsv), detorig_ticks 3 of 3 (pre456_ticks.tsv). Frida folders: 6 new over p1..p6, all 6 deleted. After the reboot:
ref1 ref2 c1 c2 c3 (default RAW = the extended list), record.py, then pre p4..p6 vs post c (prov_compare with refs new ref1/ref2,
and p-pair refs), post vs post, pre vs pre; hash scorers on p1..p3 vs post.

state (2026-12-03 12:31): L0 changed the order: pre-reboot controls p1..p3 captured 12:20-12:24 (boot 2026-12-01 18:08:52, runs/p*.md),
pre-reboot compares committed (pre_ticks.tsv, pre_strict_*.tsv, pre_words_raw.tsv). Waiting for the reboot; then ref1, ref2, c1..c3
(`test-slot bash -c 'cd D:/MashedWT/REF-REFRESH-ON-NEW-BOARD && py -3.12 verify/refrefresh_20261203/ref_arms.py ref1 ref2 c1 c2 c3'`),
record.py, then the cross-boot table (pre p vs post c, post vs post, pre vs pre, both scorers).

state (earlier, 12:20 local, before the token-leak reboot) static prep done, no capture started. Done: worktree
D:\MashedWT\REF-REFRESH-ON-NEW-BOARD (locked), branch orch/REF-REFRESH-ON-NEW-BOARD from 1bd70d44b; old refs copied to dated
names and checked; ref root re-filled; driver and pair script written; baseline of the old refs against the run-62 controls
computed (section B). Next, after the reboot: (1) list frida-<hash> folders, (2) `test-slot py -3.12
verify/refrefresh_20261203/ref_arms.py ref1 ref2 c1 c2 c3` (background, 7200000 ms, about 1 min per run), (3) compares (section
C plan), (4) commit + push, (5) pointer change (REFERENCE json), (6) mid-row report "REF-REFRESH new refs ready" to L0.

## A. Prep (done before the reboot)

- Old references, copied, never overwritten (rule 12): `D:/MashedWT/RO-REF-NAME_data/ref1` -> `ref1_board1_20261116`,
  `ref2` -> `ref2_board1_20261116` (and the two .log files). `verify/ro_20261116/raw_sha256_RO-REF-NAME.txt` checks 54 of 54 on
  the originals (still in place, untouched) and 54 of 54 on the copies (path rewritten).
- Root: `D:\MashedWT\RO-REF-FIXED-LOAD_root`, the root ref1 / ref2 ran from on 2026-11-16 (ref1 meta.json "exe"). Its
  `original\` had been removed by the pre-2026-11-20 cleanup; re-filled from `Mashed\original` with
  `py -3.12 scripts/mashedwt_cleanup.py prep` (rc 0, mashed_image.bin sha256 81CC7775...AFCD8). Hashes equal to the 2026-11-16
  record (`REFERENCE_RO-REF-NAME.json`): MASHED.exe b9977dab...fe87, MASHED.exe.unpatched bdcae093...3c0e, gamesave.bin
  bd187881...2a70. Same root path keeps the exe path string (0x00773c4c..0x00773c80) equal to the old refs, so the old-vs-new
  compare isolates the machine, not the folder name.
- Driver `verify/refrefresh_20261203/ref_arms.py`: the RO-REF-NAME argv unchanged (fixed-load recipe: `--read-wait
  --read-wait-rtfs`, load / boot sleep 0, warp at tick 300, 600 ticks, checkpoints 0,1,17,18,299,301,600). ref1 / ref2 go to
  `D:/MashedWT/RO-REF-NEWBOARD_data` (protected prefix RO-REF-), controls to `D:/MashedWT/REF-REFRESH-ON-NEW-BOARD_data`.
  Sidecar `<label>.ctx.json` per run: wall times, Windows boot time, root hashes before / after, lock status, harness head.
- Pair script `verify/refrefresh_20261203/pairs_ticks.py`: detorig_ticks.py per pair with the RO-REF-NAME control rule
  (masks warp_normalize + replay_masks, ignore 0x00614400-0x00614800,0x00771800-0x00771c00), NEW and CONSTANT blocks listed.
  The strict scorer is the committed `verify/match_20261203/src53dea0/repeatability.py` (ORACLE-REPEATABILITY-62's numbers).

## B. Baseline: old refs vs the run-62 controls (existing data, `baseline_oldrefs_ticks.tsv`)

detorig_ticks verdict is IDENTICAL-FOR-N 600 of 600 on every pair (oref1:oref2, oref1 vs c0 c1 d1..d6 x1, oref2 vs c0 d1, c0:c1,
d1:d3): that scorer ends N only on NEW blocks. The board / root differences show up as CONSTANT blocks instead: oref1:oref2 has 8
constant blocks; oref1 vs each plain control has 11, the 3 extra being 0x00773c00, 0x00911c00, 0x00912800 (x1: 10, no
0x00912800; d2: 12, plus 0x0068bc00); control vs control has 5 to 8. ORACLE-REPEATABILITY-62's "control vs ref1 0 of 10" is the
strict scorer (every record, CONSTANT blocks count).

## C. Plan after the reboot (measure, then commit)

1. Capture ref1, ref2 (new), then controls c1, c2, c3 (same root, same recipe), back to back under one test slot.
2. new ref1 vs new ref2: pairs_ticks.py and repeatability.py (strict, allowed set from the new ref pair).
3. c1..c3 vs new ref1 (and ref2): both scorers; differing address set per pair (repeatability words TSV at the checkpoints).
4. Old vs new: new refs vs ref1_board1_20261116 / ref2_board1_20261116, and new refs vs the run-62 pre-reboot controls
   (D:/MashedWT/RACE-TICK-SRC-0053DEA0_data/orig/c0, c1, d1..d6): which words move with the board (0x00911f80), with the
   Windows boot (0x00773d60, a kernel32 pointer), and which stay coin flips (0x00912800, 0x0068bc00).
5. Pointer: a new `verify/refrefresh_20261203/REFERENCE_REF-REFRESH-ON-NEW-BOARD.json` (dir_ref = new ref1, control ref2, argv,
   root, hashes), and `verify/ro_20261116/REFERENCE_RO-REF-NAME.json` gets "superseded_by" naming old and new paths, in one commit.
