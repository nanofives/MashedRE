# Merge-train recipes (account2 survey 2026-10-24, read-only, cited)

Used to build merge_train.ps1 / merge_train.json. Candidate-grade where it says so.


Two items you asked for don't exist under the expected names, so they're flagged rather than filled in:
- **Missing conflict rules:** the frida-sweep skill has no rules for `hooks.csv`, `STUBS.md`, `UNCERTAINTIES.md` or the rsp files.
- **No private-root script:** there is no setup script for private roots.

## 1. Conflict rules in frida-sweep
`.claude/skills/frida-sweep/SKILL.md` auto-resolves only three files. Any other conflicting file halts the sweep (SKILL.md:8, 61-64, 107).
- **`mashedmod/build.bat`:** keep both sides' `"%SRC%\...cpp" ^` lines, all before `/link /DLL`. Order doesn't matter (SKILL.md:109-131).
- **`re/frida/hooks_registry.py`:** keep both dict entries and a single closing `}`. If both sides use the same key, halt (SKILL.md:133-164).
- **`re/analysis/CHANGELOG.md`:** keep both sides' lines, newest first, ties broken by session id ascending (SKILL.md:166-186). Entries go below `<!-- ENTRIES -->` and the file is never rewritten (SKILL.md:54).
- **`hooks.csv`, `STUBS.md`, `UNCERTAINTIES.md`, `*_sources.rsp`:** no rule, so the skill halts on them. `re/tools/merge_trackers.py` exists (Glob), but I did not read it.
- Use `-m` on merges, never `-F -`, and use `git -c merge.autoStash=false` (NEXT_SESSION.md:265, 328; memory index).

## 2. Default gates
The runner is a per-lane copy of `verify/savelink_20261023/run_arms.py`, set up through env vars:
- `A4_OUT` (default `D:/MashedWT/kfdot_data/arms`), `A4_ROOT` (default `D:/MashedWT/kfdot_root`), `A4_EXE` (default `<wt>/mashedmod/build/mashed_re.exe`) (run_arms.py:15-18).
- It drops every inherited `MASHED_*` variable and sets `MASHED_ROOT=ROOT` (236-239).
- It runs from the root as cwd and kills only its own PID (267-283).
- Every run appends one line to `OUT/RUNLOG.txt` with `file:lines:sha8` (295-297). It does not create `OUT` (NEXT_SESSION.md:327).
- Usage line: `py -3.12 run_arms.py <arm>...` (run_arms.py:3).
- Stacks added since HB-RUNARMS-STACKFILES (2026-11-09) live one per file in `verify/savelink_20261023/stacks/<TAG>.txt`,
  merged into `STACK` after the in-file definitions (duplicate tag = exit 1). New files never conflict in the train.
  `A4_PLAN=1` prints each arm's env without launching.
- **It takes no mashed_lock.** It has no lock import at all.
- Base env for H/B arms: `MASHED_MUTE=1 TRACK_VIEW=Training CAR=1 ROUND=1 ROUND_RULE=0 GAME_MODE=10 WIN_POS=primary-bl DETERMINISTIC=1 DET_FRAMES=N` (242-247).

| Gate | Command | GREEN reads as | Runtime |
|---|---|---|---|
| **G-CTRL** | `py -3.12 run_arms.py H_DEF` (14400 frames, `PLAYERTRACE`, `AI_STEPDUMP`, `U9186_GATES`; run_arms.py:427-433) | sha8 of `H_DEF.step.csv / .gates.csv / .ptrace.log` = `bacfc747 / 8dd1c004 / 6f9932b6` (order per RUNLOG d3close:5) | ~291 s (d3close RUNLOG:5) |
| **B** | `py -3.12 run_arms.py B_DEF_K0 B_DEF_K1 B_DEF_K26` (1200 frames, `MASHED_RING_SKIP=k`; 434-439) | step.csv sha8 = `f9deb9b9 / d3601fcc / 9da9a26a` | 36-65 s each (RUNLOG:1-4) |
| **(b) 9/9** | `py -3.12 vsum.py <OUT>/B_DEF_K0.step.csv <OUT>/B_DEF_K1.step.csv <OUT>/B_DEF_K26.step.csv` (d3close vsum.py:3; uses `re/tools/b_envelopes.json`) | `3/3` on each of the three lines (`%-22s %d/3`, vsum.py:21) | offline |
| **(e) 3/3** | `py -3.12 re/tools/ai_speed_env.py --check <OUT>/B_DEF_K0.step.csv` (ai_speed_env.py:31; d3close RESULT:22) | `v1/v2/v3 (e) PASS` and launch `1425.7 / 2052.5 / 2055.0` (rpct e_check_flip.txt:2-7) | offline |
| **D2 3/3** | arms `D2_DEF_1 D2_DEF_2 D2_DEF_3`, run alone (D2BASE env, 90 s wall-kill; 226-229, 440-447), then `py -3.12 verify/d2rebase_20261019/score_d2_v2.py port <OUT>/D2_DEF_{1,2,3}.motion_diag.log` (score_d2_v2.py:8) | PASS 3/3 inside the band in `band.json`. Rerun any arm under 1600 motion_diag lines (memory) | ~90 s each |
| **13 tracks** | `py -3.12 verify/rsky_20261016/run13.py run --exe <exe> --root <root13> --out <dir>`, then `... score --out <dir> --cite <cites.json>` (run13.py:3-4, 187-195) | every row CITED or GREEN, 0 RED, plus `INSTRUMENT GATES: PASS` (rpct tracks_flip_score.txt:42; verdict logic run13.py:169-170) | up to 900 s timeout per track (run13.py:95) |

Notes on the table:
- All game-booting gates run the standalone with `MASHED_ROOT` set to a private root and take no lock. vsum, ai_speed_env and score_d2 are offline scorers.
- For the 13-track check: I could not find which `cites*.json` recent lanes pass. Candidates are listed under `verify/*/cites*.json`, for example `verify/rskyverify_20261016/cites_merged.json`.
- The 13-track check uses a separate `<lane>_root13` (NEXT_SESSION.md:264).
- A G-CTRL run can drop one frame's rows, so rerun before calling it RED (NEXT_SESSION.md:263).
- Verdict INFRA (HB-TRAIN-INFRA-PRECHECK, 2026-11-02): before the arms, `diag.py probe-render --exe <merged exe> --cwd <root>` runs under the lock. A BLOCKED probe, the D3D9-NOTAVAIL signature (`CreateDevice ... hr=0x8876086A/C`) in any arm log, arms that wrote no log, or all-MISSING hashes followed by a BLOCKED probe give INFRA: nothing is bounced, the one-at-a-time re-merge stops, the rows not merged stay queued. All-MISSING with a probe that is not BLOCKED stays RED (a boot failure of the merged exe). Run 31 pass 2 (20261102_091940) bounced MATCH-S08FU-NOTES on a sleeping display before this existed.
- The live refs are `merge_train.json` `gctrl.ref` / `b.ref`, not the table above. Since the D3-CF-U9779 flip (2026-10-24) they are G-CTRL `ef5f2e10 / 57f7ff83 / b4f4b55a`, B `c37d4c0c / 0a8f9806 / 7013671d`; the table's hashes are the pre-flip defaults (`MASHED_NU7` opt-out).

### Merge conflicts (HB-TRAIN-CONFLICT-SKIP)
A branch that conflicts while the batch is merged (before build and gates) is set aside: bounced to red-merge with reason
conflict and gates "not run: merge conflict", and the rest of the batch is merged and gated again as one batch. Only a
failure after the merge (build, lint, gates) uses the one-at-a-time path. In drain mode a RED pass whose only bounces
are conflicts does not stop the drain (the rest landed through the full gates).

### Text-only and -Full (HB-TRAIN-MATCH-TEXTONLY)
`re/match/**` counts as text-only unless the build reads the file (`merge_train.json` `text_only_unless_built`;
an entry in `mashedmod/exe_sources.rsp` / `asi_sources.rsp`, or an `#include` from a mashedmod source such as
`re/match/t01g/004111c0.c`, followed through includes inside re/match). A text-only batch skips build and gates even
under `-Full`. `-Full` forces build, gates and the full set only when the batch holds a decided-flip row; otherwise it
is dropped and logged. `-ForceFull` keeps the old meaning.

### Drain mode (HB-TRAIN-DRAIN)
`merge_train.ps1 -Drain` chains passes while the queue is non-empty and fast-forwards race/first-frame-parity and main
after each GREEN pass with unchanged hashes, then runs the LAN release check. A batch holding a decided-flip row
(id `-FLIP`/`FLIP-`, or "decided flip" in the ledger title) is refused before any merge and stops the drain, so the
protocol below still runs by hand. Detail: the script header and roadmap-loop SKILL.md.

Since HB-TRAIN-FLIP-DECISION (2026-11-11) a third rule also marks a decided flip: the row's ledger `decision` field
holds an L-n **and** its title names a default turned ON (`default ON` / `default-ON`, never `default-OFF`). Both regexes
are in `$DCFG` (`flip_decision_rx`, `flip_decision_title_rx`) and can be overridden from `merge_train.json` `drain`.
The decision field alone is not enough: it stays set after the answer, and on 2026-11-11 it was set on 100 of 646 rows,
81 of them merged through the train as ordinary rows (knob default-OFF ports, policy carriers like L115-ADMIT-1/2).
The note is never read, so near-match rows that cite L-115/L-117/L-118 do not stop a drain. Ledger counts that day:
id/title rule 43 rows, decision alone 100 (88 new), decision + `default ON` title 8 (2 new: D3-CF-COLLLUT, HB-FULLCHECK-R17).
To make the train treat a flip row as one, name it `-FLIP`, put "decided flip" in its title, or give it its L-n and a
`... default ON` title.

### Binder selftest step (HB-TRAIN-BINDER-SELFTEST, run 56)

After the last promotion of a batch is applied (`c4_reclass.py batch|tag|refresh --apply --strict`, `Apply-Promotions`) and before archive lint, build and gates, `Try-Batch` runs `py -3.12 re/tools/bind/porttop_bind.py selftest` in the merged temp worktree (under `mashed_lock.py run`). Only a batch that applied promotions runs it. A pass fails (the batch is bounced, the one-at-a-time re-merge finds the row) on a NEW failure against the base head's list.

- Failure list: the `[selftest]` lines that name FAIL / FAILS / DIFFERENT / COMPILES (unexpected) or carry a non-zero `N fail` / `N failures` count. The closing `PASS` / `FAIL N` line is not one. A line is compared as exact text, so a failing line whose numbers moved counts as NEW.
- Base list: taken from the head before the batch. When the merged tree has no failure line the step ends PASS 0 and no base run happens. Otherwise the selftest runs once more in a temp worktree at the base commit and the two lists are diffed.
- A selftest with no closing `PASS` / `FAIL N` line (crash, lock timeout) fails the pass as "did not finish".
- Log lines (drain log and pass log): `binder selftest: PASS 0 (after promotions)` when clean, or `binder selftest: FAIL <n> after promotions, base head <PASS|FAIL m>, <k> NEW` followed by up to five `    NEW: <line>` lines. `binder selftest: SKIPPED (no re/tools/bind/porttop_bind.py in this tree)` for an old tree.
- Merge bar for a promotion that makes bodies bindable: regenerate the plans (`porttop_bind.py write`) in the same row, so the selftest stays at the head's list.
### Decided default flips
A row that changes the default gates on purpose (a user-decided knob flip, e.g. L-4) would be bounced RED against the old refs. Protocol:
1. The flip row records its expected new G-CTRL and B hashes (ledger note + its RESULT).
2. It merges **alone**: nothing else in the queue while it runs (enqueue the other rows after it lands).
3. The refs change and the flip merge are **one step, nothing merges in between**. With no train live and only the flip row queued, commit the expected new hashes to `merge_train.json` on `orch/integration` (cite the decision and RESULT in `_doc`, keep the old refs there), then run the train for the flip at once. Pull every other row out of the queue first (`roadmap.ps1 dequeue`) and re-enqueue it only after the flip is on `orch/integration`: a row merged against the new refs on a tree without the flip reproduces the old hashes and bounces as a false RED. GREEN means the merged tree reproduces exactly the new hashes; any other value is RED.
4. Run the flip's pass with `merge_train.ps1 -Full`. `-Full` forces the full set (D2 x3 solo, 13 tracks) as well as the build and default gates, because a default can live outside `full_set_paths` (D3-CF-SNAP-FLIP's lives in `D3d9Render/TrackRenderer.cpp`).
5. If the refs were not updated first and the train bounced the flip with exactly the expected hashes, that RED is the flip confirmed: update the refs as in 3, re-enqueue the row alone, run the train again.

## 3. Lint
- Command: `py -3.12 scripts/lint_rva_bodies.py` (lint_rva_bodies.py:27). It also accepts `--verbose` and `--seed`.
- It prints `[rva-lint] N finding(s): ... | allowlisted=K NEW=M` (120-122).
- On a pass it prints `[rva-lint] OK -- no NEW duplicate bodies` and exits 0 (146-148).
- On a new finding it prints `FAILED: N NEW` and exits 1 (136-144).
- The allowlist is `re/tools/dual_copy_allowlist.txt`.

## 4. `mashedmod/build.bat`
- It builds both targets into `mashedmod/build/` (`%~dp0build`): `mashed_re.exe` and `mashed_re_dev.asi` (build.bat:9-11, 229, 258).
- Source lists are `exe_sources.rsp` and `asi_sources.rsp`, compiled through `build_objs.ps1` with a per-TU object cache (225-227, 254-256).
- Env vars it honors:
  - `MASHED_SKIP_RVA_LINT=1` (34)
  - `MASHED_SKIP_ASM_LINT=1` (47)
  - `MASHED_BUILD_FULL=1` (16)
  - `clean` argument (17)
  - `MASHED_NO_DEPLOY` (271)
- **It deploys by default:** it copies the `.asi` into `original\mashed_re_dev.asi`. Any defined `MASHED_NO_DEPLOY` skips that copy (264-277).
- In a worktree, `original\` is a junction to the shared install (267-268). So from a worktree, run `set MASHED_NO_DEPLOY=1` and then `cmd /c mashedmod\build.bat`. Outputs land in `<wt>\mashedmod\build\`.

## 5. Private root (no dedicated script)
1. Copy the install: `py -3.12 scripts/mashedwt_cleanup.py prep original D:/MashedWT/<lane>_root` (= `robocopy original\ D:/MashedWT/<lane>_root\original /E /XF hook_dual_install.log`; the log is left out since 2026-11-27). `diag.py wt-remove` deletes `<lane>_root*\original` at row close and refuses roots other roots junction into. Robocopy exit codes 0-7 mean success (NEXT_SESSION.md:264; `verify/librwrest_checks_20261016/run_stand.py:39-40`). Some roots keep `original\` inside the root (NEXT_SESSION.md:469).
2. Set an AppCompat layer on that copy's path: `~ RUNASINVOKER WIN98RTM HIGHDPIAWARE EMULATEHEAP` (NEXT_SESSION.md:69-70). `scripts/setup_mashed_compat.ps1` only targets `original\MASHED.exe` (line 35), so a lane has to set the HKCU Layers value for its own root path.
3. Copy the freshly built `mashed_re_dev.asi` into the root by hand. A `MASHED_NO_DEPLOY` build does not refresh it (NEXT_SESSION.md:103).
4. Launches must run with the tool sandbox disabled (NEXT_SESSION.md:68).

## 6. Lock callers (main checkout; `.worktrees` excluded)
**`re/orchestrator/mashed_lock.py`** ÔÇö used as an import plus context manager, or from the CLI (mashed_lock.py:23-30):
- `re/frida/run_diff_scenario_batch.py:110` imports it. Line 621: `MashedLock(f"state_batch:{names[0]...}")`.
- `re/frida/stalker_write_surface.py:52` imports it. Line 168: `MashedLock(f'stalker:{rva:#010x}')`.
- `re/frida/stalker_write_surface_batch.py:40` imports it. Line 186: `MashedLock('stalker_batch')`.
- `re/frida/probe_save_globals.py:34` imports it. Line 216: `MashedLock('probe_save_globals')`.
- Inside the module: line 183, `with MashedLock(label=label, name=name, wait=wait)` backs the `run` subcommand.
- Docs only: `.claude/skills/orchestrate/SKILL.md:129` (`py -3.12 re/orchestrator/mashed_lock.py status | break`), `ORCHESTRATOR.md:150-154`, `exec_pipeline/README.md:23-34`.

**`re/orchestrator/MachineLock.ps1`** ÔÇö dot-sourced, exposing `Acquire-Lock -Name -Label` and `Release-Lock $h` (lines 6-8, 23, 64):
- `re/orchestrator/exec_pipeline.ps1:33` dot-sources it. Line 48: `Acquire-Lock -Name 'mashed_build' -Label 'exec-pipeline build'`. Line 56: `Release-Lock`.

No caller exists in `scripts/` or `mashedmod/`, and none of the gate runners take the lock.

## 7. `scripts/diag.py wt-remove`
- Single worktree: `py -3.12 scripts/diag.py wt-remove <path>`. Bulk: `py -3.12 scripts/diag.py wt-remove --all-stale` (diag.py:520-521).
- It strips top-level junctions first, then runs `git worktree remove` without `--force`, then `git worktree prune` (430-458).
- Exit codes: 2 if the path is missing or not a directory, 1 if the worktree is dirty or refuses removal, 0 on success.
- `--all-stale` keeps any worktree that is dirty, has commits ahead of `main`, or whose index changed less than `--min-age-days` ago (default 3). It prints `removed N, kept M` (441-488).
- frida-sweep's teardown runs it per merged branch, followed by `git branch -d` (never `-D`) (SKILL.md:97-98).

## Start gate and priority window (HB-TRAIN-SOLO-WINDOW, 2026-11-12)
- `merge_train.ps1 -Gate` (optional `-Override`) reads the queue and exits 0 (START) at `start_gate.min_rows` (3) queued rows or once the oldest has waited `start_gate.max_wait_min` (60), else 3 (WAIT). The L0 conductor calls it before a pass or `-Drain`. Side-effect free. `-QueueFile` / `-GateNow` are for tests.
- The mashed_lock priority hold now starts in Try-Batch after merge, lints and build, right before the gates (`priority_scope` `games`). `pass` restores the old whole-pass hold. Gate content is unchanged (L-138).


## Close step keeps a live worktree (HB-TRAIN-KEEP-LIVE-WORKTREE, 2026-12-03)
Run 61 drain 2 removed `.worktrees\RACE-TICK-SRC-00538D60` under a worker mid ddkobj check, with its branch already past the merged sha. `Cleanup-Step` now calls `Get-WtKeepReason` before `Remove-Wt` and keeps the worktree AND the branch, logging one line `cleanup <branch>: worktree <path> kept, <reason> (worktree and branch kept)`, when:
- (a) the branch tip is not the sha the pass merged (`$script:MergedTip[<branch>]`, recorded in `Try-Batch` right after `Merge-One`): the reason names both shas and the commits ahead;
- (b) any process command line (`Get-CimInstance Win32_Process`, the train's own PID excluded) contains the worktree path, matched on a path boundary so `X-2` does not hold `X`;
- (c) `git status --porcelain` is non-empty (untracked included).
Removal itself is unchanged: `py -3.12 scripts/diag.py wt-remove`, never `--force`. A kept row is not retried by the train: the worker (or L0) removes it once its branch is merged. Harness: `py -3.12 re/tools/test_keep_live_worktree.py` (output `re/tools/test_keep_live_worktree.out.txt`: ahead, process, dirty = SKIP, clean-merged = REMOVE).
