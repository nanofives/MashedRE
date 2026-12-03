Bound 126 of 164 roots (122 by bulk wrappers: 95 match, 27 c4=frida-replay; 4 reuse the stack's own wrappers), stopped 38 (32 cpp-unclean, 6 link-unclean), dropped 25 (dual copies); knob boot AV on the clean build, the same AV on the stack tip cce4a49a3

# RESULT RACE-TICK-BULK-BIND-62 (run 62, bulk profile, Opus 5.5 medium, claude3)

Branch orch/RACE-TICK-BULK-BIND-62, based on orch/RACE-BIND-62 @ 5320a9f66, merged with orch/RACE-BIND-62 @ cce4a49a3 at
the row end (`MERGE_cce4a49a3.md`). Merged instead of rebased because the branch was already pushed.
Commits: cp1 6c886a5fc + d6e1f4d5b, cp2 4e6062f7d, merge 89adf22a5, RESULT: this commit.

## 1. Scope and order

Candidates: verify/t2_study_20261203/race_states_head.tsv @ f60937fba (orch/integration 750372301), phase run, state
c4_unbound = 526. Minus the 5 the stack worker owns (0x0045ba10, 0x004721e0, 0x004a842d, 0x00404320, 0x004075a0) and 43
already listed in bulk roots.txt (RACE-BIND-C4-BULK cp1 list) = **478** (`candidates_478.txt`).
Order: (1) the tick-1 list of RACE-TICK-CENSUS-TICK1-ORIG did not arrive during the row; (2) class A of RACE-TICK-MAP-62 has
no c4_unbound outside the stack worker's 5; (3) race_run in reach.tsv row order (rva order: reach.tsv has no first-hit
ordinal).

Disposition of the 478 (dry-run plans `plan_all_candidates_dryrun.txt`, `plan_remaining_after_cp1_dryrun.txt`):

| | n |
|---|---|
| rooted, `bind` in the dry run | 189 (cp1 116 incl. 16 backfill, cp2 73) |
| of those dropped as dual copies | 25 (cp1 20, cp2 5) |
| roots kept | **164** (cp1 96, cp2 68) |
| not rooted: `reuse` (an exe body already exists, no new compile) | 153 |
| not rooted: `stop` (C4 by the frida route with no re/match source: hand-path bodies; or file-local) | 136 |

## 2. Numbers (final tree, `final_roots.tsv`)

| roots 164 | n |
|---|---|
| compiled, linked, bound by a bulk wrapper | **122**: 95 match (match.py --bytes BYTE-IDENTICAL + relocheck OK, `cp1_source_checks.tsv`, `cp2_source_checks.tsv`), 27 c4=frida-replay |
| bound, body from the stack's own wrapper (both branches bound it; after the merge bulk reuses it) | 4: 0x0041efc0, 0x005b09c0, 0x005b0df0, 0x005b11f0 |
| stop, cpp-unclean (no C++ compile) | 32 (cp1 25, cp2 7) |
| stop, link-unclean (LNK2019) | 6 (cp1 4, cp2 2) |

Unclean lists with the first error each (raise lane): `cp1_unclean.tsv`, `cp2_unclean.tsv`. Most frequent first errors:
C2632 `char` followed by `bool` (raw-typedef sources), C3861 unknown identifier (a callee symbol the wrapper does not
declare), C2065 undeclared DAT_. Dual copies: `cp1_dropped_dualcopy.txt`, `cp2_dropped_dualcopy.txt` (another bound TU
compiles that source as a file-local).

Rule 13 (replay source per RVA): `replay_source_check.py` reads verify/provinsitu_ref1_20261121/PROMOTIONS.tsv and
VERDICTS.tsv, verify/provinsitu_20261111/PROV_VERDICTS.tsv and every RESULT folder the RVA's hooks.csv row or
re/promotions/applied row cites. It takes the source path that each replay table names for the RVA and that file's blob at the
commit that added the RVA's row, then compares them with HEAD's blob. `cp1_replay_source_check.tsv` 17 of 17 SAME,
`cp2_replay_source_check.tsv` 11 of 11 SAME. 27 replay binds remain after the merge (0x005b09c0 now reuses the stack body).

## 3. ddkobj (object build), against the head 50a1fec43 (2597/2744, DIFFERENT 93, refusals 19)

| tree | IDENTICAL | DIFFERENT | refusals | not-in-map | file |
|---|---|---|---|---|---|
| cp1 | 2652/2816 | 111 | 19 | 53 | `cp1_ddkobj_summary.json` |
| cp2 | 2700/2876 | 122 | 19 | 54 | `cp2_ddkobj_summary.json`, `cp2_ddk_delta.txt` |
| merged with the stack cce4a49a3 | 2707/2885 | 124 | 19 | 54 | `merge_ddkobj_summary.json`, `merge_ddk_delta_vs_cp2.txt` |

The refusals keep the same 3 kinds (14 externalized-static-register-convention, 1 static-global-unmapped, 4
wrapper-redefines-globals). At no step did a function leave IDENTICAL, no earlier DIFFERENT unit changed, and no refusal was
added. Rule 40 drops nothing.
Newly DIFFERENT, classified:
- 29 of mine, class **replay-C4 body** (all c4=frida-replay, replay source SAME above): cp1 18 (0x00407be0, 0x0040b290,
  0x00415880, 0x00416250, 0x00441b30, 0x00442440, 0x004568d0, 0x00459000 + file-locals 0x004584e0 / 0x00458a40,
  0x0045a190, 0x0045c550, 0x00467350, 0x0046cc40, 0x0046da80, 0x00477f00, 0x004809e0, 0x00480b70); cp2 11 (0x0048aa50,
  0x004a2be9, 0x004c3c60, 0x00547bf0, 0x0055c230, 0x00578b20, 0x005ae170, 0x005b03e0, 0x005b09c0, 0x005b3020, 0x005b6710).
- 2 from the stack (merge): 0x00463640, 0x005af8f0, class **ADMITTED** (re/match/ADMITTED.tsv EQUIV, RACE-TICK-SRC-AUDIO-62).
- Newly not-in-map 1 (cp2): 0x0048a130, a function of a newly linked unit (re/match/s14/0048a130.c, no C4 tag). It was not
  IDENTICAL before.
Pairs "listed unit -> 100% neighbour that fell back to its VS2022 body": none (no new refusal, no new provisional skip).

## 4. Checks run

| check | result |
|---|---|
| `porttop_bind.py selftest --applied` | PASS at cp1 (`cp1_selftest_applied.txt`), cp2 (`cp2_selftest_applied.txt`) and on the merged tree (`final_selftest_applied.txt`) |
| VS2022 build | Build OK at cp1, cp2 and on the merged tree (incremental) |
| object build (MASHED_DDKOBJ=1) | Build OK at cp1, cp2 and on the merged tree (incremental); clean worktree build of 89adf22a5: Build OK |
| match.py --bytes + relocheck.py, every new match bind | 98 of 98 BYTE-IDENTICAL, relocheck OK (cp1 50, cp2 48; 95 stay bulk binds after the merge) |
| externs --apply | 2 sources kept guarded (s01/004093b0.c, s01/00409790.c), BYTE-IDENTICAL after the edit; every other guarded source was reverted because it is not bound |
| sync | 0 UNTAGGABLE on the final tree; `sync --dry`: rsp + 0, allowlist + 0 |
| prune | 0 |
| PROVISIONAL.tsv | not touched by this row |
| mashed_lock status before every build / check / arm | free, HELD by other rows, or merge-train PRIORITY-HOLD (cp1 build 1 waited by itself) |
| frida-<hash> folders | 23 before, 0 new after (no harness run), 0 deleted |

## 5. Knob boot + code-trap self-test (rule 45: clean build)

Clean worktree `.worktrees/RACE-TICK-BULK-BIND-62-clean` at 89adf22a5, fresh object build. Env: `MASHED_ORIG_TOP=1
MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600 MASHED_CODE_TRAP=1`. Root D:/MashedWT/RACE-TICK-BULK-BIND-62_root (original\
plus original\mashed_image.bin sha256 81CC7775...). test-slot outside, mashed_lock inside. Exe and log sha256:
`knob_boot_sha256.txt`.

| exe | code-trap self-test | knob boot |
|---|---|---|
| object build mashed_re_ddk.exe (ff3a9393...), clean build of 89adf22a5 | PASS (0 of 7 failed) | **AV** 0xC0000005 after 3.9 s |
| VS2022 mashed_re.exe (d937a90e...), clean build of 89adf22a5 | PASS | AV after 3.6 s |
| control: VS2022 mashed_re.exe (c7caf929...), clean build of the stack tip cce4a49a3 (no bulk change of this row) | PASS | AV after 3.3 s, same last line |

All three logs end at the same line. The boot is in the panel load: Panel.piz is mounted, panel.txd has 13 of 13
textures, then `RpClumpStreamRead -> rw::Clump::streamRead (9969 bytes, 17 atomics)` for panel0.dff, and no line follows
(`knob_boot_kb_ddk_tail.txt`, `knob_boot_kb_tip_vs_tail.txt`). The code trap reports no trap. The crash is already on the
stack tip without this row's binds, so this row did not add it. The crashing function is not identified: no handler line,
and Windows wrote no WER event. [UNCERTAIN] whether it is the boot panel path that 5320a9f66 introduced (0x00402750 calls
the matched 0x0041b450). Test: the same knob boot on a clean build of 33d89abf0. This is a stack-branch question for L0 or
the stack worker. No race arm ran here, so there is no score line.

## 6. State changes outside the bulk profile (rule 3, all with the tool)

- gates: `write --profile gates` at cp1. 0x0041ef60 and 0x00446520 now reuse the bulk bodies (bound_wins):
  PortTop_00448220.cpp, PortTop_GatesStops.cpp, gates plan.json.
- `refs --profile raceload` (PortTop_BulkRefs.cpp) after every write.
- BINDINGS.tsv through `bindings --profile bulk` (the profile's tag).
- moved.tsv: lines named by `moved` (cp1 221, cp2 107, merge 5). Stale rows removed: 2 from RACE-BIND-C4-BULK history
  (0x004671a0, 0x004c1c80; the new roots reach them again) and 5 of my own cp2 rows (0x005ad0b0, 0x005ad6a0, 0x005b1140,
  0x005b1240, 0x005b1250).
- state/bulk/rules.tsv: 6 `stop_reason` link-unclean lines. cpp_unclean.txt: +32 (the `unclean` step).
- exe_sources.rsp: the merge listed the 4 shared wrappers twice; the 4 exact duplicate lines were removed.

## 7. Not done, next

1. The tick-1 list of RACE-TICK-CENSUS-TICK1-ORIG did not arrive. Every bindable candidate is already rooted, so the
   list can only reorder or confirm.
2. Raise lane: 38 unclean roots (`cp1_unclean.tsv`, `cp2_unclean.tsv`). The bulk profile keeps `c_emit` false (cp1's
   listing history). Binding the C2632 group as C units (BIND-CUNCLEAN-AS-C) is a profile decision for L0.
3. 153 c4_unbound candidates that already have an exe body (`reuse`) were not rooted: rooting them would change no code,
   only the plans' bookkeeping.
4. 136 candidates have no re/match source at the binder's level: hand-path C4 by the frida route, or file-local.
5. The knob-boot AV is already on the stack tip (section 5).
