# RESULT RACE-LOAD-WALLS-REBIND (run 58, binding row, top-down kind, data only)

**Met: the six bounced WALLS branches are merged and bound, binder selftest PASS (0 failures) on every profile, both builds OK.
The race-load wall count drops from 55 to 33 against the head b43207385. c4_unbound drops from 26 to 16, re-measured.**

Branch `orch/RACE-LOAD-WALLS-REBIND`, worktree `.worktrees\REBIND` (object build). Worker claude-opus-5-5 medium, claude3.
Base: orch/integration a41e9603c. After L0's "FIX merged", orch/integration b43207385 (FIX-0055F800-CRASH, REACH-7, REACH-8)
was merged in (merge commit 86c0efc35). The branch already held six merge commits, so I merged the head in instead of
rebasing. Every generated file was then regenerated on the merged tree. `git diff orch/integration HEAD -- re/tools/bind/porttop_bind.py`
is empty (RULE 1).

## 0. Drain 5 bounce and fix (RULE 19: selftest on the post-apply tree)

Drain 5 bounced 7e1e8b489. The train applies the six promotion TSVs first, then runs the binder selftest. On that tree it found
2 NEW failures (D:\MashedWT\mtrain_data\20261201_142531\merge_train.log): the raceload plan was DIFFERENT, with 1 wrapper, and the bulk
listing had "FAIL 4 unnamed". My earlier selftest ran with the promotions still pending, so under RULE 19 it does not count.

Fix: merged orch/integration 7d98d0f8e into the branch. In the branch worktree, as a throwaway state, I applied the six TSVs the
way the train does: `c4_reclass.py batch --tsv <t> --result <RESULT> --apply --strict`, then `git mv` to re/promotions/applied/.
Result: 22 pass, 0 refused (`postapply_promotions.txt`). On that tree I regenerated, re-ran the selftest, then restored hooks.csv,
CHANGELOG.md and the TSV locations from HEAD. **None of the applied tracker state is committed.**

- Selftest on the post-apply tree, before the fix (`selftest_postapply_before.txt`): FAIL 6, the same two NEW items as the train.
  - (a) raceload 0x0045de80: `['bind', ..., 'provisional'] -> ['bind', ..., 'replay']`. Once hooks.csv carries c4=frida-replay,
    the planner takes the replay route before `prov_bind`. Only the header comment of `PortTop_0045de80.cpp` changes
    (`L-126 provisional ... not C4` -> `hooks.csv C4 c4=frida-replay (L-128)`). No linked code changes. BINDINGS row unchanged.
  - (b) **The 4 unnamed bulk lines:** 0x004222f0, 0x00535700, 0x0053d460, 0x0055b940. The `moved.tsv` line text carries the
    hooks.csv confidence column. I wrote those lines with the promotions pending (`- / C2 / C2 / C3`), and after the apply the
    listing reads `C4`, so the lines no longer match. The other 7 of my 11 lines were C4 already (re-earned rows). **Verdict:**
    a moved.tsv naming problem of this row, written on the wrong tree, not a fault of the last_plan.txt comparison.
    Regenerated on the post-apply tree, the 12 lines (11 + totals) name them, and `last_plan.txt` was not touched.
- Fix: the 12 RACE-LOAD-WALLS-REBIND lines in bulk/moved.tsv replaced, via `moved --profile bulk --rva ...` on the post-apply
  tree (my own lines only). All profiles rewritten: 1 file changed (`PortTop_0045de80.cpp`, comment only) plus raceload plan.json.
- **Selftest on the post-apply tree after the fix (`selftest_postapply.txt`): PASS**, 0 failures, every profile. raceload, audio,
  bulk (listing: 85 moved, all named), raceframe, renderframe and gates IDENTICAL. BINDINGS from the audio and bulk plans IDENTICAL.
- On the committed (pre-apply) branch tree the selftest no longer passes: those lines now carry C4. That is expected, since under
  RULE 19 only the post-apply tree counts.
- No rebuild: the regenerated outputs change no linked code (one comment line). The builds, ddkobj check and knob boot of
  section 5 stand.

## 1. Merges (stacking order of the brief)

| # | branch | result |
|---|---|---|
| 1 | orch/RACE-LOAD-WALLS-RW-3 97ac24b7b (holds RW 13f42d38e, RW-2 40aede458) | clean |
| 2 | orch/RACE-LOAD-WALLS-PHYS-SRC 588e30ccd | conflict `re/match/PROVISIONAL.tsv` (two appended blocks): both kept, one row per RVA |
| 3 | orch/RACE-LOAD-WALLS-PHYS-SRC-2 cca92507e | conflict PROVISIONAL.tsv: 0x00565260 takes the branch's newer line (29.5%), 0x005646c0 added |
| 4 | orch/RACE-LOAD-WALLS-PHYS-SRC-3 a9a9d6e19 | clean |
| 5 | orch/RACE-LOAD-WALLS-PHYS-CRT fe1cf7d5b | conflict PROVISIONAL.tsv (union, no shared RVA) and add/add `verify/raceload_walls_20261201/c4_reclass_dryrun.txt`: both texts kept in the file under one header each |
| 6 | orch/RACE-LOAD-WALLS-PHYS-CRT-2 7f6204c16 | clean |
| head | orch/integration b43207385 | PROVISIONAL.tsv (union, FIX rows 0x0055f800 / 0x0055f520 / 0x0055f670 untouched), CHANGELOG.md (both entry blocks kept), bulk moved.tsv (head taken, then my 12 lines re-added with `moved`), generated files (plan.json, PortTop_BulkRefs.cpp, PortTop_RaceLoadStops.cpp: head taken, then regenerated with the tool, RULE 3) |

None of the conflicts was substantive. `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` prints nothing.

## 2. Wall table (cut_join.py on prov_anchor.json 4043240e0ec2b0b1, `cut_walls.tsv`, `cut_summary.txt`)

| class | head b43207385 (`cut_walls_head_b43207385.tsv`) | merged, before binding (a41e9603c + 6 merges, `cut_walls_merged_prebind.tsv`) | **after (this branch)** |
|---|---|---|---|
| bound | 248 / 38,935 B | 245 / 36,725 B | **270 / 44,827 B** |
| c4_unbound | 26 / 6,301 B | 37 / 9,545 B | **16 / 3,889 B** |
| source_not_c4 | 18 | 15 | **11** |
| no_source | 10 | 6 | **6** |
| no_row | 1 | 0 | **0** |
| CUT walls not bound | 55 | 58 | **33 / 12,345 B** |

Measured on the RACE-LOAD-BIND-C4-WALLS head the walls go 82 -> 58 -> 33. Against b43207385 (FIX already in) they go 55 -> 33.
The no_source / no_row drop needs no bind: the merged branches added the hooks.csv row of 0x004222f0 and new sources such as 0x0053d2b0.

**Per RVA, the five stops after FIX:**

| rva | state now | what this row did |
|---|---|---|
| 0x00574a20 | stop, source_not_c4 (C3) | not bound. Source re/match/rwl06/00574a20.c is 96.2%, relocheck BAD (prov_drop row: 22 differing bytes, `_DAT_007dc8d4` relocs), PROVISIONAL.tsv row kept. No replay-C4 |
| 0x00568d20 | **bound** (raceload bind, match) | byte-identical (100.0%, relocheck OK 2/0) from PHYS-CRT-2. Bound as a root. FIX's wrapper `PortTop_0055f800.c` now calls `PortTop_Bound_00568d20` instead of the named stop (tool regeneration, FIX's source and rows untouched). Its PROVISIONAL.tsv row was dropped by prov_drop |
| 0x005676f0 | stop, source_not_c4 (C3) | not bound: 4.0%, PROVISIONAL.tsv row kept |
| 0x00567350 | stop, source_not_c4 (C3) | not bound: 8.2%, PROVISIONAL.tsv row kept |
| 0x0055b940 | **bound** (raceload bind, match. bulk reuses it) | byte-identical (100.0%, relocheck OK 5/0) from PHYS-CRT. Bound as a root, and the bulk row moved stop -> reuse (moved.tsv) |

## 3. Bodies bound by this row (RULE 9: match and replay-C4 counted apart, `scope_match.txt`)

`match.py --bytes` and `relocheck.py` were run on every source the exe now includes. All 21 match units are IDENTICAL in
the object build's BYTECHECK.tsv (`bytecheck_new.txt`).

| class | count | rvas |
|---|---|---|
| **match**: new C4 by match (promotion TSVs RW, PHYS-CRT, PHYS-CRT-2) | 11 | 0x004222f0 0x00535700 0x0053d460 0x0053e430 0x0053e6d0 (RW) · 0x0055b940 0x004bcfc0 (PHYS-CRT) · 0x0055ded0 0x004bb7a0 0x00559c40 0x00568d20 (PHYS-CRT-2) |
| **match**: re-earned (C4 by shadow A/B before, now byte-identical, `reearn 1` in PHYS-SRC / PHYS-SRC-2) | 10 | 0x0055ab30 0x0055ac00 0x0055dff0 0x00563e70 0x00563f60 0x005641b0 0x00565120 0x005651b0 0x0057c210 (PHYS-SRC) · 0x00564c80 (PHYS-SRC-2) |
| **replay-C4** (c4=frida-replay, RW-3, not byte-matched) | 1 | 0x0045de80: 43.0%, relocheck BAD (5 checked). Binds via `prov_bind 0045de80` from re/match/s10/0045de80.c. RULE 13: the HEAD blob of that file is ddd0c252e9bb..., the same blob as `13f42d38e:re/match/s10/0045de80.c`, which is the source the replay verified (RESULT_RACE-LOAD-WALLS-RW-3.md: run rw2_121209_001_1, body 13f42d38e). Object build: provisional, so it keeps its VS2022 body |

Bound: 21 match + 1 replay-C4 = 22 walls plus 0x0045de80, which was in source_not_c4 because its promotion is still pending.
`c4_reclass.py batch --tsv` dry run on each of the six promotion TSVs (`c4_reclass_dryrun_all.txt`): 22 pass, 0 refused, 0 skipped.
The 0x004bb7a0 and 0x004bcfc0 sources define their functions as `read_string` and `code_string` (Lua 4.0 names). Two `name_def`
lines in raceload/rules.tsv. The first VS2022 build failed C2065 `PortTop_Bound_004bb7a0` without them (`build_vs_1.log`, pre-FIX).

**Not bound, by decision:**
- **0x00565160** (callee of 0x00564c80, c4=match, source re/match/rwl05/00565160.c byte-identical 67 B, relocheck OK). The tool's body
  order picked the existing hand-path body `FUN_00565160` in `Collision/RwpSolverLeaves1.cpp`. L0's standing decision for run 58: no
  hand-path body is bound onto the top-down path (frozen until T4, T4 deletes those files), the same reuse RACE-LOAD-BIND-C4-WALLS
  declined. Rule lines added to raceload/rules.tsv:
  `stop_force	00565160` and `stop_reason	00565160	hand-path body only (Collision/RwpSolverLeaves1.cpp, frozen until T4, L0 run 58); matched source re/match/rwl05/00565160.c is byte-identical but not bound by body order`.
  It is a named stop (`PortTop_RLStop_00565160`). It was never a wall of the cut.
- 0x005646c0 (99.7%, relocheck BAD `__real@3ecccccc`) and 0x00565260 (29.5%) stay c4_unbound stops: C4 by shadow A/B only and no
  byte-identical source. Their PROVISIONAL.tsv rows are kept.

**Still c4_unbound (16):** 0x0041a400, 0x0047bc90, 0x0047bcc0 (group TU, tool row, see C4-WALLS) · 0x0047be80 (MATCH_PORT
form, tool row) · 9 CRT libid (0x004a5aaf 0x004a5bee 0x004a5d92 0x004a842d 0x004ac953 0x004ac985 0x004ad0b4 0x004b04f8 0x005c229b),
left for RACE-LOAD-CRT-LIBID-BIND because no merged branch gives them a byte-identical source · 0x004bf180 lcode_numberK (file-static
in lcode.c) · 0x005646c0, 0x00565260.

## 4. Other changes in the tree

- raceload/roots.txt +12 roots (with a comment line). raceload/rules.tsv: `prov_bind 0045de80`, 2 `name_def`, `stop_force` + `stop_reason` 00565160.
- Regenerated with the tool (RULE 3) on the merged head: raceload write + sync (rsp +22, allowlist +12, all ORIGTOP-ONLY, no
  UNTAGGABLE), audio / bulk / raceframe / renderframe / gates write, `refs --profile raceload`, `sync --profile bulk`.
  Plan deltas against b43207385 are in `plan_delta_vs_head.txt`. raceload: bind 351 reuse 170 stop 49. audio 0x0057c210 stop -> reuse.
  bulk: 11 stop -> reuse. raceframe: 7 stop -> reuse, each onto the new raceload body (`PortTop_Bound_<rva>`). renderframe and gates unchanged.
- bulk moved.tsv: 11 lines + totals line via `moved --profile bulk --rva ...` with the cause. BINDINGS.tsv bulk rows of those
  11 via `bindings --profile bulk --rva`, and the audio row 0x0057c210 via `--rva 0057c210`. An earlier unscoped
  `bindings --profile audio` (pre-FIX) rewrote 72 foreign stop rows. It was reverted before any commit.
- **BINDINGS.tsv (RULE 14)**: `bindings --profile raceload` updated 69 and added 23 rows. Reverted to the committed version by script
  (`bindings_rule14.txt`): 62 foreign rows plus 0x004b7d20 (a bulk stop row). 9 added rows of rvas this row does not own were
  also left out (0x0055f520 0x0055f670 0x00567350 0x005676f0 0x00569140 0x005697f0 0x0056a450 0x0056adb0 0x0056b310: FIX's
  closure). Kept: 6 updated rows (0x00559c40 0x0055ab30 0x0055ac00 0x00564c80 0x0045de80 0x0055ded0) and 14 added rows of rvas in
  this row's raceload delta. Net diff +20 / -6.
- c_hold.txt unchanged (diff vs orch/integration empty).
- PROVISIONAL.tsv: `prov_drop.py --apply` dropped 0x004bb7a0, 0x00559c40 and 0x00568d20 (byte-identical, relocheck OK, now
  included by PortTop wrappers). After the head merge, prov_drop lists DROP 0 for PROVISIONAL.tsv.
- **PROVISIONAL_RWC.tsv** (verify/rwccorerun_20261111/): prov_drop also lists **99 DROP rows** there (byte-identical, relocheck OK,
  included by RwCore TUs). The file was restored, out of scope (L0). The list is in `prov_drop_rwc_99.tsv`. **Suggested new open
  row:** drop those 99 rows with `prov_drop.py --apply` in its own row (a stale row keeps the unit out of the object build).
- ADMITTED.tsv 0x0055ded0: re-checked. The line names source commit 54512417d, and `re/match/rwl05/0055ded0.c` has changed since
  (PHYS-CRT-2, now 100% byte-identical). Kept, as PHYS-CRT-2 asked, so the admission survives a refused promotion. Remove it once the
  train applies RACE-LOAD-WALLS-PHYS-CRT-2.tsv. The binder binds 0x0055ded0 by the match route, before ADMITTED in body order.

## 5. Checks run

| check | result |
|---|---|
| mashed_lock.py status before every build, ddkobj check, selftest and arm | free each time |
| test-slot --status / C: free | printed before each build: C: 130-135 GB free, D: 587 GB |
| binder selftest (final tree) | **PASS** every profile (`selftest_2.txt`): raceload, audio, bulk (listing: 85 moved, all named), raceframe, renderframe, gates IDENTICAL. BINDINGS audio / bulk IDENTICAL. Merged tree before binding: FAIL 48 (`selftest_0_merged.txt`) |
| externs --profile raceload | 0 unguarded extern data |
| samesrc --profile raceload | 12, all pre-existing s05/s06 rows. None of this row's binds |
| VS2022 build (MASHED_NO_DEPLOY=1), final | Build OK (`build_vs_3.log`, not committed: logs are gitignored). The summary lines are in `prefix_build_summary.txt` (pre-FIX) and this table |
| rva-lint | 694 findings, **NEW 0, D4 burn-down 4** (head value 4, unchanged). ORIGTOP-ONLY 678, ORIGTOP-HELD 11, HELD-HAND 1 |
| object build (MASHED_DDKOBJ=1), final | Build OK (`build_obj_2.log`) |
| `ddkobj.py check` (final) | **IDENTICAL 2518/2633, DIFFERENT 89**, not-in-map 26, refusals 17 (externalized-static-register-convention 12, static-global-unmapped 1, wrapper-redefines-globals 4), provisional kept VS2022 282 units + 7 fns, dual body 33, fn-addr refs ok 66 bad 0. Head numbers used: no fresh check was run on b43207385. The comparison is against the last merged numbers (RACE-LOAD-BIND-C4-WALLS: IDENTICAL 2493/2608, DIFFERENT 89) and against this branch's own pre-FIX check (a41e9603c + merges + binds, `build_obj_1.log`: IDENTICAL 2514/2629, DIFFERENT 89). The 89 DIFFERENT rvas are the same list in both of this branch's runs (`comm` empty). **Newly DIFFERENT units: 0.** All 21 match binds are IDENTICAL. Listed unit -> 100% neighbour pair that fell back to its VS2022 body: none in the build log |
| PROVISIONAL.tsv duplicate keys (`git show HEAD:... \| cut -f1 \| sort \| uniq -d`) | prints nothing |
| match.py --bytes + relocheck, every newly included source | 21 BYTE-IDENTICAL with relocheck OK. 0x0045de80 43.0%, relocheck BAD (replay-C4, counted apart) |
| c4_reclass.py batch --tsv dry run, six TSVs | 22 pass, 0 refused |
| knob boot (VS2022 exe of this tree, MASHED_ORIG_TOP=1 MASHED_DETERMINISTIC=1 MASHED_DET_FRAMES=600, test-slot outside, mashed_lock inside, root D:/MashedWT/RACE-LOAD-WALLS-REBIND_root with original\ and original\mashed_image.bin sha256 81CC7775...) | **PASS**: `WinMain 0x00492370 returned 0 after 600 frames`, rc 0 after 10.1 s, first run, no FATAL / AV line. Self-tests: portstate-image PASS (0 of 8 failed), OT_CODEPTR PASS (0 of 383 failed; 188 slots, 31 bound, 157 stop thunks). Console unlocked (no 0x8876086C). Log D:/MashedWT/RACE-LOAD-WALLS-REBIND_data/kb1.log sha256 687ed54ce0278b14e49bcf0de64b50c342eae03711e07d4f618a0471b1832418 (not committed). No race frame body is reached on this knob set, so no replay / RO self-test ran |
| G-CTRL / B / 12x4 | not run (row kind) |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 0 before, 0 after. No harness was run, 0 deleted |

Root prep note: the first `mashedwt_cleanup.py prep original <root>` call ran from the worktree. It copied the worktree's
near-empty `original\` (one file, f350_trace.txt) and warned that no image was staged. A second call with the main checkout's
`original\` filled the same root. `mashedwt_cleanup.py clean RACE-LOAD-WALLS-REBIND` at the row close removes the root.

## 6. Unfinished scope, next

1. PROVISIONAL_RWC.tsv: 99 stale rows (`prov_drop_rwc_99.tsv`). New row suggested.
2. ADMITTED.tsv 0x0055ded0: remove after the train applies RACE-LOAD-WALLS-PHYS-CRT-2.tsv.
3. 0x00565160: hand-path body only on the top-down path. Binding its matched source needs a binder form that prefers the source
   over a hand exe body (tool row), or the T4 deletion of the hand file.
4. Walls left: 16 c4_unbound (group TU x3, 0x0047be80 MATCH_PORT form, 9 CRT for RACE-LOAD-CRT-LIBID-BIND, Lua numberK,
   0x005646c0 at 99.7% (one `__real@3ecccccc` constant), 0x00565260), 11 source_not_c4, 6 no_source.
