# RACE-TICK-BULK-BIND-62 checkpoint 1 (run 62, bulk profile)

Base: orch/RACE-BIND-62 @ 5320a9f66. Candidate list: verify/t2_study_20261203/race_states_head.tsv @ f60937fba (on
orch/integration 750372301), phase run, state c4_unbound: 526. Minus the 5 the stack worker owns (0x0045ba10, 0x004721e0,
0x004a842d, 0x00404320, 0x004075a0) and 43 already in bulk roots.txt (cp1 list) = 478 (`candidates_478.txt`). Order: the
tick-1 list (RACE-TICK-CENSUS-TICK1-ORIG) is not committed yet; class A of RACE-TICK-MAP-62 has no c4_unbound outside the
stack worker's 5; so race_run in reach.tsv row order (rva order: reach.tsv has no first-hit ordinal).

Dry-run plan of all 478 as roots (`plan_all_candidates_dryrun.txt`): 184 bind, 156 reuse (an exe body exists already), 138
stop (133 C4 by the frida route with no re/match source, hand-path bodies; 5 file-local). Checkpoint 1 = the first 100
`bind` ones, then:

- 20 dropped before the build: a bound TU of another profile (or another bulk wrapper) already compiles that source as a
  file-local copy, so a second wrapper is a real dual copy (sync UNTAGGABLE DUP-IN-TARGET / CROSS-TARGET). List:
  `cp1_dropped_dualcopy.txt`. Not bound twice. 16 of them were backfilled from the next 16 binds; the 4 that the backfill
  added as dual copies were dropped without backfill. Final cp1 roots: 96 (`roots.txt`, `cp1_roots.tsv`).
- VS2022 build 1: 25 TUs fail to compile as C++ -> `unclean --profile bulk` (cpp_unclean.txt), named stops.
- VS2022 build 2: 4 TUs compile but do not link (LNK2019) -> `stop_reason` lines in state/bulk/rules.tsv:
  0x0041b540 (_FUN_0041af50_body), 0x00432080 (_DAT_0067ecac and 3 more plain extern data), 0x00456c70
  (_PortTop_Bound_00455fe0), 0x00470670 (_PortTop_Local_00470670_0046ddb0 and 2 more).
- VS2022 build 3 and the final build: Build OK. Object build (MASHED_DDKOBJ=1): Build OK.

## Numbers (from this folder's files)

| | n |
|---|---|
| cp1 roots | 96 |
| compiled, linked and bound | **67** (50 match: match.py --bytes BYTE-IDENTICAL + relocheck OK; 17 c4=frida-replay bodies) |
| compile fail (cpp-unclean, named stop) | 25 |
| link fail (named stop) | 4 |
| dropped (dual copy) | 20 |

Bulk plan totals: bind 97 -> 164, reuse 181 -> 307, stop 227 -> 250 (cp1 frozen listing vs now, moved.tsv totals line).
Source checks: `cp1_source_checks.tsv` (`check_sources.py`).

## ddkobj check (object build of this tree, incremental, `cp1_ddkobj_summary.json`)

Head 50a1fec43 (verify/raceload_20261203/tickmap/ddkobj_summary_clean_50a1fec43.json): IDENTICAL 2597/2744, DIFFERENT 93,
refusals 19 (14 externalized-static-register-convention, 1 static-global-unmapped, 4 wrapper-redefines-globals).
This checkpoint: **IDENTICAL 2652/2816, DIFFERENT 111, refusals 19** (same 3 kinds and counts), not-in-map 53 (head 54).
No unit left IDENTICAL; no head-DIFFERENT unit changed; no new refusal. Net: +55 IDENTICAL, +18 DIFFERENT.

Newly DIFFERENT (18), all c4=frida-replay rows bound from their one re/match source by the binder's replay route; every
source unchanged since 2026-11-09 (before the replay promotions of 2026-11-21): class **replay-C4 body** (rule: a
c4=frida-replay body whose source is the replay-verified file). 0x00407be0 (s01/00407be0.c), 0x0040b290 (s02),
0x00415880 (racepath), 0x00416250 (t01g), 0x00441b30, 0x00442440 (s08), 0x004568d0, 0x0045a190 (s09), 0x00459000 with its
file-locals 0x004584e0 and 0x00458a40 (s09/00459000.c), 0x0045c550 (s10), 0x00467350, 0x0046cc40, 0x0046da80 (s11),
0x00477f00 (s12), 0x004809e0, 0x00480b70 (s13). No refused or DIFFERENT unit held a byte-identical function before
(rule 40): none dropped.

## Selftest and other profiles

`porttop_bind.py selftest --applied`: **PASS** (`cp1_selftest_applied.txt`). Regenerated with the tool: gates plan.json,
PortTop_00448220.cpp, PortTop_GatesStops.cpp (0x0041ef60 and 0x00446520 now reuse the bulk bodies, bound_wins), and
`refs --profile raceload` (PortTop_BulkRefs.cpp). moved.tsv: 221 new lines named by `moved`; 2 stale named rows removed
(0x004671a0, 0x004c1c80: cp1 had them unreached, the new roots reach them again, so their line equals the frozen listing).
BINDINGS.tsv via `bindings --profile bulk` (profile tag). Extern guards: 2 sources kept (s01/004093b0.c, s01/00409790.c),
match.py --bytes BYTE-IDENTICAL after the edit (`cp1_externs.txt`); the other 7 guarded sources were reverted (not bound).

Not run at this checkpoint: knob boot + self-test (run at the row's end on the last checkpoint); no game run, no frida
harness (0 frida folders).
