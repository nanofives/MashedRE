HB-EQUIV-FRAME-ESCAPE: equiv.py --frame-escape (default OFF). Regression over 402 rows: no flip from the flag (none -> fe:
0 rows); with --x87-pushdepth as well the only flip is the push-depth one already reported (0x0041c410). Every proven row
(72 EQUIV, 29 EQUIV-IF) keeps byte-identical output. Mutants (i), (ii) and (iii) come out NOT-PROVEN. b12 (0x00538d60)
passes site A under the rule and stops at a third site, orig 0x00539644 (section 4), so RACE-TICK-SRC-00538D60-B
admission STOPS there (waits for run 64).

state: (2026-12-04) done; branch orch/HB-EQUIV-FRAME-ESCAPE, rebased onto orch/HB-EQUIV-X87-PUSHDEPTH e2fc58a08.

# RESULT HB-EQUIV-FRAME-ESCAPE (run 63, worker)

Worker claude-opus-5-5 medium on claude3. Gate: L0 / parent decision (a), narrow rule plus runtime witness, 2026-12-03.

## 1. The rule (re/tools/match/equiv.py, flag --frame-escape, global FRAME_ESCAPE)

- **Assumption, stated in the header:** the caller does not pass a pointer into dead stack below its own esp (at or
  below this function's entry esp0). The tool cannot prove this. Every admission that relies on the rule needs a
  runtime witness: an entry hook logging esp and each pointer argument, with every pointer outside [esp0 - frame, esp0).
  The verdict line names the rule and the lowest frame slot it was used against:
  `[...; ARGPTR-FRAME (caller assumption, lowest frame slot esp0-0x..)]`.
- **Scope:**
  - Only a LOAD at argval + k is covered. argval is the entry argument dword: in strict mode `ld32(M0, esp0+4i)`
    with i >= 1, in default mode the unwritten `arg` atom, or a register copy of either (the same term).
    Not covered: a pointer chased through memory, derived from a global, joined (phi), or rewritten on any path,
    because each of those is a different term (`_argptr`).
  - The other access is an own-frame slot esp0 + n with n + size <= 0 (`_frame_slot`).
- **Where the rule applies, and nowhere else:**
  - the load walk (`load(..., argok)`): the load passes such a store;
  - the x87 motion check (`_x87_dep`): an access tag pair argld / frame.
- **No escape** (`Ctx.argframe_check`), checked after the proof run, also when the run failed. Every load that used
  the rule must not be CFG-reachable (`_cfg_reaches`, loops included) from an escape site on the same side.
  Otherwise the verdict is NOT-PROVEN frame-escape. Escape sites:
  - a store of a value that may hold a frame address: a memory store, a frame store, a push or a stack argument
    (`mentions_frame`: esp0 outside a memory, callee or x87 term, or a join that merged a frame address);
  - any register other than esp holding one at a call.

  A memory, callee or x87 term is opaque, the same list as `Ctx.esp_offsets`. A frame address can only be inside one
  after it was stored or passed, and that store or pass is an escape site already. This matters for b12: the first
  draft counted `fstp [esp+0x264]` at 0x00538d7d as an escape, because its x87 value was loaded through the argument
  pointer, so its term mentions esp0+8 as a load address.
- **Last resort:** with the flag, the proof first runs without the rule, and only a NOT-PROVEN result is run again
  with it. A row proven without the flag keeps its exact result.

  The first regression showed why this is needed. With the rule always on, 6 already-EQUIV rows picked up an
  ARGPTR-FRAME tag they did not need (0x004b61c0, 0x005ace70, 0x005bbdb0, 0x004f0dc0, 0x004f3d40, 0x005afa00), and
  0x004e8440 lost its FRAME class. No verdict changed, but the attribution did. That version was not kept.

## 2. Tests (re/tools/match/equiv_tests/cases.asm, test_equiv.py test_frame_escape)

| case | --frame-escape | without |
|---|---|---|
| fe_arg_cross (arg1+4 load crosses `fstp` into own frame; a join of two frame addresses forces strict mode) | EQUIV, rules include ARGPTR-FRAME | NOT-PROVEN x87-motion |
| neg_fe_store (mutant i: `lea ecx,[esp]; mov [G1+0xc],ecx` before the load) | NOT-PROVEN frame-escape | NOT-PROVEN |
| neg_fe_call (mutant ii: `push &local; call` before the load, argument kept in ebx across the call) | NOT-PROVEN frame-escape | NOT-PROVEN |
| neg_fe_overwrite (mutant iii: pointer = arg1, overwritten with `lea eax,[esp]` on one branch, so [eax+4] is the stored slot) | NOT-PROVEN x87-motion | NOT-PROVEN |

`py -3.12 -m pytest re/tools/match/test_equiv.py`: 9 passed (8 earlier tests plus test_frame_escape).

## 3. Regression (verify/equivfe_20261203/regress_fe.py, table regress_fe.tsv, log log/regress_fe2.log untracked)

The row set is the same as HB-EQUIV-X87-PUSHDEPTH: 65 ADMITTED, 336 PROVISIONAL with a re/match source, plus b12.
That is 402 rows, run 8 in parallel with a 900 s timeout, in three configs: none, fe, and pdfe (--x87-pushdepth
--frame-escape).

| none -> fe | rows |
|---|---|
| EQUIV -> EQUIV | 72 |
| EQUIV-IF-CALLERS-IGNORE -> same | 29 |
| NOT-PROVEN -> NOT-PROVEN | 299 |
| TIMEOUT -> TIMEOUT | 2 (0x0043dfd0, 0x0047a020) |
| any flip | **0** |

- none -> pdfe: the same table, except one flip, 0x0041c410 NOT-PROVEN -> EQUIV [ENC,LAYOUT,VALUE-FLOW]. That is the
  push-depth flip from HB-EQUIV-X87-PUSHDEPTH; the rule is not used there.
- Proven rows whose output text changed none -> fe: 0. Rows where ARGPTR-FRAME was used in a final result: 0. The rule
  proves no existing row on its own; its one target is b12 site A.
- 12 NOT-PROVEN rows changed only their reason text. 7 of them now report frame-escape: 0x00479100, 0x004d4f90,
  0x004da000, 0x00478660, 0x005bbfc0, 0x0055bbf0, 0x0053dea0. In each, the rule would have applied but a frame
  address escapes earlier, and the original failure is kept in the text.

## 4. b12 (0x00538d60) under both flags: third site, admission STOPS

- Site A (0x00538d60 region, `mov edx,[eax+4]` through param_2 against `fstp [esp0-0x334]`) is accepted by the rule.
- The proof stops at: `x87-region: region ours +0x8bd / orig 0x0053961d x87 instruction 9 differs:
  fld m4[esp0-0x33c] | fld m4[ecx+0x4]`.
- The listings (verify/racetick_20261203/src538d60b/{orig_00538d60.asm, ours_b12.asm} on orch/RACE-TICK-SRC-00538D60-B):

  | orig | ours |
  |---|---|
  | 0x00539644 `fld dword ptr [ecx+4]` | +0x8e4 `fld dword ptr [esp+0x26c]` |
  | 0x00539647 `fsubr dword ptr [esp+0x26c]` | +0x8eb `fsub dword ptr [ecx+4]` |
  | 0x00539652 `fld dword ptr [ecx+8]` | +0x8f2 `fld dword ptr [esp+0x270]` |
  | 0x00539655 `fsubr dword ptr [esp+0x270]` | +0x8f9 `fsub dword ptr [ecx+8]` |

  The original loads the [ecx+k] operand and uses the reversed subtract; ours loads the frame operand and uses the
  plain subtract. This is an x87 operand-order difference (fld/fsubr against fld/fsub), not a memory-disjointness
  question, so the rule does not reach it. It is the 0x00539644/52 residue already listed in the 98.1% park.
- Per the brief: no witness run, no ADMITTED change, b12 not placed, PROVISIONAL not touched. The function waits for
  run 64, which needs either a source that emits the original's fld/fsubr order or an x87 commutation rule.
- [UNCERTAIN] Whether fld a / fsubr b and fld b / fsub a give bit-identical results is not checked here. With both
  operands m32 and the same precision control, IEEE subtraction is exact-rounded either way, but that rests on reading,
  not on a run. Test line added to re/orchestrator/UNCERTAIN_REGISTER.md (Unicorn / equiv_dyn sweep over random and
  special floats under PC_24 and PC_53).

## 5. Not done

- No change to ADMITTED.tsv / PROVISIONAL.tsv / re/match sources. No build, no game run, no Frida, so no frida-<hash>
  folders were created (count 0).
