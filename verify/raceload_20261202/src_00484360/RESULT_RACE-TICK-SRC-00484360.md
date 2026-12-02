not met yet (source row, in progress): 0x00484360 source BYTE-IDENTICAL + relocheck OK; bind, builds, ddkobj, selftest and replay not run yet (wait for a C: slot)

# RESULT RACE-TICK-SRC-00484360 (run 61, G2, race-path top-down row)

Row: no-row frame-render stop 0x00484360 (309 B, caller 0x00484580 through 0x004844a0). Census
RACE-TICK-CENSUS-NOROW-WEAK @ aa1257f50 (verify/raceload_20261202/census_norow/RESULT_RACE-TICK-CENSUS-NOROW-WEAK.md):
class A, 24 window calls, 50879 calls in 600 ticks.
Branch orch/RACE-TICK-SRC-00484360, base 5d850fb38, worktree D:\MashedWT\RACE-TICK-SRC-00484360 (no C: slot yet).

## 1. What the function is (from the disassembly, 0x00484360..0x00484494)

- 0x004844a0 pushes it as a callback: `push 0x484360` at 0x004844b3, argument of FUN_004e5820(world, cb)
  (re/match/racepath/004844a0.c line 72).
- One stack argument (`mov edi,[esp+0x20]` at 0x00484366), returned in EAX on every path (0x00484430, 0x0048448c).
- Calls, in order: FUN_00543dc0(arg, 0) at 0x0048436d; the slot at DAT_007d3ff8 + 0xe8 (`call [ebx]` at 0x00484392)
  with (FUN_0055dec0(r), 0x005ceb8c); FUN_00550bc0(r) at 0x00484395; FUN_00543e00(r, 0..3) at 0x004843bf..0x004843e3
  into four stack floats; FUN_0047c270(&floats) at 0x00484402; FUN_0047c2d0(arg + 0x60) at 0x00484412;
  FUN_0055dec0(0x0066d728) at 0x0048443e; FUN_004292d0 / FUN_004292c0 at 0x00484455 / 0x00484461;
  FUN_00484280 with the argument in ECX at 0x00484474.
- Writes: DAT_006cfc88 += word [arg+0x84] (0x004843b3), DAT_006cf06c += 1 (0x004843b9),
  DAT_006cf888[DAT_006cfc90] = arg and DAT_006cfc90 += 1 (0x00484423 / 0x0048442b), DAT_006cf068 += word [arg+0x84]
  (0x00484480), DAT_006cfc8c += 1 (0x00484486).
- Every callee has a hooks.csv row at C4: 0x00543dc0, 0x00543e00, 0x00550bc0, 0x0047c270, 0x0047c2d0, 0x00484280
  (also 0x0055dec0, 0x004292d0, 0x004292c0).

## 2. Source and match

Source: re/match/racepath/00484360.c (flags `/O2 /GS /Ob1`, DDK cl 13.00.9176 / c2 13.00.9178, the flags of its TU
neighbours 0x004844a0 / 0x00484580 / 0x00484280). 0x00484280 is a same-TU static with the ECX convention, so its text
(re/match/s14/00484280.c, 100%) is in the file as a `static` without a MATCH line.

| check | result | file |
|---|---|---|
| match.py --bytes, first form (L0's run, uncommitted when made) | 84.0% (regs 84.0, ops 87.2), 88 differing bytes of 305 | verify/raceload_20261202/src_00484360/match_L0_run1.txt |
| 13 layout variants (count test `> 0`, goto / else / inverted forms) | 11 at 84.0%; the join variable `vis` and the append-per-test form reach 100% | (scratch, not committed) |
| match.py --bytes, committed source | 100.0% (regs 100.0, ops 100.0), 94/94 ins, 309 B whole symbol BYTE-IDENTICAL | verify/raceload_20261202/src_00484360/match_bytes.txt |
| relocheck.py | OK, checked=29, unchecked=0 | verify/raceload_20261202/src_00484360/relocheck.txt |

match.py ran from the D: worktree with MASHED_MATCH_MAIN=C:\Users\maria\Desktop\Proyectos\Mashed (L0's authorization,
re/tools/match/match.py lines 41-46).

## 3. Trackers

- hooks.csv had no row for 0x00484360. c4_reclass.py batch (dry run) refused the promotion with "no hooks.csv row".
  The C1 row is added with re/tools/c1_add.py (re-classify skill, "C1 row for a game function that has none"),
  subsystem `render`. Its TU neighbours 0x00484280 / 0x00484310 / 0x004844a0 / 0x00484580 carry `debug-overlay`, which
  c1_add refuses (not in its canonical list, re/tools/c1_add.py:30). `render` is chosen because the function is the
  world atomic render callback that every race frame runs (50879 calls in 600 ticks, census above); a refile is a
  class P2 question, not part of this row.
- Promotion TSV re/promotions/RACE-TICK-SRC-00484360.tsv (route match). Dry run after the C1 row: 1 pass,
  "PASS byte-identical 309 B, relocheck OK (29/0)" (verify/raceload_20261202/src_00484360/c4_reclass_dry.txt).
  Applied by the merge train, not on this branch.

## 4. Binder dry run (plan only, nothing written)

`py -3.12 re/tools/bind/porttop_bind.py plan --profile renderframe` on this branch (roots from
state/renderframe/roots.txt; the pending promotion TSV is read as applied): 270 rvas, reuse 118 / bind 109 / stop 43
(verify/raceload_20261202/src_00484360/renderframe_plan_dry.txt). Against the committed
re/tools/bind/state/renderframe/plan.json the plan changes 8 rvas: 0x00484360 stop -> bind (its source), and its
callee closure enters the plan: bind 0x0047c270, 0x0047c2d0, 0x00543e00, 0x00478030, 0x004780c0; reuse 0x00543dc0,
0x00550bc0. 0x0047c270 / 0x0047c2d0 already have exe bodies (Match/MatchS13_0047c270.cpp, MatchS13_0047c2d0.cpp per
hooks.csv), so the `samesrc` step must decide alias or a second copy at bind time.

## 5. Not done yet (waits for a C: slot, L0 / G2)

- Binding on renderframe (0x00484360 is a named stop in Match/PortTop_RenderFrameStops.cpp:125-128 and a `#define` in
  Match/PortTop_00484580.cpp:13), rule 32 (orch/RACE-BIND-61 or rebase on the merged head + regenerate).
- VS2022 build, object build, ddkobj check, binder selftest --applied, ref1 replay.
