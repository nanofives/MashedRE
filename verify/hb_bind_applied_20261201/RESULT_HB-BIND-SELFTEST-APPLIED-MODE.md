Met: `porttop_bind.py selftest --applied` runs the binder selftest on a throwaway hooks.csv copy with the branch's promotions applied by c4_reclass, the merge train calls it, and pending and applied now pick the same body (binder selftest PASS 0 on every profile at this branch).

# HB-BIND-SELFTEST-APPLIED-MODE (run 59, tool row, binder-tool slot)

Branch `orch/HB-BIND-SELFTEST-APPLIED-MODE` on orch/integration 3451ff0e8. Worktree `D:\MashedWT\HB-BIND-SELFTEST-APPLIED-MODE_wt`.
This row changes tools only. No binding data, profile state, plan.json or generated file was changed. No exe source changed,
so no build, ddkobj check, G-CTRL, B or capture was run (tool row).

## 1. The defect (run 58 drain 5)

The binder read hooks.csv as committed. A pending promotion in `re/promotions/<ID>.tsv` was visible to it only through
the `pend` map, for route `match` only. A pending `frida-replay` row stayed at its old confidence, so the planner took
another route than it takes once the train has applied the TSV:

- 0x0045de80 (raceload): pending `['bind', 're/match/s10/0045de80.c', 'provisional']`, applied `[..., 'replay']`.
- the bulk listing reads the hooks.csv confidence column, so moved.tsv lines written pending (`- / C2 / C2 / C3`) did not
  match the applied listing (`C4`): 0x004222f0, 0x00535700, 0x0053d460, 0x0055b940 ("FAIL 4 unnamed").

Reproduced on the drain 5 branch head 7e1e8b489 (scratch worktree, this row's three tool files copied in):

| run | tool | result |
|---|---|---|
| `drain5_pending_oldtool.txt` | binder at 7e1e8b489, TSVs pending | **PASS** (what the row saw) |
| train, `D:/MashedWT/mtrain_data/20261201_142531/merge_train.log` | applied by the train | FAIL 6, 2 NEW |
| `drain5_pending_newtool.txt` | this branch, TSVs pending | **FAIL 6**: raceload plan DIFFERENT (0x0045de80 provisional -> replay), bulk FAIL 4 unnamed |
| `drain5_applied_newtool.txt` | this branch, `selftest --applied` (6 TSVs, 22 rows applied by c4_reclass) | **FAIL 6**, the same lines |

`diff` of the two new-tool outputs with the mode lines removed: empty. The pending selftest now reports what the train reports.

## 2. Changes

- `re/tools/bind/porttop_bind.py`
  - `pending_promotions()` + `overlay_pending(rows, pending)`: `load_trackers()` gives each row a pending
    `re/promotions/*.tsv` (not `applied/`, not `-refresh.tsv`) the state `c4_reclass` would write: route match / libid /
    frida-replay -> `C4` + `c4=<route>` fragment (match: `match.py <src> --bytes BYTE-IDENTICAL`, the text `msrc()` reads);
    route demote -> `C3`; `-tag.tsv` -> tag appended. Same skip rule as `cmd_batch` (already C4 unless `reearn 1` and no
    `c4=` tag). Idempotent on an applied tree.
  - `HOOKS_CSV`: the path `load_trackers()` reads.
  - `selftest --applied` (`cmd_selftest_applied`): copies hooks.csv and CHANGELOG.md into a temp folder, applies every
    pending TSV sorted by name with `c4_reclass.py batch|tag --apply --strict --hooks <copy> --changelog <copy>`, checks the
    overlay against the copy (confidence and `c4=` tags of every touched row), then runs the selftest on the copy. A refused
    row prints a `FAILS` line and `FAIL 1`. 0 pending files: the plain selftest. On a D: worktree it sets
    `MASHED_MATCH_MAIN` to the main checkout so match.py finds `tools\vc7ddk` and `original\` (read only).
  - selftest case `selftest_pending_applied()`: 3 applied frida-replay rows (0x0045de80 first) and 3 applied match rows
    are put back into their pending form in memory plus a fake TSV row; `msrc()` and the confidence must equal the applied
    ones, and the overlay must change nothing on the applied rows. The line prints the no-overlay control: at the head it
    shows `0x0045de80 ... (no overlay: provisional)`, the drain 5 defect.
- `re/tools/c4_reclass.py`: `batch` and `demote` take `--hooks` / `--changelog` (as `tag` and `refresh` already did).
- `re/tools/match/match.py`: env `MASHED_MATCH_MAIN` overrides MAIN (default unchanged).
- `re/orchestrator/merge_train.ps1`: `Invoke-BinderSelftest` runs `selftest --applied` when the tree's binder has the option
  (`Test-BinderApplied`), plain `selftest` on an older tree (the base head while this row merges). New train selftest check.
- `.claude/skills/roadmap-loop/SKILL.md`: binding checkpoints name `selftest --applied`.

## 3. Checks run

| check | result |
|---|---|
| `mashed_lock.py status` before each selftest | free |
| binder `selftest` on this branch (`selftest_plain.txt`) | **PASS** (0 failures, every profile: raceload, audio, bulk, raceframe, renderframe, gates; both BINDINGS IDENTICAL) |
| binder `selftest --applied` on this branch (`selftest_applied_branch.txt`) | **PASS**, 0 pending files |
| new case line at this branch | 6/6 rows equal pending vs applied; 0x0045de80 control `provisional` without the overlay |
| drain 5 tree, old / new pending / new applied | PASS / FAIL 6 / FAIL 6, new two identical (section 1) |
| `test_porttop_bind_lib.py` | 15/15 PASS |
| `merge_train.ps1 -SelfTest` on this branch (`merge_train_selftest.txt`) | 5 failures, all pre-existing (below); new check PASS: "runs 'selftest --applied' on a binder that has the option, plain 'selftest' on one that predates it"; all binder selftest step checks PASS |
| `merge_train.ps1 -SelfTest` on head 3451ff0e8 (`merge_train_selftest_head.txt`) | the **same 5 failures** |

Pre-existing train selftest failures (not caused by this row, same on 3451ff0e8): "clean merged step: worktree and branch
removed" and four "guard: ..." temp-removal checks. `diag.py wt-remove` exits rc=1 with a Python traceback on the fake repo's
worktrees under `%TEMP%\mtrain_selftest_repo_*` (the log keeps only the first traceback line). Not investigated here.

## 4. RULE 19

Run 58 lead rule 19 can be retired: a worker runs `py -3.12 re/tools/bind/porttop_bind.py selftest --applied` (one
command, the tree is not written), and even the plain selftest now reads pending promotions as applied.

## 5. Not done

- No fresh train pass on real promotions with the new step (the train's real run happens at merge).
- The 5 pre-existing train selftest failures (wt-remove on the fake repo) are left open.
- Scratch worktree `D:\MashedWT\hbapplied_drain5_scratch` (7e1e8b489 detached) is removed with `diag.py wt-remove` after this commit.
