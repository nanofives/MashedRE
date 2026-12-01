61 of 61 ADMITTED bodies re-run, 0 verdicts changed; selftest cases chk_same, partreg and zxmask fail before, pass after (75/75 on the fixed tool); 0x005646c0 info verdict: EQUIV [ORDER] (was NOT-PROVEN call-sequence); 0x00565260 info verdict: still NOT-PROVEN, frame-mode stop moved from ours +0x50 / orig 0x00565384 to a "stack address is joined" fallback at ours +0xc3 / orig 0x00565503.

# RESULT EQUIV-CHKSTK-EVENT-EQ (tool row, run 58, WALLS lead)

Branch `orch/EQUIV-CHKSTK-EVENT-EQ`, base `orch/integration` @ 9151b7651. Files changed: `re/tools/match/equiv.py`,
`re/tools/match/test_equiv.py`, `re/tools/match/equiv_tests/cases.asm`, plus this RESULT and `equivchk/`.
No ADMITTED.tsv line, no PROVISIONAL.tsv change (scope rule 2).

## (a) Are call events hash-consed? Yes, except `__chkstk`

- Ordinary call events are built with `mk("call", 0, tgt, args, regargs, st.m, st.x)` (head equiv.py:1677, now 1719).
  `mk` interns every term by `(op, w, a)` in `_TAB` (equiv.py:103-110), so two equal calls are one object and the
  identity compare `if ea is not eb` (head equiv.py:2752, now 2794) is intended for them.
- The `__chkstk` event was a plain tuple, `region.events.append(("chkstk", sz))` (head equiv.py:1611). A tuple is a new
  object per side, so `is not` was always true and two equal sizes never matched. That was the real cause.
  Shown by test: case `chk_same` (two identical bodies, `mov eax, 2000h; call __chkstk; ...`) is NOT-PROVEN
  call-sequence `('chkstk', 0x2000) | ('chkstk', 0x2000)` on the head tool (equivchk/selftest_before.txt).

## (b) Fixes

1. **`__chkstk` event interned** (equiv.py:1651-1653): `mk("chkstk", 0, sz)`, so the identity compare works as for calls.
   `why_call` now tests `op != "call"` in place of `isinstance(..., tuple)` and prints the same text as before
   (`('chkstk', 0x2ad8)`). A different size is still a different event (case `neg_chk_size`, NOT-PROVEN call-sequence).
2. **Partial-register terms** (the 0x00565260 NOT-PROVEN). At ours +0x50 / orig 0x00565384 the original's term was
   `and32(ins32(and32(ins32(X, ld16, 0), 0x3ff), ld16', 0), 0x3ff)` (a 16-bit load into BX over stale upper bits, then
   `and ebx, 0x3ff`) against ours `and32(zx32(ld16'), 0x3ff)` form (first detail line of the head run,
   equivchk/info_before.tsv). Three rewrite rules, each one an identity on bits:
   - `bop` and-with-constant over `ins(base, v, lo)` (equiv.py:352-371): set mask bits all inside the inserted field with
     lo = 0 -> `zx(v)`; set mask bits all outside the field -> `base`.
   - `bop` and-with-constant over a single `zx(v)` (equiv.py:372-378): the mask is cut to v's width, and a mask covering all
     of v is dropped (0x00565260 at 0x005653d4: `and32(zx32(ld16(..)), 0xffff)` against `zx32(ld16(..))`).
   - `zx(ext(t, 0, n), w)` with `t.w == w` and every bit of t at or above n known zero -> `t` (equiv.py:222, helper
     `hi_zero` equiv.py:227-237: a constant below 2**n, zx of n bits or fewer, or an and with such an operand).
   The `eq` operand order that also differed (ours `P1('eq', A, B)` against orig `P1('eq', B', A)`) needs no rule: `P`
   sorts eq/ne operands by term id once they are the same term (head equiv.py:410, now 450, `a, b = sorted((a, b), key=lambda t: t.id)`).
   Numeric check of the identities: 200000 random rounds, 0 mismatches (equivchk/identity_check.py, identity_check.txt).

## Selftest (re/tools/match/test_equiv.py)

| case | head tool (9151b7651) | fixed tool |
|---|---|---|
| chk_same | FAIL, NOT-PROVEN call-sequence | PASS, EQUIV |
| neg_chk_size | PASS, NOT-PROVEN call-sequence | PASS, NOT-PROVEN call-sequence |
| partreg | FAIL, NOT-PROVEN ret-memory | PASS, EQUIV [VALUE-FLOW] |
| neg_partreg (mask 0x1ffff) | PASS, NOT-PROVEN ret-memory | PASS, NOT-PROVEN ret-memory |
| zxmask | FAIL, NOT-PROVEN ret-memory | PASS, EQUIV [VALUE-FLOW] |
| neg_zxmask (mask 0x3ffff, movzx dx) | PASS, NOT-PROVEN ret-memory | PASS, NOT-PROVEN ret-memory |

Full run on the fixed tool: `py -3.12 re/tools/match/test_equiv.py` -> 75/75 passed (equivchk/selftest_after.txt),
the 7 reference rows (0x00475a00, 0x0045a3a0, 0x00555360, 0x0048e820, 0x005c4ad0, 0x00556e90, 0x005441f0) unchanged.
Head-tool runs used a copy of the head `equiv.py` loaded as `EQUIV_MODULE=equiv_head_tmp` (sha256 bb42a173...7e5ffa,
deleted after the run, not committed).

## (c) Every ADMITTED body re-run

`re/match/ADMITTED.tsv` holds 61 rows (63 lines minus comment and header; no duplicate RVA). Each row's source was run
through `equiv.check_source(<source>, {rva})` with the head tool and with the fixed tool (equivchk/rerun_admitted.py).

- Before: 58 EQUIV, 3 EQUIV-IF-CALLERS-IGNORE (0x0045a3a0 eax, 0x005aa3d0 ecx, 0x005bce80 eax,ecx) (equivchk/admitted_before.tsv).
- After: identical in verdict, classes, registers and detail for all 61 (equivchk/admitted_after.tsv;
  `diff` of columns rva/verdict/tag/detail empty).
- Every after-verdict equals the verdict recorded in ADMITTED.tsv column 7.

**0 verdicts changed.** No admission rests on the looser comparison.

## Information only (counts only on the merged equiv.py; not acted on)

| RVA | source (a9a9d6e19, orch/RACE-LOAD-WALLS-PHYS-SRC-3) | head tool | fixed tool |
|---|---|---|---|
| 0x005646c0 | re/match/rwps/005646c0.c, sha256 34ac728b...c39353 | NOT-PROVEN call-sequence `('chkstk', 0x2ad8) \| ('chkstk', 0x2ad8)` | **EQUIV [ORDER]**, mode frame, plain EQUIV, so no caller scan is needed for it |
| 0x00565260 | re/match/rwps/00565260.c, sha256 7658c751...ab2c27 | NOT-PROVEN branch-condition, ours +0x50 / orig 0x00565384 | NOT-PROVEN. Frame mode passes 0x00565384 and 0x005653d4 and falls back with "a stack address is joined at (195, 5657603)" = ours +0xc3 / orig 0x00565503; the strict mode then stops at ours +0x50 / orig 0x00565384 on the parameter-slot layout (`(...+0x8)` against `(...+-0x4)`), equivchk/565260_detail_after3.txt |

Raw copies of both sources: `D:\MashedWT\EQUIV-CHKSTK-EVENT-EQ_data\005646c0.c` and `00565260.c` (hashes above).
0x005646c0's admission is a separate step on the merged tool (scope rule 2).

## Checks run

| check | result |
|---|---|
| `py -3.12 re/orchestrator/mashed_lock.py status` | free |
| `py -3.12 re/tools/match/test_equiv.py` (fixed) | 75/75 passed |
| 6 new cases on the head tool | 3 positives FAIL, 3 negatives PASS |
| ADMITTED re-run, head and fixed tool | 61/61, 0 changed |
| 0x005646c0 / 0x00565260 info runs, head and fixed | table above |
| identity_check.py | 200000 rounds, 0 mismatches |
| gates, build, ddkobj, binder selftest | not run: tool row (equiv.py only, no exe code) |
| frida | not run (no harness), 0 frida folders created |

## Not done (unfinished scope, a new open row)

- **0x00565260 "a stack address is joined"** at ours +0xc3 / orig 0x00565503 (frame-mode Fallback raised at equiv.py:2732).
  Whether that is a tool limit or a real source difference is not tested. Proposed row EQUIV-565260-STACKJOIN.
- PROVISIONAL.tsv bodies (1001 rows) were not re-run with the fixed tool; a verdict that moves there to EQUIV
  would be an admission candidate for a later row, not this one.
