# RESULT RACE-TICK-SRC-005AFA00 (run 62, claude3, Opus 5.5 medium, 2026-12-03)

**Not byte-matched: 0x005afa00 raised from 74.7% (ddk) to 83.3% (rw9044 /O2 /Ob1 /G5). In-situ ref1 replay with the body executed:
3 of 3 body runs IDENTICAL-FOR-N 600 of 600 against every pair of 3 fresh no-body controls (9 of 9). No crash.**

Branch orch/RACE-TICK-SRC-005AFA00 from c3af30c6f, worktree D:\MashedWT\RACE-TICK-SRC-005AFA00, match.py / provlink with
MASHED_MATCH_MAIN = the main checkout (read-only). Data D:/MashedWT/RACE-TICK-SRC-005AFA00_data.

## 1. Match

- Extent re/console/pc_funcs.csv 0x005afa00..0x005afcee (751 B). Before: ddk 74.7% (250/285 ins); the same source under rw9044
  82.5% (292/285).
- Source now `// TOOLCHAIN rw9044`, plus two changes: the w[0x13] arm written `!= 0` first (82.9%), and the early return-0 exits of
  case 1 / case 2 joined at one `fail` label with the `found == 0` exit (83.3%, 287/285 ins). Commit 590424723.
- Residual (the PROVISIONAL row lists it): return-0 exit copies (the original jumps to shared exits, je / jne 0x005afbdf, and keeps
  its own pop/ret copies elsewhere, cmp edi,ebp / jne 0x005afbe9); register choice at the two FUN_005a9ff0 list-head setups; the
  rest are shifted jump targets. Bounded by the 11:00 deadline; not tuned further.

## 2. In-situ ref1 replay (PROV-INSITU)

- Body: re/tools/prov/provlink.py --rvas 0x005afa00 -> OK, 768 B (compiled with the source's rw9044 toolchain; bodies json in
  D:/MashedWT/RACE-TICK-SRC-005AFA00_data/prov_5afa00.json).
- Arms (run_orig.py = the ref1 argv, copy of verify/match_20261203/src5a75b0/run_orig.py, root
  D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_oroot; arms.sh): c1 (10:00), b1 (10:01), c2 (10:02), b2 (10:03), c3 (10:04); b3 waited on the merge
  train's PRIORITY-HOLD from 10:04 and ran to 10:18, x1 (counter only) to 10:21 (lockstatus in the data folder).
- Install: 2 sites (body + counter), jmp_ok true, 0 failures, b1, b2, b3. Body executed: calls_boot 0, calls_before_warp 0,
  calls_to_anchor 0, calls_total 4 in each (prov.json); x1, the original counted, 4 with the same split: all 4 calls fall after the race anchor, inside the 600 ticks.
- Allowed set, stated: prov_compare.py RUN REF_A REF_B (allowed = the blocks the two no-body controls differ on, 8 to 10 here) plus its
  masks (warp_normalize.tsv, replay_masks.tsv).

| body run | vs c1/c2 | vs c2/c3 | vs c1/c3 |
|---|---|---|---|
| b1 | IDENTICAL-FOR-N 600 of 600 | 600 of 600 | 600 of 600 |
| b2 | 600 of 600 | 600 of 600 | 600 of 600 |
| b3 | 600 of 600 | 600 of 600 | 600 of 600 |

- Fixed ref1/ref2 allowed set (repeatability.py, ORACLE-REPEATABILITY-62 rule): c1, c2, x1, b1, b2, b3 IDENTICAL-FOR-600 in every pair (15 of 15); c3
  differs from each of them in block 0x00773800 at records 94..138 (45 records). c3 is a no-body control, so that block is run
  variance on this evidence. Every run differs from ref1 / ref2 only in 0x00773c00 and 0x00911c00 (the machine values recorded in
  verify/match_20261203/src53dea0/ORACLE_REPEATABILITY.md). Files: repeat_pairs.tsv, repeat_words.tsv, repeat_summary.txt,
  cmp_*.json.

## 3. Tracker

- re/match/PROVISIONAL.tsv: new row 0x005afa00 (no earlier row, no duplicate rva), status provisional, the differing instructions.
  Not C4, no promotion TSV.

## 4. Checks

| check | result |
|---|---|
| match.py (rw9044) | 83.3%, not byte-identical |
| provlink | OK, 768 B |
| body installed / executed | 3 of 3 runs, 4 calls each |
| replay | 9 of 9 IDENTICAL-FOR-N 600 of 600 |
| crash | none |
| PROVISIONAL.tsv duplicate rvas | none |
| frida-<hash> folders | 11 new between the before / after lists (frida_new.txt). 4 deleted: mtimes 10:00:35, 10:01:32, 10:02:30, 10:03:30 match the c1, b1, c2, b2 exits. 7 left: their mtimes (09:59:25, 10:17:16 to 10:20:04) fall before c1 or inside the merge train's lock window, or do not match an exit of mine (c3 10:04:51, b3 10:18:44, x1 10:21:01), so they are not proven mine. |
