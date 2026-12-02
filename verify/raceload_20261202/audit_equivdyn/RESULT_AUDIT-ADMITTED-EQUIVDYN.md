62 admitted / 0 rest on equiv_dyn alone or as the deciding step, 38 use equiv_dyn as a required gate beside a static equiv.py proof / of those 5 are linked on raceload or raceframe (1 through its admitted body). Verdict on 0x00487180: admitted on the static equiv.py proof, not on "32 of 32"; no summation-order change is open in it, but the equiv.py side of that claim is [UNCERTAIN].

# RESULT AUDIT-ADMITTED-EQUIVDYN (run 61, evidence row, read-only)

Branch `orch/AUDIT-ADMITTED-EQUIVDYN` from 43b7b14ed. Worktree D:\MashedWT\AUDIT-ADMITTED-EQUIVDYN. No build, no gates, no table change.
Numbers below come from `audit_equivdyn.tsv` and `audit_equivdyn_summary.txt`, committed in d561cdc17 (same folder as this file).
The TSV regenerates byte-identical from `gen_audit_equivdyn.py` (run twice, md5 279b7b0f8e4843acd107f814eb015ccf both times).

## 1. Counts (d561cdc17, audit_equivdyn_summary.txt)

| number | value | how |
|---|---|---|
| ADMITTED.tsv data rows | 62 | `re/match/ADMITTED.tsv` at 43b7b14ed, comment line and header excluded |
| static verdict not EQUIV (equiv_dyn would decide) | 0 | all 62 verdict cells are `EQUIV` (59) or `EQUIV-IF-CALLERS-IGNORE(..)` (3: 0x0045a3a0, 0x005aa3d0, 0x005bce80) |
| equiv_dyn alone | 0 | no row lacks an equiv.py verdict |
| equiv_dyn required gate beside the static proof | 38 | rows whose admitting RESULT states the floor (EQUIV-ADMIT-1 `gen_admitted.py`: refuses any difference or fewer than 8 conclusive runs; EQUIV-ADMIT-A6 "the gate refuses on any difference"; EQUIV-ADMIT-RW "under the 8-run gate"; MATCH-EQUIV-536E90 "8-conclusive floor"; EQUIV-A6-5BE9F0-DYN) |
| gate rows whose recorded counts meet the floor | 38 of 38 | script check; 0 rows with a recorded difference in any of the 62 |
| witness only | 12 | RWAUDIO-TABLE-632BA8 rows. 6 of them are INCONCLUSIVE (0 conclusive runs) in both modes and are still admitted, RESULT_PORT-TOP-RWAUDIO-TABLE-632BA8.md:68 "the cross-check is a witness" |
| cross-check reported, gate not stated | 12 | RESULTs of 5441F0, 420050, PORT-TOP-08, REACH-6, AUDIO-STACK, AUDIOINIT-SPLIT, 5AA3D0, 5AEF30, 555360-REFRESH, 0045AC2A, RACE-TICK-SRC-00487280 |
| gate rows linked on raceload or raceframe (plan.json, any class) | 5 | 0x00429310, 0x0047cea0, 0x0048a4e0, 0x004c18c0 and 0x00484de0, all raceframe `bind`; none on raceload |
| of those, linked as the admitted body (plan class `admitted`) | 1 | 0x00484de0 on raceframe. The other 4 link a replay or match body (class `replay` / `match`), so their admission is not what runs |
| all 62: bind or reuse | raceload 1, raceframe 5 | the raceload one is 0x00487180 (class `admitted`); `stop` entries (0x00417450 on raceframe) are not counted |

Plan files: `re/tools/bind/state/{raceload,raceframe}/plan.json` at the branch tree. The audio-path admitted rows (the 12 RWAUDIO bodies and similar) are in the audio profile, outside the two asked about.

## 2. Reading of "rests on equiv_dyn"

`equiv_dyn.py` is a separate Unicorn cross-check (its header says so); `equiv.py` is the static proof and prints the verdict. In every
admitting RESULT the verdict line is the equiv.py line. equiv_dyn enters in two ways only:
(a) a veto and floor in the admission gate (38 rows), (b) a reported number (24 rows). Rule 35 as worded ("alone or as the deciding
step") therefore matches 0 admitted rows today. A row where equiv_dyn is a required gate still has an exposure of the MATCH-RAISE-00487280 kind:
a body equiv.py proves and equiv_dyn passes is fine, but a body equiv.py had NOT proven that equiv_dyn passed is where the miss happened (0x00487280 was
NOT-PROVEN `x87-region` and was listed PROVISIONAL, never admitted: RESULT_RACE-TICK-SRC-00487280.md section 1 row 1).

## 3. 0x00487180 (ADMITTED run 60)

Source `re/match/racepath/00487180.c`, 96.2% (12 of 247 B differ), relocheck OK checked=5, equiv.py (tool d1a827e7d) `EQUIV [ORDER,LAYOUT,FRAME,VALUE-FLOW]`
mode frame, rules x87-barrier, x87-motion; equiv_dyn SAME 32/32 default and seeded (RESULT_RACE-TICK-SRC-00487280.md section 1, table row 2).
The ADMITTED.tsv row's verdict cell is `EQUIV`; the 32/32 is its cross-check columns. So the admission rests on the static proof, not on the runtime cases.

Float operations of the original (`float_ops_00487180.txt`, original/MASHED.exe.unpatched, capstone, 39 x87 instructions, 16 arithmetic):

| group | instructions | form |
|---|---|---|
| 3 x fsub | 0x0048718f, 0x00487195, 0x0048719f | r = end - start, per component |
| 3 x fmul by arg t | 0x004871ac, 0x004871b9, 0x004871c1 | r * t |
| 3 x fadd start | 0x004871c9, 0x004871d0, 0x004871d6 | r*t + start, stored to +0x14/+0x18/+0x1c |
| 3 x fmul 0.02 | 0x004871f2, 0x00487200, 0x00487210 | n = tri * 0.02 (global 0x005ce18c) |
| 3 x fadd | 0x0048721c, 0x00487222, 0x0048722c | (r*t + start) + n, memory operand is the stored sum |
| 1 x fmul | 0x00487238 | [0x005cf47c] * t, stored at +0x4c |

Summation order: every output component is a 3-addend sum `((r*t) + start) + n`, association fixed by the store and reload at
0x004871cb..0x00487222. No loop, no accumulation across iterations, no sum over more than 3 terms. A summation-order change could only
reassociate those three 3-term sums, for example `(r*t + n) + start`. The source builds `data->b.x = r.x + start.x` first and then
`n.x + data->b.x` (re/match/racepath/00487180.c lines of the `data->b` stores), the same association. The 12 differing bytes are placement,
per the file's own header: an fxch/fmul pair one slot later (0x004871b3) and the `data->f00` store after the push (0x00487251). In-situ ref1
replay of this very source (b2, b3): IDENTICAL-FOR-N 600 of 600, 0x00487180 executed 96 times, 0 allowed blocks (RESULT_RACE-TICK-SRC-00487280.md section 2).
The ref1 DIVERGED row for 0x00487180 (verify/provinsitu_ref1_20261121/VERDICTS.tsv:178) is the older tlr source at 11.7%, not this file.

Could equiv.py have hidden a reassociation? The x87 state is an ordered term chain: `st.x = mk("X", 0, before, mn, tuple(desc), memval)`
(`re/tools/match/equiv.py:2108`), and "X" is not in `COMMUTATIVE` (`equiv.py:311`), so a different add order gives a different chain term.
That is a code reading, [UNCERTAIN], test in the register (UNCERTAIN_REGISTER.md, row AUDIT-ADMITTED-EQUIVDYN). It is also not run here:
a rerun needs `tools\vc7ddk`, which exists only under `.worktrees\` (match.py:41), and this row's worktree is on D:.

## 4. Checks run

| check | result |
|---|---|
| `git branch --show-current` before every write | `orch/AUDIT-ADMITTED-EQUIVDYN` each time |
| generator run twice | same md5 (279b7b0f8e48...) both runs, 63 lines (header + 62) |
| row count re-read | 62 = `grep -vc '^#' re/match/ADMITTED.tsv` minus the header |
| script gate check | 38 of 38 gate rows meet >= 8 conclusive runs with 0 differences; 0 rows with a difference in either mode |
| float ops | 16 arithmetic x87 instructions counted in `float_ops_00487180.txt`, matches the table above (3+3+3+3+3+1) |
| equiv.py rerun on 0x00487180 | NOT RUN (needs `.worktrees\` vc7ddk, see above) |
| any build, gate, game arm, Ghidra, Frida | none (read-only row) |
| frida-<hash> folders | none created |

## 5. Slips and limits

- Three shell heredocs were used early in the row (a scratch disassembler, the first copy of the generator, one patch of it), against "no heredocs". The committed script was finished with the Edit tool and regenerates as shown; the scratch disassembler is not committed.
- The role column is derived from the text of each RESULT, not from a rerun of any tool. A row classed "cross-check reported, gate not stated" may have been
  checked against the floor by its worker without saying so. Test: rerun `gen_admitted.py` conditions per row; unfinished, listed in the register row.
- `plan.json` shows the class the binder chose, not whether the exe executes the body. Executing on a knob-on arm: not measured here (no arm reaches the race anchor, per RESULT_RACE-TICK-SRC-00487280.md section 4).
- No ADMITTED.tsv, PROVISIONAL.tsv or tracker change was made.

## Files
`audit_equivdyn.tsv`, `audit_equivdyn_summary.txt`, `float_ops_00487180.txt`, `gen_audit_equivdyn.py` (`--orig <MASHED.exe.unpatched>` also writes the float listing).
