# RACE-TICK-BULK-BIND-62 checkpoint 2 (run 62, bulk profile)

Tree: cp1 (d6e1f4d5b) + cp2. Remaining candidates after cp1: 362 (`candidates_478.txt` minus the cp1 roots and the cp1 dual
copies). Dry-run plan of all 362 as roots (`plan_remaining_after_cp1_dryrun.txt`): 73 bind, 153 reuse, 136 stop.
cp2 = all 73 `bind` ones (`cp2_roots_planned.txt`), driven by `cp_drive.py` (the cp1 steps, scripted):

- 5 dropped as dual copies (sync UNTAGGABLE on a cp2 wrapper; another bound TU compiles that source as a file-local):
  `cp2_dropped_dualcopy.txt`. Final cp2 roots: 68 (`cp2_roots.tsv`).
- VS2022 build 1: 7 TUs fail to compile -> cpp_unclean.txt. Build 2: 2 TUs fail to link -> stop_reason lines in
  state/bulk/rules.tsv. Build 3: Build OK. Object build: Build OK.

| | n |
|---|---|
| cp2 roots | 68 |
| compiled, linked and bound | **59** (48 match: BYTE-IDENTICAL + relocheck OK; 11 c4=frida-replay) |
| compile fail (cpp-unclean) | 7 |
| link fail | 2 |
| dropped (dual copy) | 5 |

Unclean list with first error each: `cp2_unclean.tsv`. Source checks: `cp2_source_checks.tsv`. Rule 13 replay-source check:
`cp2_replay_source_check.tsv`, 11 of 11 SAME (path named by the replay table and blob at that row's commit = HEAD blob).
Bulk plan totals: bind 164 -> 223, reuse 307 -> 322, stop 250 -> 281 (`cp2_plan.txt`).

## ddkobj check (incremental object build, `cp2_ddkobj_summary.json`, delta `cp2_ddk_delta.txt`)

**IDENTICAL 2700/2876, DIFFERENT 122, refusals 19** (same 3 kinds), not-in-map 54. Against cp1 (2652/2816, 111, 19) and the
head (2597/2744, 93, 19): no function left IDENTICAL, no head- or cp1-DIFFERENT unit changed, no new refusal.
Newly DIFFERENT (11), all c4=frida-replay bodies bound from the replay-verified file (11 of 11 SAME above): class
**replay-C4 body**: 0x0048aa50, 0x004a2be9, 0x004c3c60, 0x00547bf0, 0x0055c230, 0x00578b20, 0x005ae170, 0x005b03e0,
0x005b09c0, 0x005b3020, 0x005b6710. Newly not-in-map (1): 0x0048a130 (re/match/s14/0048a130.c, no C4 tag; a new function of a
newly linked unit, not one that was IDENTICAL before). Rule 40: nothing dropped.

`porttop_bind.py selftest --applied`: **PASS** (`cp2_selftest_applied.txt`). moved.tsv: 107 new lines named by `moved`.
BINDINGS.tsv: 88 added. Prune: 0.
