not met (in progress): 0x005ab710 byte-identical under rw9044 /O2 /Ob1 /G5 (617 B, 198/198 instructions), relocheck OK; 0x005ab100 not started yet.

# RESULT RACE-TICK-SRC-005AB710 (run 63, claude3, Opus 5.5 high, 2026-12-03)

state: 0x005ab710 done and committed. 0x005ab100 next (create in Ghidra transiently, write the source, tracker row via re-classify, match).
Branch orch/RACE-TICK-SRC-005AB710 from 758210f95. Worktree D:\MashedWT\RACE-TICK-SRC-005AB710, locked (rule 52).
Row kind: match-only. No game run, no build, no test slot, no frida harness run, no object build. match.py / relocheck / equiv /
equiv_dyn / c4_reclass ran from the D: worktree with MASHED_MATCH_MAIN = the main checkout
(C:\Users\maria\Desktop\Proyectos\Mashed, read-only: tools\vc6pp, tools\vc7ddk, original\MASHED.exe.unpatched). No .worktrees
checkout holds tools\ or original\ (checked: LIB-ROUTE-166, PAD-FIRST-LINK-LAYOUT, RACE-BIND-63, REPLAY-SIMRETURN-COMPARE-62,
STANDIN-CLASS-25-clean, orch-integration), so the main checkout is the only MASHED_MATCH_MAIN that works; the model row
RACE-TICK-SRC-005AB090 used the same.

## 0x005ab710 (44.9% -> 100%)

Head source re/match/s25/005ab710.c at 758210f95: 44.9% (regs 62.6%, ops 74.2%), 196/198 instructions, both rw9044 and ddk
(match_show_head_44.9_005ab710.txt). Final source sha256 27deb5fbd7679d51d5588a2e0d6f76c690c095a35a25822c2313be4ad56c3d02 (LF).

Source changes, each measured on rw9044 (variant files in D:\MashedWT\RACE-TICK-SRC-005AB710_data\var):

| step | change | score |
|---|---|---|
| v1 | struct-pointer form (all accesses through piVar4 = param_5 + 4), switch (param_4) { case 2 / default / case 1, 5 }, the four 0x007dd608..0x007dd614 stores in the original's order (0x005ab775..0x005ab78a: 614, 608, 60c, 610), x >= 0x800 for 0x7ff < x | 53.5 |
| v2 | param_3 copied to a local st at entry (loop uses st, default call uses param_3): original prologue `mov ecx,[esp+0xc]` ... `mov ebx,ecx` (0x005ab714, 0x005ab72a) | 59.1 |
| v5 | state-5 test as `if (piVar4[2] == 5) { piVar4[2] = 3; break; }` then the callback and return: wait block becomes the case-5 fall-through (0x005ab734 `jne 0x5ab794`, 0x005ab736 falls into WaitForSingleObject) and the case-2 / default blocks land after the 0x007dce08 arm as in the original (0x005ab791..0x005ab7b9) | 73.7 |
| g6 | 2 KB alignment as `(uint)x / 0x800 * 0x800`: `shr 0xb; shl 0xb` (0x005ab7dc, 0x005ab803, 0x005ab8d8); `(x >> 11) << 11` and `x & 0xfffff800` fold to `and` | 79.3 |
| g7 | `piVar4[3] += iVar1` before `uVar3 += iVar1` after FUN_005ab980 (0x005ab7f4..0x005ab7fe) | 81.3 |
| g8 | the 0x007dd624 node read into its own local q; in the 0x007dd624 != &0x007dd624 arm, `piVar4 = DAT_007dd608; if (piVar4 && *piVar4) q = piVar4; else piVar4 = q;` and the unlink through q (original keeps the node in eax and piVar4 in esi: 0x005ab85b..0x005ab87f). This also restores the eax/ecx/edx scratch rotation for the rest of the body (0x005ab91b..0x005ab963) | **100.0** |

Sweeps: gen6.py 24 compiles (4 alignment forms x 6 node-select forms), gen7.py 36 (12 statement orders after FUN_005ab980 x 3 unlink
forms), gen8.py 9 node/piVar4 forms (3 at 100%: both, both2, both4; the source uses both4). Scripts in the _data folder (not committed).

Semantics against the head source (read): same stores to the same addresses with the same values; the switch maps 1, 5 to the wait,
2 to the [9] store plus the state test, other values to the state test; the node selected is the same (0x007dd608 when non-NULL and
*0x007dd608 != 0, else *0x007dd624). equiv.py below confirms the final source against the original bytes.

## Checks run (0x005ab710)

| check | result |
|---|---|
| match.py --bytes re/match/s25/005ab710.c (rw9044, /O2 /Ob1 /G5) | 100.0%, 198/198 ins, 617 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL (match_show_final_005ab710.txt) |
| match.py --bytes --toolchain ddk (same source) | 80.3% (regs 98.0%): the bytes select rw9044 (c2 13.00.9044), consistent with L-131 for the RW audio code and with its caller 0x005ab090 |
| relocheck.py re/match/s25/005ab710.c | `0x005ab710 OK checked=27 unchecked=5` (unchecked: the __imp__ReleaseSemaphore@12 / __imp__WaitForSingleObject@8 IAT slots) |
| equiv.py (final source) | `0x005ab710 EQUIV [BYTE-IDENTICAL]` |
| equiv.py (head 44.9% source, 758210f95) | `0x005ab710 NOT-PROVEN branch-condition: region ours +0x0 / orig 0x005ab710: P1('eq',arg32(16),0x1) | P1('eq',0x0,(arg32(16)+-0x1))` |
| equiv_dyn.py --only 0x005ab710 --runs 32 (final) | SAME same=32 inc=0 diff=0, float same=57 inc=7 diff=0 (cross-check only, R49) |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-005AB710.tsv (dry run, no --apply) | `[1/1] 0x005ab710 match PASS byte-identical 617 B, relocheck OK (27/2)`; 1 pass, 0 refused |
| C++ front end (// LANG c++, rw9044) | compiles (`?FUN_005ab710@@YAXIHHHH@Z`); 53.9%, not comparable: under __cplusplus the preamble maps each global as a reference to its fixed address, so the code differs from the C object by construction. The VS2022 exe build is the stack worker's |

## Greps (rule 16 / L-189)

- re/orchestrator/UNCERTAIN_REGISTER.md: 0 hits for 005ab710 and 005ab100.
- verify/provinsitu_ref1_20261121/VERDICTS.tsv:202: `0x005ab710 FUN_005ab710 C2 game audio 44.9 44.9 re/match/s25/005ab710.c True 33 33 2
  b3_060610_084_2 not-covered IDENTICAL-FOR-600` (the replay ran the head 44.9% source). 0 hits for 005ab100.
- re/match/PROVISIONAL.tsv, re/match/ADMITTED.tsv at 758210f95: no 0x005ab710 or 0x005ab100 row.
- hooks.csv:3942: `005ab710,FUN_005ab710,audio,C2,mapped,...` (untouched; the train applies the TSV). No 0x005ab100 row.

## Hand-off to the stack (orch/RACE-BIND-63)

- Take re/match/s25/005ab710.c and re/promotions/RACE-TICK-SRC-005AB710.tsv from this branch (rule 20: merge the TSV with the stack's
  regeneration). If the stack lists 0x005ab710 in PROVISIONAL.tsv, drop that row in the same commit
  (`py -3.12 re/tools/match/prov_drop.py --apply`, then `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` empty).
