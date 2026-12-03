Bound 2 of 2 roots (0x00550670, 0x005b1030; match, BYTE-IDENTICAL, relocheck OK), stopped 0, dropped 0; ddkobj IDENTICAL 2766/2946 (+2), DIFFERENT 126, refusals 19; RFWA path unchanged (no arm)

# RESULT RACE-TICK-BULK-BIND-62-C (run 62, bulk profile, Opus 5.5 medium, claude3)

Branch orch/RACE-TICK-BULK-BIND-62-C from orch/integration @ 94b2963a3 (contains HB-BIND-BULK-THUNKNAMES and
RACE-TICK-BULK-BIND-62-B). Data only, the three changes the HB-BIND-BULK-THUNKNAMES trial proved:

1. state/bulk/profile.json: `"thunk_names": true`.
2. state/bulk/c_hold.txt: 0x00550670 and 0x005b1030 released. state/bulk/rules.tsv: their two link-unclean `stop_reason`
   lines removed.
3. state/bulk/rules.tsv: `extra_pre 00550670 #define _strncpy strncpy`. re/match/rwl04/00550670.c calls the Ghidra CRT name
   `_strncpy` (lines 41, 59), and the exe links the CRT `strncpy`.

## Result (`plan.txt`; moved.tsv lines named by `moved`)

- 0x00550670 `bind` re/match/rwl04/00550670.c. Its callee 0x00550580 now reuses `RwCore_00550580`.
- 0x005b1030 `bind` re/match/s26/005b1030.c. `#define thunk_FUN_005b10a0 PortTop_Bound_005b10a0` (callee 0x005b10a0 reuse);
  callee 0x005b10e0 reuses `AudioTableDispatchAt8`.
- Bulk plan totals: bind 250 -> 253, reuse 340 -> 346, stop 252 -> 250.
- `source_checks.tsv`: both sources match.py --bytes **BYTE-IDENTICAL**, relocheck OK.
- externs: 0 sources to guard. sync: 0 UNTAGGABLE. exe_sources.rsp: 0 duplicate lines. BINDINGS.tsv: updated 2, added 1.
  prune: 0.

## Checks

| check | result |
|---|---|
| `porttop_bind.py selftest --applied` (`selftest_applied.txt`) | **PASS** on every profile |
| VS2022 build | Build OK |
| object build (MASHED_DDKOBJ=1) | Build OK |
| ddkobj check (`ddkobj_summary.json`, `ddk_delta_vs_head.txt`) | **IDENTICAL 2766/2946, DIFFERENT 126, refusals 19** (same 3 kinds), not-in-map 54 |

The head baseline is RACE-TICK-BULK-BIND-62-B's cpB1 numbers (2764/2944, 126, 19,
verify/racetick_20261203/bulkbindB/cpB1_ddkobj_summary.json). Since 412a96b87, the head changed nothing under mashedmod/
(`git diff --stat 412a96b87 94b2963a3 -- mashedmod` is empty). Delta: +2 IDENTICAL (the two new units), newly DIFFERENT 0,
no function left IDENTICAL, no new refusal, no not-in-map change. Rule 40 drops nothing.

## RFWA path

No arm was run (L0: only if the bound set changes the RFWA path). On RACE-TICK-BULK-BIND-62-B's clean RFWA census
(verify/racetick_20261203/bulkbindB/placeholder_census_RO_RFWA-m1u.json), the two former named stops
`PortTop_BulkStop_00550670` / `PortTop_BulkStop_005b1030` were attached targets and were not entered. No exe TU calls
either rva: the only references are their PortTop_BulkRefs.cpp keep-alive `/include` lines. The path to the stop 0x00487de0
is unchanged.
