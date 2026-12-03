# RESULT RACE-TICK-SRC-00401DA0 (run 62, 2026-12-03)

Verdict: 0x00401da0 is **byte-identical** (match.py --bytes, 309 B, 0 differing unmasked bytes) with **relocheck OK** (17 checked,
0 unchecked) under the XP DDK toolchain with `// FLAGS: /O2 /Oa /GS /Ob1`. The source text is unchanged: the only change is the
added `/Oa`. Promotion TSV `re/promotions/RACE-TICK-SRC-00401DA0.tsv` (route match), `c4_reclass.py batch --tsv` dry run PASS.
Not bound: the binding goes to the stack worker (orch/RACE-BIND-62) through L0.

Worker cmx72o6530y3gpl1bciudaqew (claude3, Opus 5.5 medium), L0 cmx72knp70x3apl1b1615lrfq. Branch `orch/RACE-TICK-SRC-00401DA0`
from orch/REPLAY-PIZ-PROGRESS-CB-429290 @ `38f73d800`, worktree `D:\MashedWT\RACE-TICK-SRC-00401DA0` (match-only work: no build,
no arm). match.py / relocheck run from D: with `MASHED_MATCH_MAIN=C:\Users\maria\Desktop\Proyectos\Mashed`. Row kind: match.

## 1. What closed it

Start: re/match/s01/00401da0.c at 93.5% (`/O2 /GS /Ob1`), residue (b) in its header: 4 instruction slots. Side by side
(`match.py --show`), the original's block after `call 0x00467210` (0x00401e2b) is: 1.0 stores, `fstp [0x636ac4]` at 0x00401e4b,
`or [esi+0xc], 0x20003`, `mov eax, [0x636ac0]` at 0x00401e58, `push edi`, `add eax, 4`, `push eax`, `push esi`, then the nine zero
stores, then `call 0x004c51a0`. The recompiled code kept the `DAT_00636ac0` load behind the nine zero stores through `m` (and hoisted
`push edi` above the 1.0 stores). Disassembly from `original\MASHED.exe.unpatched` (capstone, this session).

Source-only attempts (all scored with match.py, files under `D:\MashedWT\RACE-TICK-SRC-00401DA0_data\v\`):

| attempt | best |
|---|---|
| RW-macro literals `(float)((1.0))` / `((0.0))` / `((0))` | 93.5% |
| zero stores in a comma operand of the first or second argument of 0x004c51a0 | 93.5% |
| all 60 orders of {angle update, 1.0 stores, flags, centre pointer in a local, zero stores} | 96.7% (angle, ones, flags, local centre, zeros); the later block then has the c2 scratch registers one step out of phase (eax / ecx / edx rotated) and one byte short |
| `__inline` helpers (zero stores, zero stores + flags, zeros + call with the centre as a parameter, whole identity + call) | 96.7% / 93.5% / 91.5% |
| a `float one` local, separate 1.0 stores, block-scoped centre local, locals for the second rotate's arguments, `&f->modelling` forms | at most 96.7% |
| match_permute.py on the 96.7% variant (4 rounds, walk 60, 904 compiles) | no gain (its own score 93.5%) |
| flags `/O2 /Oa /GS /Ob1` and `/O2 /Ow /GS /Ob1` on the **unchanged** source | **100.0%**, byte-identical |

`/Oa` (assume no aliasing) lets the scheduler move the `DAT_00636ac0` load above the stores through `m`, which is the original's
order. `/Ow` gives the same bytes. The source keeps `/Oa` (the first of the two).

## 2. Flag consistency in the original TU [UNCERTAIN]

The original's translation-unit boundaries are not known. Neighbours re-scored with their own flags and with `/Oa` added:

| rva | own flags | own | + /Oa |
|---|---|---|---|
| 0x00401000 | /O2 /GS /Ob1 | 100.0% | 89.2% |
| 0x004011f0 | /O2 /GS /Ob1 | 100.0% | 100.0% |
| 0x00401340 | /O2 /GS /Ob1 | 100.0% | 100.0% |
| 0x004013f0 | /O2 /GS /Ob1 | 100.0% | 100.0% |
| 0x00401570 (the caller) | /O2 /GS /Ob1 | 100.0% | 100.0% |
| 0x004015a0 | /O2 /GS /Ob1 | 94.0% | 94.0% |
| 0x00401690 | /O2 /GS /Ob1 | 60.2% | 26.0% |
| 0x004019d0 | /O2 /GS /Ob1 | 76.0% | 77.9% |
| 0x00401f10 | /O2 /GS /Ob1 | 100.0% | 100.0% |
| 0x00401fe0 | /O2 /GS /Ob1 | 46.4% | 31.7% |
| 0x004022a0 | /O2 /GS /Ob1 | 50.7% | 31.4% |

So `/Oa` is not TU-wide over 0x00401000..0x004022a0 as these sources stand: 0x00401000 loses 10.8 points under it. Either
0x00401da0 sits in a separate original TU from 0x00401000, or it used a per-function `#pragma optimize("a", on)`, or another
source form gives the same scheduling without the flag. The byte match with relocheck OK under the recorded per-source flags meets
the C4 match route as written (re/CONFIDENCE.md, L-93). The TU question does not change the bytes. Register line added.

## 3. Checks run

| check | result |
|---|---|
| match.py --bytes re/match/s01/00401da0.c (`/O2 /Oa /GS /Ob1`, tc ddk) | 100.0% (regs 100.0%, ops 100.0%), 92/92 instructions, 309 B, 0 differing unmasked bytes, BYTE-IDENTICAL |
| relocheck.py re/match/s01/00401da0.c | `0x00401da0 OK checked=17 unchecked=0` |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-00401DA0.tsv (dry run) | `[1/1] 0x00401da0 match PASS byte-identical 309 B, relocheck OK (17/0)`, 1 pass, 0 refused |
| neighbour re-score (section 2) | table above |
| exe TU including re/match/s01/00401da0.c | none (grep of mashedmod/src and re/tools/bind/state): the exe still has the named stop `PortTop_RFStop_00401da0`. No build, ddkobj check, selftest or arm needed for a match-only row |
| PROVISIONAL.tsv / ADMITTED.tsv | no 0x00401da0 line (none added) |
| UNCERTAIN_REGISTER / gate_verdicts_manual.tsv grep for 0x00401da0 | one hit, register line 162 (REPLAY-PIZ-PROGRESS-CB-429290 chain walls). No VERDICTS hit |

## 4. Hand-off (for L0 to route to the stack worker, orch/RACE-BIND-62)

Bind 0x00401da0 from `re/match/s01/00401da0.c` (match) in the profile that holds the stop (`PortTop_RFStop_00401da0`, raceframe;
the caller is the file-local `0x00401ee0` in the 0x00401570 source, `PortTop_Local_00401570_00401ee0`). Its callees: 0x00426cf0,
0x00467210, 0x004c51a0, 0x004c4d20, 0x004c5010, 0x004c1480 (bound, Match/PortTop_004c1480.cpp). Rule 20: this promotion TSV should
ride with that binder regeneration. Then the RFWAPZ arm (orch/REPLAY-PIZ-PROGRESS-CB-429290 stack) re-measures callback call 21
onward. Because the source now carries `/Oa`, the object build compiles it with that flag (ddkobj reads `// FLAGS`).
