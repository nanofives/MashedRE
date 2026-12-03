# TICK1-DISTANCE-62 (run 62, claude3, Opus 5.5 medium, 2026-12-03): what tick 1 and the race_run c4_unbound set still lack

Text-only row. Branch orch/TICK1-DISTANCE-62 from 94b2963a3, worktree D:\MashedWT\TICK1-DISTANCE-62. Every number below is printed
by `py -3.12 verify/tick1_distance_20261203/tick1_distance.py` (output: summary.txt, tick1_states.tsv, race526_reconcile.tsv,
race526_by_dryrun.txt). The script reads each tree's files with `git show <ref>:<path>`; nothing is merged or checked out.

Trees: **head** = 94b2963a3 (orch/integration). **head + stack** = 681cf20ef, the orch/RACE-BIND-62 tip, read as is: its last commit
merges orch/integration 94b2963a3 (drain 4), so it is the head plus the stack. Lane C (orch/RACE-TICK-BULK-BIND-62-C @ 4553d04c1) is
merged into neither; only its newbinds.txt is read, as its own column.

State rules (verify/raceload_20261203/tickmap/wall_states.py): bound = `bind` or `reuse` in any binder plan (raceload, raceframe,
renderframe, audio, bulk, gates); otherwise C4 -> c4_unbound, a re/match source -> source_not_c4, a hooks.csv row with neither ->
no_source, no row -> no_row. Added for unbound rows: a PROVISIONAL.tsv row -> PROVISIONAL, an ADMITTED.tsv row -> admitted. Sizes
from re/console/pc_funcs.csv.

Information columns, not states: `rwcore_body` = a RwCore/RwCore_<rva>.cpp TU or a HAND-LIFT / HAND body at 681cf20ef
(rwcore_bodies_681cf20ef.tsv, from `git ls-tree` / `git grep "// HAND-LIFT 0x|// HAND 0x"` on that commit); `ddkcrt_member` = the
hooks.csv libid symbol linked as `_ddkcrt<symbol>` in the clean object build of 5808ab292 (an ancestor of 681cf20ef; the only
object-build map on disk, D:/MashedWT/PLACEHOLDERS-RFWA-62_clean/5808ab292/.../mashed_re_ddk.map). Owner = open ledger rows
(log/orch/roadmap.json, stage not merged / done) whose id, title, note or next names the rva.

## 1. Tick 1 (census verify/census_tick1_20261203/tick1_ordered.tsv, rows with calls_tick1 > 0: 181 functions, 29,888 B)

| state | head 94b2963a3 | head + stack 681cf20ef |
|---|---|---|
| bound | 134 / 26,414 B | 134 / 26,414 B |
| c4_unbound | 39 / 2,659 B | 39 / 2,659 B |
| source_not_c4 | 1 / 29 B | 1 / 29 B |
| PROVISIONAL | 2 / 252 B | 2 / 252 B |
| admitted | 0 | 0 |
| no_source | 4 / 498 B | 4 / 498 B |
| no_row | 1 / 36 B | 1 / 36 B |

The two trees give the same counts: the stack's state files differ from the head only in renderframe plan.json / rules.tsv
(`git diff --stat 94b2963a3 681cf20ef -- re/tools/bind/state`), and no tick-1 rva changes state there.

**Without a plan body: 47 (3,474 B).** Of these, 3 have an RW core TU (0x004dc410, 0x004b5300, 0x004e4440) and 9 CRT rows have a
ddkcrt member in the 5808ab292 object build, so **35 (2,276 B) have no exe body at all** on this evidence. Open rows naming one: 3
(MATCH-TU-HELDPAIR-MERGE 0x004773f0, RO-PIZFS-COUNTER-READERS-RUN 0x004a3440, MATCH-NOSRC-CRTRANGE 0x004a5984 / 0x004a2d18).

| rva | size B | state (stack) | subsystem | exe body outside the plans | owner (open rows) |
|---|---|---|---|---|---|
| 0x004dc410 | 139 | PROVISIONAL | third-party-library[renderware] | RW core tu | none |
| 0x004b5300 | 29 | source_not_c4 | - | RW core tu | none |
| 0x004e4440 | 14 | c4_unbound | third-party-library[renderware] | RW core tu | none |
| 0x004a877a | 36 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__ctrlfp (5808ab292 map) | none |
| 0x004a70d5 | 67 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__fload_withFB (5808ab292 map) | none |
| 0x004a8828 | 113 | PROVISIONAL | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__getptd (5808ab292 map) | none |
| 0x004a820b | 546 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__handle_exc (5808ab292 map) | none |
| 0x004a70a5 | 23 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__load_CW (5808ab292 map) | none |
| 0x004a713b | 42 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__math_exit (5808ab292 map) | none |
| 0x004a842d | 40 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__set_errno (5808ab292 map) | none |
| 0x004a879e | 89 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__set_statfp (5808ab292 map) | none |
| 0x004a7047 | 60 | c4_unbound | third-party-library[msvc-crt-main] | ddkcrt _ddkcrt__startOneArgErrorHandling (5808ab292 map) | none |
| 0x004ae17b | 254 | no_source | third-party-library[msvc-crt-main] | none | none |
| 0x004a338d | 174 | no_source | third-party-library[msvc-crt-main] | none | none |
| 0x004a5fbf | 136 | c4_unbound | third-party-library[msvc-crt-main] | none | none |
| 0x0041c380 | 130 | c4_unbound | render | none | none |
| 0x00457ba0 | 110 | c4_unbound | gameplay | none | none |
| 0x0041adb0 | 102 | c4_unbound | render | none | none |
| 0x00454170 | 97 | c4_unbound | gameplay | none | none |
| 0x00458020 | 90 | c4_unbound | gameplay | none | none |
| 0x004547c0 | 84 | c4_unbound | gameplay | none | none |
| 0x004773f0 | 84 | c4_unbound | render | none | MATCH-TU-HELDPAIR-MERGE (open) |
| 0x00454fa0 | 75 | c4_unbound | render | none | none |
| 0x00418de0 | 73 | c4_unbound | vehicle | none | none |
| 0x00454ff0 | 64 | c4_unbound | render | none | none |
| 0x004a3440 | 61 | c4_unbound | third-party-library[msvc-crt-main] | none | RO-PIZFS-COUNTER-READERS-RUN (open) |
| 0x004a5984 | 59 | no_source | boot | none | MATCH-NOSRC-CRTRANGE (open) |
| 0x004b64e0 | 58 | c4_unbound | util | none | none |
| 0x00458360 | 51 | c4_unbound | gameplay | none | none |
| 0x004a4fc1 | 51 | c4_unbound | third-party-library[msvc-crt-main] | none | none |
| 0x00418a30 | 50 | c4_unbound | vehicle | none | none |
| 0x00413fa0 | 49 | c4_unbound | gameplay | none | none |
| 0x00454e40 | 48 | c4_unbound | render | none | none |
| 0x00454bd0 | 44 | c4_unbound | render | none | none |
| 0x004a6047 | 42 | c4_unbound | third-party-library[msvc-crt-main] | none | none |
| 0x004ac3ab | 42 | c4_unbound | third-party-library[msvc-crt-main] | none | none |
| 0x00421c50 | 37 | c4_unbound | render | none | none |
| 0x00474d30 | 36 | no_row | - | none | none |
| 0x004a5f4a | 35 | c4_unbound | third-party-library[msvc-crt-main] | none | none |
| 0x004a5f9c | 35 | c4_unbound | third-party-library[msvc-crt-main] | none | none |
| 0x00418e30 | 26 | c4_unbound | render | none | none |
| 0x0045b810 | 24 | c4_unbound | gameplay | none | none |
| 0x004a59bf | 17 | c4_unbound | third-party-library[msvc-crt-main] | none | none |
| 0x00454c00 | 12 | c4_unbound | render | none | none |
| 0x004a2d18 | 11 | no_source | render | none | MATCH-NOSRC-CRTRANGE (open) |
| 0x004190f0 | 9 | c4_unbound | gameplay | none | none |
| 0x0042fe80 | 6 | c4_unbound | frontend | none | none |

## 2. The study's race_run c4_unbound (verify/t2_study_20261203/race_states_head.tsv @ f60937fba: phase run, state c4_unbound = 526, 143,777 B)

Classified on 681cf20ef in this order: bound (a `bind` in a plan) > reuse (a `reuse`, no bind) > held (a profile c_hold.txt) >
failed link (`link-unclean` in a plan stop reason or a lane roots file) > failed C++ (`cpp-unclean`, a profile cpp_unclean.txt or a
lane cp*_unclean.tsv) > dual copy dropped (a lane *_dropped_dualcopy.txt) > no re/match source (split: library identity =
third-party-library subsystem or c4=libid) > never attempted. Lane files: verify/racetick_20261203/bulkbind/, bulkbindB/ (both in
681cf20ef) and bulkbindC/ (4553d04c1). Per-rva rows: race526_reconcile.tsv.

| category | n | bytes |
|---|---|---|
| bound now | 159 | 43,510 |
| reuse of an existing body | 15 | 3,720 |
| held (c_hold) | 2 | 265 |
| failed link | 4 | 1,473 |
| failed C++ | 3 | 301 |
| dual copy dropped | 21 | 6,933 |
| no re/match source: library identity | 166 | 54,176 |
| no re/match source (not a library) | 21 | 6,265 |
| never attempted | 135 | 27,134 |
| total | 526 | 143,777 |

- Bound by which row: profile bulk 153 (122 listed in bulkbind newbinds = RACE-TICK-BULK-BIND-62, 31 in bulkbindB = -B), profile
  audio 4 (also listed in bulkbind newbinds), profile raceload 2 (in no lane file: the stack or an earlier row); 6 of the bound also
  have an RW core body.
- The 2 held (0x00550670, 0x005b1030) are the two lane C binds: bound on orch/RACE-TICK-BULK-BIND-62-C, which is not merged.
- Split by lane A's dry-run disposition (bulkbind/plan_all_candidates_dryrun.txt, race526_by_dryrun.txt): of the 135 never
  attempted, 118 were `reuse` in the dry run (an exe body already exists under another name; 60 of them are RW core bodies) and 17
  `stop`; of the 21 non-library no-source, 19 were dry-run `reuse`; of the 166 library identities, 163 were dry-run `stop`.

### Why the lane stopped where it did (from the lane RESULTs, cited)

- Lane A (RACE-TICK-BULK-BIND-62, bulkbind/RESULT, section 1): of 478 candidates it rooted only the 189 the dry run could `bind`
  (a re/match source and a clean plan); 25 of those were dual copies (dropped), 164 rooted, 126 bound, 38 stopped (32 cpp-unclean,
  6 link-unclean). It did not root the 153 dry-run `reuse` rows (an exe body already exists, nothing to compile) or the 136 `stop`
  rows (no re/match source: hand-path bodies, file-local, libraries).
- Lane B (-B, bulkbindB/RESULT sections 1 and 7): bulk c_emit turned the cpp-unclean set into C units (bound); it stopped at 6
  link-unclean (4 remain: 0x0041b540, 0x00432080, 0x00456c70, 0x00470670), 14 static dual copies (the host TU has to export the
  symbol: a tool or source question), and 2 c_hold rows waiting for thunk_names and a strncpy route.
- Lane C (-C): thunk_names on, the 2 c_hold rows released and bound; not merged.
- So what is left is not more bulk data: 187 rows need a source or a library route (166 library identities, 21 without a source),
  118 already have an exe body that no plan reaches (dry-run reuse), 21 dual copies and 4 link stops need tool or source changes,
  and 17 are dry-run stops with no source.

## Files

- tick1_distance.py (the script), summary.txt (its output), tick1_states.tsv (181 rows), race526_reconcile.tsv (526 rows),
  race526_by_dryrun.txt, rwcore_bodies_681cf20ef.tsv.
