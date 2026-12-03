HB-EQUIVDYN-SUMORDER GREEN: equiv_dyn.py gets a float-mix leg (on by default, 64 runs) that reports the 93.2% 0x00487280 source (9d142523b) DIFFERS 6 of 64 and the 93.6% source (36ad64ba7) SAME 64 of 64; re-run of all 62 ADMITTED rows: 0 DIFFERS, 0 errors, default and seeded legs identical to the base tool except wall-clock inconclusive counts. Rule 35 lifts when this branch merges.

# RESULT HB-EQUIVDYN-SUMORDER (run 62, tool row)

Worker claude-opus-5-5 medium, started on claude2, moved to claude3 by L0 after a claude2 permission prompt blocked a
commit. Branch `orch/HB-EQUIVDYN-SUMORDER` from orch/integration 50a1fec43, worktree `.worktrees\HB-EQUIVDYN-SUMORDER`
(C:, tools\vc7ddk via match.py MAIN). Commits 7d445e9eb (leg + selftest), 7c96aaa4b (fixes after the first 62-row run), this RESULT.
No game build, no gates, no arm, no Frida, no tracker / ADMITTED / PROVISIONAL change.

## 1. Why equiv_dyn said SAME 32 of 32 on the diverging source

Measured on the 93.2% source (`re/tools/match/equiv_dyn_tests/sumorder_00487280_932.c` = 9d142523b), with
`equiv_dyn_tests/diag_float.py` and probes. All four had to change before the run could see the reassociation:

| gap | evidence |
|---|---|
| x87 precision | Unicorn starts at CW 0x037F (64-bit mantissa). Probe: 1.0f + 2^-30 stays 1.0 only at CW 0x007F (PC_24); Unicorn honours PC bits. The game thread runs 0x007F (memory asm-bit-identity-in-asi-not-standalone-pc24) |
| zero inputs | the dot product reads `DAT_0070305c` (0x00487bf2 `fld [0x703060]`, 0x00487bfe `fld [0x70305c]`), in .data BSS (0x00637000..0x00914704, raw size 0x4d000 at 0x005ea000), mapped as zeros; seeded pages are 7 dwords in 8 zero |
| no callee writes | `m->right` = (1,0,0) at 0x00487bf2 in every run: the body stores it (source lines 145-150) and `FUN_004c39b0(&m->right, &n)` rewrites it in the game, but a stub had no side effect, so the sum added exact zeros |
| unobserved sink | w reaches the game only as the double to 0x004a3384 (`sub esp,8` 0x00487bf8, `fstp qword [esp]` 0x00487c27, `call` 0x00487c2a). `equiv.summary(0x004a3384)` = N None / known False, so the stub recorded 0 arguments |

## 2. The float-mix leg (`check_float`, `re/tools/match/equiv_dyn.py`)

Runs after the existing leg (default 64 runs, `--float-runs N`, 0 = off). Every change is gated on `FLOATMIX`, so
`check()` (the default and seeded legs, and equiv_mutate.py, which calls `check()`) is unchanged code.

- pages: dense float words (3 in 4 in 0.5..8, 1 in 4 in 2^-6..2^9, random mantissa and sign, 1 in 8 next to a power of
  two), plus heap pointers and small counts; salted per run.
- .data BSS 0x00637000..0x00915000 unmapped and filled the same way on first touch.
- x87 CW 0x007F before each run (PC_24).
- stub record: (a) for a callee whose summary has no N, the outgoing words from esp+4 the body wrote since the
  previous call, contiguous, up to 4; (b) a stack-address argument compares as the 12 bytes the body wrote there
  (unwritten bytes as None), not as the address (frame slots are equiv.py's FRAME class).
- stub effect: 12 bytes of float words, from the record hash, written through each pointer argument (stack, or
  >= 0x005ea000 outside our sections); equal records write equal bytes.
- only live x87 registers compared (physical TOP..7; Unicorn's FPTAG read is not the hardware tag word: probe gave
  0x1d55 where 0x1fff is due).
- status: DIFFERS if either leg differs; INCONCLUSIVE-FLOAT (never SAME) when the float leg has 0 conclusive runs.
  TSV columns 1-7 unchanged, float columns and status appended.

Not done: a static x87 operand-order check (the brief's "and/or"); equiv.py already gave this source NOT-PROVEN.

## 3. Selftest (`py -3.12 re/tools/match/equiv_dyn_selftest.py`, output `selftest.txt`)

| case | leg | expected | got |
|---|---|---|---|
| 0x00487280 @ 9d142523b (93.2%, ref1 DIVERGED at tick 300) | float | DIFFERS | DIFFERS same=58 diff=6 (every difference traced is the 0x004a3384 double, low word, e.g. run 4: 0x80000000 vs 0xa0000000) |
| same | seeded | SAME (the old miss, recorded) | SAME 32/32 |
| 0x00487280 @ 36ad64ba7 (93.6%, ref1 IDENTICAL-FOR-N 600/600) | float | SAME | SAME 64/64 |
| same | seeded | SAME | SAME 32/32 |

The 93.6% source still differs from the original in frame slots, a double spill and commutative operand swaps
(RESULT_MATCH-RAISE-00487280.md section 3); the leg does not flag those.

## 4. Re-run on the 62 ADMITTED rows (`rerun_admitted.py`, `rerun_admitted.tsv` md5 a1cd952629f576efeecaffaab7cb07ef, log `rerun_admitted.txt`)

Per row: default and seeded legs with the base tool (equiv_dyn.py at 50a1fec43) and this branch's tool, at the
recorded run count and seed 1, plus the float leg (64 runs). 6 parallel jobs.

| float-leg status | rows |
|---|---|
| SAME | 55 (36 with 0 inconclusive) |
| DIFFERS | 0 |
| INCONCLUSIVE (0 of 64 conclusive) | 7: 0x005a6b30 0x005a78b0 0x005ab410 0x005ad030 0x005adb70 0x005ae210 0x005ae610 |
| ERROR | 0 |

- **No admitted verdict changes to DIFFERS.** The 7 INCONCLUSIVE rows: 6 recorded INCONCLUSIVE in both legs at
  admission (5 RWAUDIO witness rows) and 0x005ab410 (default 0/16 recorded, seeded 9/16).
- Base = branch tallies on 60 of 62. The other two: 0x00485b30 (default inconclusive 7 vs 8) and, in the v1 run,
  0x00536e90 (45 vs 46). The base tool alone gives different counts run to run on 0x00485b30 (solo runs: 6, 5,
  7 inconclusive of 16; `rerun_00485b30_solo1.tsv`, `_solo2.tsv`): the 3 s wall-clock limit per leg, not this change.
- Recorded counts not reproduced by either tool: 0x00485b30 (as above) and 0x005ae3a0 seeded (recorded 0/16 SAME, now
  14/16): base and branch agree, so drift since admission, not this row.
- First run (v1, `rerun_admitted_v1.tsv`, before 7c96aaa4b): 0x00417180 float DIFFERS 11 of 64. Cause: the
  outgoing-word capture took a frame word above the one argument of 0x00414030 (summary N=1). Fixed by limiting
  the capture to callees with no N; now SAME 64/64. Four v1 rows ended in ERROR (a stub write past 4 GB); fixed.

## 5. Checks

| check | result |
|---|---|
| `git branch --show-current` before writes | orch/HB-EQUIVDYN-SUMORDER |
| selftest | 4 of 4 PASS |
| 62-row re-run (final tool) | 0 DIFFERS, 0 ERROR, 55 SAME, 7 INCONCLUSIVE |
| PROVISIONAL.tsv duplicate keys | none (file unchanged) |
| ADMITTED / PROVISIONAL / trackers | unchanged |
| build, ddkobj, arms, gates | not run (tool row) |
| frida-<hash> folders | none created (no Frida run) |
| mashed_lock | free at start |

## 6. Rule 35

The float leg reports the 0x00487280 summation-order source as DIFFERS and keeps every admitted row's verdict, so
rule 35 (run61_lead_rules.md: no ADMITTED entry may rest on equiv_dyn alone or as the deciding step) lifts on
merge of this branch. Static equiv.py proofs are unaffected.

## 7. Slips and limits

- One bash heredoc early in the row (against the preamble); it did not write a file. The edit was redone with the Edit tool.
- The float leg catches this case in 6 of 64 runs (11 of 64 reach the 0x004a3384 call). A body whose float paths
  random inputs rarely reach stays weakly covered; equiv_dyn is still a cross-check, not a proof.
- Callee writes are 12 bytes; an out-param smaller than 12 bytes on the stack may clobber a neighbouring local
  whose slot differs between layouts (none in the 62 rows).
