# RESULT HB-TRAIN-KEEP-LIVE-WORKTREE (branch orch/HB-TRAIN-KEEP-LIVE-WORKTREE, base 50a1fec43)

GREEN. Row kind: tool / text, no game build, no gates.

## Change
- re/orchestrator/merge_train.ps1: Get-WtKeepReason (KEEP-LIVE block) called by Cleanup-Step before Remove-Wt. Keeps worktree AND branch, logs one line with the reason, when (a) branch tip != the sha recorded in $script:MergedTip after Merge-One, (b) a Win32_Process CommandLine holds the worktree path (path boundary, own PID excluded), (c) git status --porcelain is non-empty. Removal stays `py -3.12 scripts/diag.py wt-remove`, never --force.
- re/orchestrator/MERGE_TRAIN.md: section "Close step keeps a live worktree".

## Cause of the 5 selftest failures that predate this row (head 50a1fec43 failed the same 5)
The selftest's fake repo copies scripts/diag.py only. diag.py line 27 imports re/orchestrator/mashed_launch_guard (HB-LOCK-BARE-LAUNCH-SURVEY), which imports mashed_lock. In the fake that raised ModuleNotFoundError, so every wt-remove returned rc=1. Reproduced by hand in a scratch repo. Not a diag.py bug. Fix: the selftest setup copies mashed_launch_guard.py and mashed_lock.py into the fake's re/orchestrator.

## Checks
| check | result |
|---|---|
| merge_train.ps1 -SelfTest on head 50a1fec43 (before) | 5 failures (clean merged step, 4 temp-worktree guard checks) |
| merge_train.ps1 -SelfTest on this branch (selftest.out.txt) | 0 failures, 163 PASS, incl. 3 new keep-live checks (tip past merged sha kept; process holds path kept; no holder and tip = merged removed) |
| py -3.12 re/tools/test_keep_live_worktree.py (harness.out.txt) | ahead SKIP, process SKIP, dirty SKIP, clean REMOVE (plain git worktree remove, no --force), ALL PASS |
| parse check of merge_train.ps1 | 0 errors |
| frida-<hash> temp folders | none created (no harness run) |
