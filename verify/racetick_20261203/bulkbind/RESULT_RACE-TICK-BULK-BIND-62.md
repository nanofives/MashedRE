Bound 126 of 164 roots (122 by bulk wrappers: 95 match, 27 c4=frida-replay; 4 reuse the stack's own wrappers), stopped 38 (32 cpp-unclean, 6 link-unclean), dropped 25 (dual copies); clean trap-1 arm RO_RFWA-f1 = e1 (stop 0x00487de0, race ticks 0, stop report)

# RESULT RACE-TICK-BULK-BIND-62 (run 62, bulk profile, Opus 5.5 medium, claude3)

Branch orch/RACE-TICK-BULK-BIND-62, based on orch/RACE-BIND-62 @ 5320a9f66, merged with orch/RACE-BIND-62 @ cce4a49a3
(`MERGE_cce4a49a3.md`, 89adf22a5), then with the stack tip 2e8862624 (`MERGE_2e8862624.md`, c1e3adf4b). These are merges, not
rebases: the branch was already pushed. Commits: cp1 6c886a5fc + d6e1f4d5b, cp2 4e6062f7d, merges 89adf22a5 and c1e3adf4b,
RESULT 2e0152f7d and this commit. The arm and the numbers below are for the tree of c1e3adf4b. This commit adds only evidence
files under verify/.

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
| merged with the stack tip 2e8862624 (c1e3adf4b), also the clean build | **2732/2909** | **124** | **19** | 53 | `merge2_ddkobj_summary.json`, `merge2_ddk_delta_vs_merge1.txt`, `clean_build_c1e3adf4b.txt` (rva-lint NEW 0) |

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
| `porttop_bind.py selftest --applied` | PASS at cp1, cp2, merge 1 (`final_selftest_applied.txt`) and merge 2 (`merge2_selftest_applied.txt`) |
| VS2022 build | Build OK at cp1, cp2 and on the merged tree (incremental) |
| object build (MASHED_DDKOBJ=1) | Build OK at cp1, cp2 and on the merged tree (incremental); clean worktree build of 89adf22a5: Build OK |
| match.py --bytes + relocheck.py, every new match bind | 98 of 98 BYTE-IDENTICAL, relocheck OK (cp1 50, cp2 48; 95 stay bulk binds after the merge) |
| externs --apply | 2 sources kept guarded (s01/004093b0.c, s01/00409790.c), BYTE-IDENTICAL after the edit; every other guarded source was reverted because it is not bound |
| sync | 0 UNTAGGABLE on the final tree; `sync --dry`: rsp + 0, allowlist + 0 |
| prune | 0 |
| PROVISIONAL.tsv | not touched by this row |
| mashed_lock status before every build / check / arm | free, HELD by other rows, or merge-train PRIORITY-HOLD (cp1 build 1 waited by itself) |
| frida-<hash> folders | 23 before, 0 new after (no harness run), 0 deleted |

## 5. Clean-build arm (rule 45) and knob boots

Clean object build of c1e3adf4b (`clean_build.py`, a copy of the stack worker's tool: git archive into
D:/MashedWT/RACE-TICK-BULK-BIND-62_clean/c1e3adf4b). Object exe ddk_clean_c1e3adf4b.exe sha256 724c376a...; VS2022 exe
80c730f9...; ddkobj and rva-lint as in section 3 (`clean_build_c1e3adf4b.txt`). Root D:/MashedWT/RACE-TICK-BULK-BIND-62_root
(original\ plus original\mashed_image.bin sha256 81CC7775...). test-slot outside, mashed_lock inside.

**RO_RFWA-f1** (run_arms.py, stack RFWA = ROLOADRWCA + OT_RACEFRAME + OT_RENDERFRAME, ROAUDINIT knobs, MASHED_CODE_TRAP=1,
clean build): `arm_RO_RFWA-f1.md`, `RAW_SHA256_RO_RFWA-f1.txt`. STOP REPORT, not a score. Code trap armed (mode 1),
self-test 16647 checks 0 fails. Boot: matched 0x00402750 AppInitialiseOnBootup returned 1. Load completes: race anchor at
tick 300. First call of the bound race frame 0x004111c0 returns. Stop: the render-frame named stop 0x00487de0 (caller
0x0040bde0). Race ticks completed 0. Full-run ref1 compare IDENTICAL-FOR-N 16 of 300, first NEW block 0x67e800 at record 16
(`fd_ref1_RO_RFWA-f1.md`). Anchor-aligned compare 0 of 0 (`fd_ref1_RO_RFWA-f1_aligned.md`). Own-image data pages executable:
no. Both compare files equal RO_RFWA-e1's line for line, apart from the arm name (stack worker, clean build of 2dd5f57af).

Knob boots on the same clean exes (`knob_boot_*.txt`, sha256 in `knob_boot_sha256.txt`):

| boot | env | 0x00402750 path | result |
|---|---|---|---|
| kbs_ddk, kbs_vs | ORIG_TOP + DETERMINISTIC + OT_AUDIOINIT + RWC_CORE + RWC_FRAME (the stack worker's knob boot) | stand-in | rc 0x5257F001 = the designed MASHED_RWC_FRAME end, after 0.6 / 1.3 s |
| kbp_ddk (and kb_ddk / kb_vs of 89adf22a5) | ORIG_TOP + DETERMINISTIC + DET_FRAMES=600 + CODE_TRAP=1 (plain) | stand-in ("0x004924f0 data init: stand-in ... run inside the 0x00402750 stand-in") | AV 0xC0000005 after 1.4 to 3.9 s, the code-trap self-test passes |
| RO_RFWA-f1 | the RFWA arm env (above) | matched ("0x00402750 AppInitialiseOnBootup (matched) returned 1") | the boot passes |

Which env runs which path: an env with MASHED_OT_RACELOAD (the arm) runs the matched 0x00402750. Without it, the boot is the
0x00402750 stand-in (the hand boot chain in Match/PortTop_00402750.cpp / _Pieces.cpp). The stack's knob env ends at the
first present, before the panel load. The plain env runs on into the stand-in's panel load and faults there.

**Crash ruled in against 0x0041b450 (L0 item 2):** plain knob boot, clean VS2022 builds:

| commit | result |
|---|---|
| 33d89abf0 | **PASS**: `WinMain 0x00492370 returned 0 after 600 frames`, rc 0, 8.8 s (`knob_boot_kbp_33d89abf0_vs.txt`, tail `knob_boot_kbp_33d89abf0_tail.txt`) |
| 5320a9f66 | **AV** 0xC0000005 after 3.5 s; the last line is the panel0.dff RpClumpStreamRead (17 atomics), same as on cce4a49a3 and c1e3adf4b (`knob_boot_kbp_5320a9f66_vs.txt`, tail `knob_boot_kbp_5320a9f66_tail.txt`) |

`git diff 33d89abf0 5320a9f66 -- mashedmod` holds 2 rebinds. In the 0x00402750 stand-in, `FUN_0041b450` changes from
`PortTop_StandIn04E_0041b450` to the matched `PortTop_Local_0041b4d0_0041b450`, and its `SI(0041b450, "Panel family")` line is
dropped. The other is the race-frame forwarder 0x0042a6b0 -> 0x004b3d80. The panel0.dff load is the last line before the
fault, so the AV comes with the stand-in boot calling the matched 0x0041b450. The faulting instruction is not pinned: the code
trap does not fire (the fault is in exe code, not in a trapped page), and Windows wrote no WER event. [UNCERTAIN] which
instruction inside 0x0041b450's call tree faults. Test: the plain knob boot of 5320a9f66 under a debugger (the faulting EIP
and its map symbol). The stack worker owns this, and the arm path (matched 0x00402750) is not affected. None of this row's
binds touches it: the AV reproduces on 5320a9f66, the base of this branch, with none of its commits.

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

1. The tick-1 list of RACE-TICK-CENSUS-TICK1-ORIG did not arrive. Every bindable candidate is already rooted.
2. c_emit for bulk (L0 item 3): not possible as data. The bulk wrapper style has no C-unit branch (`MERGE_2e8862624.md`,
   `cemit_trial_errors.txt`: 31 C units failed with C2059 inside `extern "C"`). A binder tool row is needed: `wrapper_text_bulk`
   emits a .c unit without `extern "C"`, the way `wrapper_text` does for `self.cemit`. After that, this row's 38 unclean roots
   (`cp1_unclean.tsv`, `cp2_unclean.tsv`) plus the 59 older bulk cpp-unclean rvas re-plan; the trial plan bound 37 more.
3. 153 c4_unbound candidates already have an exe body (`reuse`) and were not rooted. 136 have no re/match source.
4. The plain knob-boot AV (section 5) belongs to the stack (5320a9f66, 0x0041b450 in the stand-in boot).
