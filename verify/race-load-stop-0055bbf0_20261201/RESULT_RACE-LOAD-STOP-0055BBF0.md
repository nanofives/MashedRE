**Not met as a byte match (Decision B): 0x0055bbf0 66.7 -> 68.3% (ddk /O2 /Ob1 /G5), equiv.py NOT-PROVEN, PROVISIONAL (class P3) line replaced with the new verdict line. No arm ran, so no stop moved: the race load still stops at 0x0055bbf0 until the LOAD row binds this body (P4).**

# RACE-LOAD-STOP-0055BBF0 (run 59, WALLS lead, match-only)

Worker: one session for RACE-LOAD-STOP-0055BBF0 and RACE-LOAD-X87-SLOTS. Both rows share one branch,
`orch/RACE-LOAD-STOP-0055BBF0`, based on orch/integration 3451ff0e8. The X87-SLOTS RESULT is
`verify/race-load-x87-slots_20261201/RESULT_RACE-LOAD-X87-SLOTS.md`.
Row kind: match-only. No build, no gates, no game arm, no Frida harness.

## 1. 0x0055bbf0 (379 B, float return, caller 0x0055b940)

| | before | after |
|---|---|---|
| match.py (ddk, /O2 /Ob1 /G5) | 66.7% (regs 66.7, ops 90.5), 171 differing bytes | **68.3%** (regs 68.3, ops 94.4), 159 differing bytes |
| equiv.py (tool commit d1a827e7d) | NOT-PROVEN, x87-region at orig 0x0055bc1e | NOT-PROVEN, same first difference: `fld m4[esp+0x24] \| fld m4[edi+0x10]` |
| PROVISIONAL.tsv | one row, 66.7 | one row, replaced in place, 68.3 |

Source change (`re/match/rwl05/0055bbf0.c`): the point transform is now three sums into a local `V3 tmp` followed by
`out = pos + tmp` per component. The original (0x0055bcfa..0x0055bd5e) computes all three sums first, spills the z sum to
[esp+0x10], then stores `pos.x + sum` and `pos.y + sum` from st(2) / st(1). The old one-expression form left 6 instructions
unmatched at the tail. Three tail forms reach 68.3% (tmp at function scope, tmp in a block, and tmp copied back into `v`).
Scalar float locals give 61.1%.

Residue (not raised): in the quaternion multiply, each `fmul` takes the local `t` (FUN_00546b10's output) as the `fld`
operand and `f->q` ([edi+..]) as the memory operand. The original loads [edi+..] with `fld`, except in the real-part product
at 0x0055bc0e..0x0055bc19, which matches. About 26 more source variants and 16 flag compiles left it unchanged:
- declaration order;
- pointer locals for `&f->q` and `&t`;
- whole-quaternion pointer form;
- RwV3d pointers to the imag parts, by `&t.imag`, a pointer local and a cast;
- float-array access;
- dot-product term order (cl evaluates a flat sum in reverse source order);
- `__inline` (not expanded) and `__forceinline` (expanded, same order);
- flags `/G6`, `/G7`, `/Op`, `/O1`, `/Ox`, `/GB`, `/Ob2` and plain `/O2`, under ddk and rw9044.

PHYS-CRT-2 had already run a 32-way operand-order sweep. The x87 operand order is never admitted (L-126), so the body stays
PROVISIONAL. The variants are in `D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data\v\` (runner `gen.py`, specs `va.py` .. `ve.py`).

equiv_dyn (32 random states, `equiv_dyn_bbf0.tsv`): same 17, differs 15, first difference on the x87 register tuple.
I reran it through a diagnostic wrapper (`D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data\dyn_nofp.py`, `dyn_nofp.txt`). The
wrapper compares FP0 strictly and leaves only FP1..FP7 out. Result: **SAME 32/32**, meaning events, memory writes, fpsw,
integer registers and FP0 agree in every run. Unicorn FP6 / FP7 differ in 15 / 15 runs. FP0 is the float return value.
[UNCERTAIN: which ST(i) unicorn's FP0..FP7 name. Test: one-run probe pushing a known value.]

## 2. "Exits even in count mode"

The stop map (FIX-0055F800-CRASH-2 section 2.1 item 4) traced this exit to the generated stop:
`RlStopLog(..., 1)`, "declared float by 0x0055b940". That stop belongs to the raceload stop file, which the LOAD row
(RACE-LOAD-STOP-00574920) owns. This row does not touch it. Binding this PROVISIONAL body (P4) removes the stop, so the
float-return exit no longer arises on the bound path.

## 3. Checks run

| check | result |
|---|---|
| `match.py --bytes re/match/rwl05/0055bbf0.c` | 68.3%, 373 B, 159 differing unmasked bytes (`match.txt`) |
| `equiv.py re/match/rwl05/0055bbf0.c` (d1a827e7d) | NOT-PROVEN x87-region (`equiv.txt`) |
| `equiv_dyn.py --only 0x0055bbf0 --runs 32` | DIFFERS 17/0/15 on the fp tuple (`equiv_dyn_bbf0.tsv`) |
| diagnostic equiv_dyn with FP1..FP7 left out | SAME 32/32 (`dyn_nofp.txt`) |
| relocheck.py | not run: not a 100% source |
| PROVISIONAL duplicates (`cut -f1 \| sort \| uniq -d` on the branch file) | prints nothing |
| `prov_drop.py` (dry run) | no new drops; this row's sources are not exe-included |
| ddkobj / builds / binder selftest / gates / arms | not run (match-only row; no exe source, no bind state changed) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 19 before and after; no harness run, none created, none deleted |

## 4. Files

- `re/match/rwl05/0055bbf0.c`: tail form, header line.
- `re/match/PROVISIONAL.tsv`: the 0x0055bbf0 row replaced (one row per RVA).
- `re/orchestrator/UNCERTAIN_REGISTER.md`: one line (RACE-LOAD-STOP-0055BBF0, P3 body, new form). The PHYS-CRT lines stay.
- `verify/race-load-stop-0055bbf0_20261201/`: this RESULT, `match.txt`, `equiv.txt`, `equiv_dyn_bbf0.tsv`, `dyn_nofp.txt`.

## 5. Unfinished scope

- Byte match of 0x0055bbf0: blocked by the fmul operand order. No new lever was found, so I am not filing a row. A future
  try would need a compiler-level explanation of cl's commutative-operand canonicalisation.
- In-situ replay of the new source against ref1: the UNCERTAIN_REGISTER line names it.
- Binding the body on the race load (P4): RACE-LOAD-STOP-00574920 owns it (run59_lead_tasks.md, "RVA ownership").

Process note: one helper edit in this session used a bash heredoc (`py -3.12 - <<'EOF'`) to rewrite the 0x0055bbf0
source. The result was checked by reading line 2 back and by match.py. Every later helper is a Python file under
`D:\MashedWT\RACE-LOAD-STOP-0055BBF0_data\`.
