GREEN: wrapper_text_bulk honours thunk_names; selftest --applied PASS on every profile; trial: 0x005b1030 and 0x00550670 compile and link

# RESULT HB-BIND-BULK-THUNKNAMES (run 62, tool row, Opus 5.5 medium, claude3)

Branch orch/HB-BIND-BULK-THUNKNAMES from orch/integration @ 0e97bd3dd. Tool change only (rule 2): one block in
`wrapper_text_bulk` (re/tools/bind/porttop_bind.py), commit 04ac5896f.

## Change

When the profile sets `thunk_names`, the bulk wrapper now writes the same lines `wrapper_text` writes. For each callee `c`
whose source names `thunk_FUN_<c>` without defining it, it emits `#define thunk_FUN_<c> <exe symbol of c>`. The bulk profile
does not set `thunk_names` yet, so no generated file changes in this row.

## Checks

| check | result |
|---|---|
| `porttop_bind.py selftest` (before the trial) | PASS |
| `porttop_bind.py selftest --applied` (`selftest_applied.txt`) | **PASS** on every profile (raceload, audio, bulk, raceframe, renderframe, gates plans and wrappers IDENTICAL) |
| VS2022 build of 04ac5896f | Build OK |

## Trial (throwaway, not committed: merge of RACE-TICK-BULK-BIND-62-B @ bd03165c8, then on the bulk profile)

Data lines used in the trial, for the follow-up bulk row:
- profile.json `"thunk_names": true`;
- 0x00550670 and 0x005b1030 out of c_hold.txt, and their link-unclean `stop_reason` lines removed;
- **the strncpy route is a one-line rule**: `extra_pre	00550670	#define _strncpy strncpy`. re/match/rwl04/00550670.c
  declares and calls the Ghidra CRT name `_strncpy` (lines 41 and 59), and the exe links the CRT `strncpy`.

Result (`trial_plan.txt`, `trial_PortTop_005b1030.cpp.txt`, `trial_PortTop_00550670.cpp.txt`, `trial_build_tail.txt`,
`trial_map_symbols.txt`):
- plan: 0x00550670 `bind` (re/match/rwl04/00550670.c), 0x005b1030 `bind` (re/match/s26/005b1030.c), and its callee
  0x005b10a0 `reuse PortTop_Bound_005b10a0`;
- PortTop_005b1030.cpp: `#define thunk_FUN_005b10a0 PortTop_Bound_005b10a0` (re/match/s26/005b1030.c declares
  `thunk_FUN_005b10a0` at line 28 and calls it at line 38);
- PortTop_00550670.cpp: `#define _strncpy strncpy`;
- VS2022 build: **Build OK** with no compile or link error. mashed_re.map: `_PortTop_Bound_005b1030` 0x002a8590,
  `_PortTop_Bound_00550670` 0x002a8460, `_PortTop_Bound_005b10a0` 0x00154840.
- The trial state was discarded (`git reset --hard` to 04ac5896f, trial wrappers removed).

Not run in the trial: object build / ddkobj and the byte checks of the two sources. The follow-up binding row runs them.

## Next

The follow-up bulk row, after this merges, applies the 3 data changes above for 0x005b1030 and 0x00550670. It then runs the
usual checks (both builds, ddkobj net loss, selftest --applied, match.py --bytes + relocheck).
