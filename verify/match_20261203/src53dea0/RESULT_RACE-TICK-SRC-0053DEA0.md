# RESULT RACE-TICK-SRC-0053DEA0 (run 62, claude3, Opus 5.5 medium, 2026-12-03)

**Update (ORACLE-REPEATABILITY-62, ORACLE_REPEATABILITY.md section 6): the [UNCERTAIN] below is closed. Both the 0x0068bc00 tick-1 words and the 0x007dcc00 / 0x007dd000 single-record blips occur between no-body controls (d2, s0), so they are run variance, not the body.**

**Not matched: 0x0053dea0 stays at 88.8% under rw9044 /O2 /Ob1 /G5 (source unchanged). PROVISIONAL line added with an in-situ ref1
replay: 2 of 5 body runs IDENTICAL-FOR-N 600 of 600 against no-body controls; the other 3 stop at tick 0, before the body is
live, in one block (details below). ref1 call count: 672 calls of 0x0053dea0, all between the warp and the race anchor (race load),
16 of them top-level.**

Branch orch/RACE-TICK-SRC-0053DEA0 from 40746b0f7, worktree D:\MashedWT\RACE-TICK-SRC-0053DEA0; match.py / relocheck / provlink
with MASHED_MATCH_MAIN = the main checkout (read-only). Data D:/MashedWT/RACE-TICK-SRC-0053DEA0_data.

## 1. Match attempt (bounded)

- Extent: pc_funcs.csv 0x0053dea0..0x0053e427, 1416 B; match.py --bytes: 88.8% (regs 93.5%, ops 97.9%), 473/474 instructions,
  1416 B whole symbol, 439 differing bytes from +0x74 (the RACE-LOAD-WALLS-RW-3 source, three earlier rounds and permutation
  searches recorded in its header).
- Tried here (scratch, not committed):
  - the final compare in the original's form `bestScore < DAT_005ceac0`: that block becomes identical (fld bestScore / fcomp
    DAT_005ceac0 / test ah,5 / jp), but the score drops to 86.9% (1414 B: `test ah,5` is 2 bytes shorter than `and eax,0x4100`, and
    the code after it shifts);
  - every valid order of the four median statements (mid, lo, medianKey, hi), with and without the compare change: 60.0% to 88.8%,
    none above the current source.
- Remaining residual (the PROVISIONAL line lists it): the bestValue store scheduled before the size[1] fld (0x0053df7c /
  0x0053df97); the final compare form; one missing instruction, the original's `mov edx, ecx` (a copy of hi) in the
  scale < minExtent arm at 0x0053e076, which keeps hi in edx at the loop join (0x0053e0e4) where this compile uses eax; the median
  block's lea order (0x0053e04a / 0x0053e05b); base / index operand order of two stores (0x0053df12, 0x0053df2e).

## 2. In-situ ref1 replay (PROV-INSITU)

- Body: `re/tools/prov/provlink.py --rvas 0x0053dea0` -> OK, 1424 B (bodies_53dea0.json). The two recursive calls in the blob
  (+0x4a1, +0x509) target the blob's own entry, so the recursion runs inside the body.
- Arms: run_orig.py (the ref1 argv; copy of verify/rwcorehand_20261203/run_orig.py, root REPLAY-SIMRETURN-COMPARE-62_oroot) with
  `--prov ... --prov-rvas 0x0053dea0 --prov-count 0x0053dea0`. Body runs a1, a2, a3, a4; x2 = body + write watch on 0x0068bcec /
  0x0068bcfc from the install. No-body runs: c0, c1 (same time) and x1 (counter only).
- Install: 1 site, jmp_ok true, every body run. Body executed: 16 top-level calls in every body run, calls_boot 0, calls before the
  warp 0, all 16 before the anchor (the race load). The original (x1, counter only): 672 entries, all warp -> anchor.
- prov_compare.py (allowed blocks = blocks that differ between the two controls):

| run | vs c0 / c1 | vs c0 / x1 |
|---|---|---|
| a4 | IDENTICAL-FOR-N 600 of 600 | IDENTICAL-FOR-N 600 of 600 |
| x2 | DIVERGED at tick 0, block 0x00912800 | IDENTICAL-FOR-N 600 of 600 |
| a1, a2, a3 | DIVERGED at tick 0, block 0x0068bc00 | DIVERGED at tick 0, block 0x0068bc00 |

  - 0x00912800 also differs between the no-body runs (c0 / x1), so it is run variance.
  - Block 0x0068bc00: at tick 1 (ckpt201) a1, a2, a3 hold 0x0068bcec = 4 and 0x0068bcfc = a heap pointer; c0, c1, x1 and x2 hold 0
    in both. Tick 1 is before the warp (tick 300), where the body is not installed and has 0 calls, and x2 with the same body does
    not show it. The watch in x2 saw only two stores of 0 at tick 0 (pcs 0x0045a736 / 0x0045a738, in 0x0045a6b0's range).
    [UNCERTAIN] what writes 4 there in a1..a3: the run that watched it did not reproduce it (test: watch 0x0068bcec on more body
    runs until one reproduces).
  - With that block set aside (ticks_ignore_block.py, against c0 / x1): a3 has 0 other differing records in 600; a1 and a2 one
    record each (records 301 and 311) in blocks 0x007dcc00 / 0x007dd000; a4 and x2 0 (ignore68bc.txt).
- Evidence copied: {a1,a2,a3,a4,x2,c0,c1,x1}/ (meta.json, prov.json, prov_install.json), cmp_*_c0c1.json, cmp_*_c0x1.json,
  ignore68bc.txt, RAW_SHA256.txt (ticks.bin and logs).

## 3. Tracker

- re/match/PROVISIONAL.tsv: new row 0x0053dea0 (one per rva, no duplicate), status provisional, the differing instructions listed
  (rule 40, below 90%). Not C4. No promotion TSV (not matched).

## 4. Checks

| check | result |
|---|---|
| match.py --bytes (current source) | 88.8%, not byte-identical |
| provlink | OK, 1424 B |
| body runs installed / executed | 5 of 5, 16 top-level calls each |
| replay verdict | 2 of 5 IDENTICAL-FOR-N 600 of 600; 3 of 5 stop at tick 0 in 0x0068bc00 (pre-warp) |
| PROVISIONAL.tsv duplicate rvas | none |
| frida-<hash> folders | 8 new (my 8 runs), 8 deleted |
