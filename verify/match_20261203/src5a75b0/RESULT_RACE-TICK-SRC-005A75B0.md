# RESULT RACE-TICK-SRC-005A75B0 (run 62, claude3, Opus 5.5 medium, 2026-12-03)

**Not byte-matched: 0x005a75b0 raised from 43.5% to 65.1% (ddk and rw9044, /O2 /Ob1 /G5). In-situ ref1 replay with the body executed
(55,932 calls per run): 3 of 3 body runs IDENTICAL-FOR-N 600 of 600 against every pair of 3 fresh no-body controls (9 of 9). No crash.
Bind-ready on the replay; PROVISIONAL row replaced (status provisional, never C4).**

Branch orch/RACE-TICK-SRC-005A75B0 from 57e07f204, worktree D:\MashedWT\RACE-TICK-SRC-005A75B0, match.py / provlink with
MASHED_MATCH_MAIN = the main checkout (read-only). Data D:/MashedWT/RACE-TICK-SRC-005A75B0_data.

## 1. Match

- Extent pc_funcs.csv 0x005a75b0..0x005a7800 (593 B). Before: ddk 43.5% (180/186 ins), rw9044 39.2%.
- Flag sweep on the old source (ddk and rw9044: /O2 /Ob1 /G5, /O2 /G6, /O2, /Ox /G6, /Op, /Oy-, /O1): none above 43.5%.
- Rewrite (re/match/s25/005a75b0.c, commit 14cf86b45): distance held in the union u; sum `dz*dz + (dy*dy + dx*dx)` (a sweep of all
  36 statement / sum orders, scratch sweep_dist.py, picked the one whose x87 sequence is the original's: dy*dy, dx*dx, add, dz*dz,
  add); far / near arm with d / n locals; near test `!(near*near > dist)`; the sort loop as for(;;) with the two continue arms
  (0x005a7714..0x005a7765); insert / append tails shared. Score now **65.1% under both ddk and rw9044** (192 vs 186 ins).
  /Oa, /Ow, /Os, /Og variants: none higher.
- Residual (listed in the PROVISIONAL row): the original holds 1 in ebx (mov ebx,1; test bl,al; test byte [ecx+0xc],bl at
  0x005a7705; or eax,ebx twice), here immediates and the flags word cached in ebx; dx/dy/dz as fld field / fsubr global there,
  fsub here (the squares are bit-identical); near/far stack moves scheduled differently; the gain = 1 block (0x005a76af) placed after
  the gain arm here; stack slot offsets. relocheck BAD (not byte-identical, offsets shift).
- Semantics checked against the original's branch forms from the --show listing: the near test jumps to the end on unordered
  (and eax,0x4100 / jne), the far test enters the gain arm on unordered (test ah,5 / jp 0x005a76b7); the source follows both.

## 2. In-situ ref1 replay (PROV-INSITU)

- Body: re/tools/prov/provlink.py --rvas 0x005a75b0 -> OK, 608 B (bodies_5a75b0.json, sha in RAW_SHA256.txt).
- Arms (run_orig.py = the ref1 argv, root D:\MashedWT\REPLAY-SIMRETURN-COMPARE-62_oroot, arms.sh, arms.log), 09:35-09:42 one after
  another under test-slot and the game lock (after the merge train released it): c1, c2, c3 no body; b1, b2, b3 body
  (`--prov ... --prov-rvas 0x005a75b0 --prov-count 0x005a75b0`); x1 counter only.
- Install: jmp_ok true, 0 install failures, every body run. Body executed: calls_boot 88, calls_before_warp 93, calls_to_anchor
  197, calls_total 55,932 in each of b1..b3 (prov.json); x1 (original, counted) 55,932, the same.
- Oracle allowed set, stated: prov_compare.py RUN REF_A REF_B (allowed = blocks the two no-body controls differ on, 10 or 12 blocks
  here) plus its mask rows (warp_normalize.tsv, replay_masks.tsv).

| body run | vs c1/c2 | vs c2/c3 | vs c1/c3 |
|---|---|---|---|
| b1 | IDENTICAL-FOR-N 600 of 600 | 600 of 600 | 600 of 600 |
| b2 | 600 of 600 | 600 of 600 | 600 of 600 |
| b3 | 600 of 600 | 600 of 600 | 600 of 600 |

  (cmp_<run>_<refs>.json)
- Second view, one fixed allowed set (repeatability.py, the ORACLE-REPEATABILITY-62 rule: the 10 blocks ref1 and ref2 differ on, plus
  the masks): every pair among c1, c2, c3, x1, b1, b2, b3 is IDENTICAL-FOR-600 (21 of 21). Against ref1 / ref2 every run differs
  only in 0x00773c00 and 0x00911c00 (the exe path / kernel32 pointer and 0x00911f80, the machine values recorded in
  ORACLE_REPEATABILITY.md), controls and body runs alike (repeat_pairs.tsv, repeat_summary.txt). No 0x0068bc00 / 0x00912800 /
  0x007dcc00 run-variance case occurred in these 7 runs.

## 3. Tracker

- re/match/PROVISIONAL.tsv row 0x005a75b0 replaced (one row, no duplicate rva): 65.1, the differing instructions, replay verdict,
  evidence this file. Not C4, no promotion TSV.

## 4. Checks

| check | result |
|---|---|
| match.py (ddk / rw9044) | 65.1% / 65.1%, not byte-identical |
| provlink | OK, 608 B |
| body installed / executed | 3 of 3, 55,932 calls each |
| replay | 9 of 9 IDENTICAL-FOR-N 600 of 600; 21 of 21 pairs under the fixed ref1/ref2 set |
| crash | none |
| PROVISIONAL.tsv duplicate rvas | none |
| frida-<hash> folders | 7 new between the before / after lists (frida_new.txt). 6 deleted: mtimes 09:36:38, 09:37:36, 09:38:33, 09:39:30, 09:40:43, 09:41:47 match the c1, b1, c2, b2, c3, b3 exits. 1 left (frida-6409b248..., mtime 09:35:40, before c1 ended, while the merge train had just released the lock), not proven mine. x1 has no folder matched. |
