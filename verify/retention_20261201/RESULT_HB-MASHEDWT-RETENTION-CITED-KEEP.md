MET: cited-keep pass added; dry run only, retention_apply left false (not flipped, not run with apply).

# RESULT HB-MASHEDWT-RETENTION-CITED-KEEP (tool row, no build, no gates)
- scripts/mashedwt_cleanup.py: `cited_paths()` (git grep -I -o MashedWT over tracked text plus log/orch/*.md, paths normalized: case, slashes, JSON-escaped backslashes) and `is_cited()`; `retention()` drops every cited candidate before planning/applying. Output prints candidates, cited-kept, would-delete.
- selftest: 3 cited cases (md path, JSON-escaped path, upper-cased pass file). With the pass: `SELFTEST PASS` (selftest_with_pass.txt). With cited_paths stubbed empty (= no pass): `SELFTEST FAIL 6` (selftest_without_pass.txt).
- Dry run on D:\MashedWT (dryrun.txt): candidates 123, kept as cited 123 (0.10 GB), would delete 0. (The one-off apply of 2026-12-01 already deleted the other candidates, so the remaining 123 are exactly the cited ones.)
- Nothing deleted under D:\MashedWT. merge_train.json untouched (git diff orch/integration -- re/orchestrator/merge_train.json empty).
- Left undone (Mariano's): set `"retention_apply": true` in re/orchestrator/merge_train.json.
- Frida harness not run (0 folders). No .ps1/.sh edited.
