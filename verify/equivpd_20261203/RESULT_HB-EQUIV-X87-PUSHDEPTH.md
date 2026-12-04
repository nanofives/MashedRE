HB-EQUIV-X87-PUSHDEPTH: equiv.py --x87-pushdepth (default OFF). Regression over 402 rows: one flip, NOT-PROVEN -> EQUIV for
0x0041c410, push depth only. No EQUIV row changed. 0x00538d60 (b12) stays NOT-PROVEN under the flag (a different rule, section 4),
so its admission does not follow from this row.

state: (2026-12-03) done; branch orch/HB-EQUIV-X87-PUSHDEPTH from ad5dff2b7 (D:\MashedWT\HB-EQUIV-X87-PUSHDEPTH, locked).

# RESULT HB-EQUIV-X87-PUSHDEPTH (run 63, worker)

Worker claude-opus-5-5 medium on claude3. Gates: L0 / parent decision (a), 2026-12-03.

## 1. The change (re/tools/match/equiv.py)

- Flag `--x87-pushdepth` (global X87_PUSHDEPTH, default False). With it off the tool behaves as before (test_equiv.py passes).
- Ctx.text(side, cs, st): an operand `[esp+k]` (esp base, no index, no segment) is written `m<size>[esp0+n]` when its address on the
  current path's symbolic state is exactly esp0 + n (Ctx.esp0_slot: to_lin of the address term is one esp0 term with coefficient 1).
  The depth comes from the path's symbolic ESP (the proof runs per CFG path pair), not from a linear listing. Where ESP is not
  esp0 + constant (a join of different depths, alloca, an unbalanced cleanup, an ESP the proof lost) the old `esp+k` text stays,
  and the rule stays textual (NOT-PROVEN as before).
- run_region takes the text on the state before the instruction runs (a `push [esp+k]` names the slot below its own push).
- Ordering unchanged: x87_rule still requires the same x87 instructions in the same order (now compared by slot) and checks every
  integer instruction that crosses one with `_x87_dep`. Under the flag `_x87_dep` drops only the ESP register read of an x87
  instruction whose operand was normalized (the address base); its memory access is still checked, so a push that writes or reads
  the stored slot is a dependency (x87-motion).
- Documented in the header next to the A1' dead caller-stack limit, at X87_PUSHDEPTH, and in the --help text.

## 2. Tests (re/tools/match/equiv_tests/cases.asm, test_equiv.py test_pushdepth)

| case | flag ON | flag OFF |
|---|---|---|
| pd_push_cross (fstp into esp0-4 before / after `push esi`) | EQUIV | NOT-PROVEN x87-region |
| neg_pd_off4 (mutant i: store 4 off the original's slot after normalization) | NOT-PROVEN x87-region (`fstp m4[esp0-0x8] \| fstp m4[esp0-0x4]`) | NOT-PROVEN |
| neg_pd_pushslot (mutant ii: `push [esp+4]` reading the stored slot crosses the store) | NOT-PROVEN x87-motion (memory esp0-0x4 read against esp0-0x4 written) | NOT-PROVEN |

`py -3.12 -m pytest re/tools/match/test_equiv.py`: 8 passed (cases, references, indirect callers, route audit, summary precision,
push slot, budgets, pushdepth); log/test_equiv_pd.log in the worktree (untracked).

## 3. Regression (verify/equivpd_20261203/regress.py, table regress_x87pd.tsv)

Rows: every ADMITTED.tsv row (65) and every PROVISIONAL.tsv row with a re/match source (336; lifted and hand bodies have none), plus
b12 (verify/equivpd_20261203/wip_00538d60_b12.c as EXTRA): 402. equiv.py with and without the flag, 8 parallel, 900 s timeout.

| OFF -> ON | rows |
|---|---|
| EQUIV -> EQUIV | 72 |
| EQUIV-IF-CALLERS-IGNORE(..) -> same | 29 |
| NOT-PROVEN -> NOT-PROVEN | 298 |
| TIMEOUT -> TIMEOUT | 2 (0x0043dfd0, 0x0047a020) |
| **NOT-PROVEN -> EQUIV** | **1** |

The flip: **0x0041c410** (re/match/s04/0041c410.c, PROVISIONAL). OFF: `x87-region: region ours +0x342 / orig 0x0041c752 x87
instruction 5 differs: fld m4[esp+0x30] | fld m4[esp+0x2c]`. Site: the original's `fld dword ptr [esp+0x2c]` at 0x0041c808 sits
before `push edx` at 0x0041c80c; ours loads the same slot after that push as `[esp+0x30]` (match.py --show). ON: EQUIV
[ENC,LAYOUT,VALUE-FLOW]. Push depth only, the allowed kind. No EQUIV or EQUIV-IF row changed verdict.

## 4. 0x00538d60 (b12) under the flag

OFF: `x87-region ... x87 instruction 3 differs: fstp m4[esp+0x28c] | fstp m4[esp+0x288]` (site B, region at 0x00538f6b).
ON: site B is accepted and the proof stops earlier, at site A: `x87-motion: region ours +0x0 / orig 0x00538d60: mov edx,m4[eax+0x4]
(ours) moved across x87 instruction 2 fstp m4[esp0-0x334]: memory (ld32(M00(),(esp0+0x8))+0x4)/4 read against (esp0+-0x334)/4
written (fallback: stack address inside a non-linear term)`. The start-copy load through param_2 is not proven disjoint from the
delta.x frame slot: the private-frame assumption (A1) is not applied to a load whose address is a loaded pointer, which is a
separate rule from push depth. So b12 is not admitted by this row; the 00538D60-B admission step was not done.

(Also the PROVISIONAL row of 0x00538d60, the 21.1% source, stays NOT-PROVEN under both.)

## 5. Not done

- No change to ADMITTED.tsv / PROVISIONAL.tsv / re/match sources. No build, no arm, no Frida.
