# RESULT HB-MASHEDWT-DATA-RETENTION (run 58, meta tool row)

Verdict: GREEN for scope below. Nothing was deleted: the only run on D:\MashedWT was the dry run.

## Change
- `scripts/mashedwt_cleanup.py`: new `retention` action (`retention(base, ledger, days, apply)`), **dry run by default**, `--apply` to delete; `selftest` action.
  - A. `<id>_data*` of a row whose ledger stage is `merged` for 7 days or more (age from the row's `updated`): drop `*.bmp`.
  - B. `mtrain_data\<pass>` older than 7 days (dir mtime): keep `.log .txt .md .tsv .json .out .pid .hash .sha256` and names containing result/report/summary/verdict; drop everything else (`*.step.csv`, `*.gates.csv`, `*.ptrace.log`, bmp, msd, captures). `*.ptrace.log` is treated as raw although it ends in `.log`.
  - Protected, never scanned (prefix, case-insensitive): `RO-REF-`, `PROV-INSITU-REF1`, `d2ref`, `REPLAY-ORACLE-`.
  - Reparse points: the walk never enters a linked dir, never counts or unlinks a linked file; a linked top dir is skipped. No rmtree in this action (file unlink only).
  - _data of rows that are not `merged` (or not in the ledger) is skipped.
- `re/orchestrator/merge_train.ps1`: `Invoke-DataRetention`, called once after the `Cleanup-Step` loop of a pass. Dry run unless `merge_train.json` `retention_apply` is true (added, `false`). Skipped under `-SelfTest`/`-Gate`, skipped when the script is absent, a failure only logs a WARN.

## Checks run
- `py -3.12 scripts/mashedwt_cleanup.py selftest`: 16 checks, SELFTEST PASS (fake root with junction, protected names, young pass, unmerged row; dry run deletes nothing, apply drops only the intended files).
- PowerShell parser on `merge_train.ps1`: 0 errors. `merge_train.json` parses.
- Dry run on `D:\MashedWT` with the live ledger: `verify/meta_20261201/retention_dryrun.txt`.

## Dry run on D:\MashedWT (2026-12-01)
| Category | Files | GB |
|---|---|---|
| merged_data_bmp | 13,689 | 11.74 |
| mtrain_pass_raw | 9,652 | 6.77 |
| total | 23,341 | 18.51 |

Protected names skipped (14): PROV-INSITU-REF1-WS2_data, PROV-INSITU-REF1_data, PROV-INSITU-REF1_root, REPLAY-ORACLE-DESIGN_data, REPLAY-ORACLE-DESIGN_root, RO-REF-CONTROL-NOISE_data, RO-REF-CONTROL-NOISE_root, RO-REF-FIXED-LOAD_data, RO-REF-FIXED-LOAD_root, RO-REF-NAME_data, d2ref_data, d2ref_root, d2ref_root13, d2ref_root2.
Also skipped: 110 `_data` dirs of unmerged or unknown rows, 36 dirs younger than 7 d, 0 linked dirs.

## Not run / unfinished
- `merge_train.ps1 -SelfTest` not run (parse check only). Reason: row kind is scripts only, the train self-test takes the mashed lock and builds. [UNCERTAIN] that `Invoke-DataRetention` behaves inside a live pass; test: next pass log shows `retention (dry run) rc=0` lines.
- `--apply` never run; `retention_apply` stays false until Mariano or L0 flips it.
- Loose files in D:\MashedWT root (e.g. `RO-REF-FIXED-LOAD_*.out`, `*_build*.log`) and `_root` dirs not covered (roots are handled by `clean`).
- Category A treats every `.bmp` as droppable for a merged row, including ones a RESULT may cite by path; the rule says RESULTs keep hashes. Not verified per row.
