met: 0x005ab090 byte-identical under rw9044 /O2 /Ob1 /G5 (106 B, 0 differing unmasked bytes, 35/35 instructions), relocheck OK (checked 3, unchecked 0); promotion TSV re/promotions/RACE-TICK-SRC-005AB090.tsv passes c4_reclass batch (dry run). Bind not done (stack worker, orch/RACE-BIND-63).

# RESULT RACE-TICK-SRC-005AB090 (run 63, claude3, Opus 5.5 high, 2026-12-03)

state: done. Source final in re/match/s25/005ab090.c (working-copy sha256 a6a96eece718dcf5031e107551596ea5d22155ef2ee317bed1b88f0de46b25a6, LF).
Branch orch/RACE-TICK-SRC-005AB090 from 1bd70d44b. Worktree D:\MashedWT\RACE-TICK-SRC-005AB090, locked (rule 52).
Row kind: match-only. No game run, no build, no test slot, no frida run, no object build. match.py / relocheck / equiv / equiv_dyn ran
from the D: worktree with MASHED_MATCH_MAIN = the main checkout (read-only: tools\vc6pp, tools\vc7ddk, original\MASHED.exe.unpatched).

## What closed it (85.7% -> 100%)

Head residue (match_show_head_85.7.txt, rw9044): 4 instructions in the case-2 arm. The original loads the constant 1 into edx right
after `mov eax,[esp+0xc]` (0x005ab0a7 region: `mov edx,1; push eax; push 0x5ab710`), stores the four zeros from the zero register
ecx, then `mov ecx,[esp+0x24]` (param_6), `mov [eax+0xc],edx`, `mov [eax+0x40],edx`, `mov edx,[esp+0x20]` (param_5),
`mov [eax+0x44],ecx`, `mov ecx,[esp+0x28]` (param_7), `push 0x11`, `push edx`, the four tail stores, `mov [eax+0x48],ecx`,
`call 0x00550670`. The head source hoisted the param_6 load into that second slot (edx) and reused ecx for the 1.

Two source changes, nothing else in the function body changed:

1. `param_2[3] = 1;` is the first statement of the case-2 arm (before the four zero stores). c2 9044 then gives the constant 1 its
   own register (edx) while the zero register ecx is still live, and still sinks the [3] store after the zero stores. With that
   alone the whole first half matched; the second half then loaded param_7 into edx before param_5 (88.6%).
2. `t7 = *(volatile int *)&param_7; param_2[0x12] = t7;` (a local int t7). The volatile read keeps the param_7 load from being
   hoisted ahead of the param_5 call argument, so param_5 takes edx and param_7 takes ecx, and the `push 0x11` / `push param_5` pair
   lands before the tail stores as in the original. The volatile read inline in the store (no local) stays at 85.7%; the local is
   required.

The volatile read of param_6 that the search also used is not needed (minimize.py: vol6 0 and 1 both 100%). The t7 statement may
sit anywhere between the [0x11] store and the [0x12] store (positions 7..10 all 100%); the final source puts it right before its
store. [UNCERTAIN] which declaration in the original made the param_7 read volatile, and which of the two DDK-era compilers built the
object (register line added; neither affects C4 by match).

Search record (scripts and variant sources in D:\MashedWT\RACE-TICK-SRC-005AB090_data, not committed; sha256 of each script below):

| step | compiles | best |
|---|---|---|
| store order / volatile stores of [3], [0x10], [0x11] (sweep1-4, 4096 volatile masks over two orders) | ~4300 | 85.7 |
| flag sweep, 22 flag sets x 2 compilers (flags.py) | 44 | 85.7 (/O2 /Ob1 /G5 and 15 others) |
| head order x switch / if forms x local pointer (sweep5) | 120 | 85.7 |
| inline helper shapes (sweep6), derived constants param_3 - 1 etc. (sweep7) | 108 | 85.7 |
| all 5040 orders of the 7 case statements (sweep8) | 5040 | 85.7 |
| param / field types int, float, void * (sweep9) | 72 | 85.7 |
| match_permute.py --rounds 6 --walk 400 (rw9044) | 2469 | 85.7 (no improvement) |
| volatile reads of param_5 / param_6 / param_7 (sweep10, 11) | 224 | 85.7, first half exact |
| param_5 local placement (sweep12) | 480 | 88.6 |
| param_5 / param_7 locals x placement x volatile (sweep13) | 528 | **100.0** (many forms) |
| minimize.py (which of the levers is needed) | 52 | 100.0 with levers 1 and 2 only |

Script sha256: try1.py 3e80c28b..., sweep13.py 5ef07f41..., minimize.py ddd9e54c..., sweep8.py cbff431e..., flags.py b6cc9b88...

## Checks run

| check | result |
|---|---|
| match.py --bytes re/match/s25/005ab090.c (rw9044, /O2 /Ob1 /G5) | 100.0%, 35/35 ins, 106 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL (match_show_final.txt) |
| match.py --bytes --toolchain ddk (same source) | 100.0%, BYTE-IDENTICAL (both compilers give the same bytes) |
| relocheck.py re/match/s25/005ab090.c | `0x005ab090 OK checked=3 unchecked=0` |
| equiv.py (final source) | `0x005ab090 EQUIV [BYTE-IDENTICAL]` |
| equiv.py (head 85.7% source, 1bd70d44b) | `0x005ab090 EQUIV [FRAME,VALUE-FLOW]` (the head source was already statically equivalent; the stack's PROVISIONAL row says "equiv.py not run on this source") |
| equiv_dyn.py --only 0x005ab090 --runs 32 (final) | SAME same=32 inc=0 diff=0, float same=64 inc=0 diff=0 (cross-check only, R49) |
| equiv_dyn.py --only 0x005ab090 --runs 32 (head 85.7%) | SAME same=32 inc=0 diff=0, float same=64 inc=0 diff=0 |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-005AB090.tsv (dry run, no --apply) | `[1/1] 0x005ab090 match PASS byte-identical 106 B, relocheck OK (3/0)`; 1 pass, 0 refused |
| C++ front end (// LANG c++, c1xx, rw9044) | compiles (`?FUN_005ab090@@YAPAHPAH0HHIHH@Z`), BYTE-IDENTICAL; the VS2022 exe build is the stack worker's |
| prov_drop.py (dry run) on this branch | no 0x005ab090 row on 1bd70d44b (nothing to drop here; see hand-off) |

Not run (match-only row): VS2022 build, object build, ddkobj check, binder selftest, any arm, any replay. No frida harness, so no
frida-<hash> folders were created by this row.

## Greps (rule 16 / L-189)

- re/orchestrator/UNCERTAIN_REGISTER.md: 0 hits for 005ab090 before this row; this row adds one line (compiler attribution and the
  volatile origin).
- verify/provinsitu_ref1_20261121/VERDICTS.tsv:252: `0x005ab090 FUN_005ab090 C2 game audio 85.7 85.7 re/match/s25/005ab090.c True 4
  4 6 b1_023950_014_6 not-covered IDENTICAL-FOR-600`. That replay ran the head 85.7% source (old board). It is not re-run here (ORACLE's
  job). The new source computes the same stores (equiv.py BYTE-IDENTICAL against the original), so the replay verdict carries no
  information the byte match does not already give.
- re/match/PROVISIONAL.tsv and ADMITTED.tsv at 1bd70d44b: no 0x005ab090 row. On orch/RACE-BIND-63 (6c2a61596) PROVISIONAL.tsv:1037
  lists 0x005ab090 (85.7%, NOT-PROVEN).
- hooks.csv:3932: 0x005ab090 C2 (untouched; the train applies the TSV).

## Hand-off to the stack (orch/RACE-BIND-63)

- Take re/match/s25/005ab090.c from this branch (the stack bound the 85.7% file through
  mashedmod/src/mashed_re/Match/PortTop_005ab090.cpp at 6c2a61596). Drop PROVISIONAL.tsv:1037 in the same commit
  (MATCH-PROV-DROP-RULE: `py -3.12 re/tools/match/prov_drop.py --apply`, then
  `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` empty). With the row gone the unit can enter the object build
  as IDENTICAL instead of a provisional body.
- Rule 20: the promotion TSV makes binder plans stale if it merges alone; merge it with (or right before) the stack's regeneration, or
  take re/promotions/RACE-TICK-SRC-005AB090.tsv into the stack commit. Its result column points at this file.
- Under VS2022 the change is semantically neutral: the volatile read of param_7 reads the same stack argument, the store order inside
  the arm is the same set of stores to distinct offsets of param_2.
