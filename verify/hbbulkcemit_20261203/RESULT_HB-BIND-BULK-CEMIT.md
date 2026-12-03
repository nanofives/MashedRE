GREEN: wrapper_text_bulk emits C units; selftest --applied PASS on every profile; trial: 30 of the 31 C2059 units compile and link, 1 fails with a source error (C2065)

# RESULT HB-BIND-BULK-CEMIT (run 62, tool row, Opus 5.5 medium, claude3)

Branch orch/HB-BIND-BULK-CEMIT from orch/integration @ f4cd2d7c6. Tool change only (rule 2): one function in
re/tools/bind/porttop_bind.py, no binding data.

## Change (52efe39bc)

`wrapper_text_bulk` (wrapper_style `bulk`) had no C-unit branch. With `c_emit: true` the binder already planned cpp-unclean
rvas as `Match/PortTop_<rva>.c` (wrapper_path), but this function wrapped every include in `extern "C" { ... }`. That is a
C++ construct, and VS2022 compiling a .c failed with C2059 (RACE-TICK-BULK-BIND-62 trial, 31 units,
verify/racetick_20261203/bulkbind/cemit_trial_errors.txt on that branch). For an rva in `self.cemit`, the bulk wrapper now
does what `wrapper_text` does:
- the two `// C unit (BIND-CUNCLEAN-AS-C ...)` comment lines;
- the C2197 forms for callees: `call_excess` -> `lib_keep_args` for a `lib:` body, else the function-like `#define FUN_x(a0, ...)`;
- `cunit_preamble(src)` unless an `extra_pre` line defines MATCH_PREAMBLE;
- a plain `#include` (no `extern "C"`), `extra_in` lines before it;
- the PortTop_Keep anchors as plain C definitions (no `extern "C" { }`).
A non-C bulk wrapper (`is_c` false) is byte for byte what it was before. The bulk profile ships `c_emit: false`, so no
generated file changes in this row.

## Checks

| check | result |
|---|---|
| `porttop_bind.py selftest` on the unchanged data, before the trial | PASS |
| `porttop_bind.py selftest --applied` (`selftest_applied.txt`) | **PASS** on every profile: raceload, audio, bulk, raceframe, renderframe, gates plan and wrappers IDENTICAL, lib kind 0 fail |
| VS2022 build of 52efe39bc | Build OK |
| object build / ddkobj | not run (no generated file and no exe source changes; the exe is the same tree as f4cd2d7c6 plus a Python file) |

## Trial (not committed: throwaway merge of RACE-TICK-BULK-BIND-62 @ a00c3802b, bulk `c_emit: true`, its 6 link-unclean stop_reason lines removed)

- Plan (`trial_plan.txt`): bind 219 -> 256, reuse 324 -> 348, stop 278 -> 246; 135 .c wrappers in the tree.
  `externs --apply`: 21 sources guarded, all BYTE-IDENTICAL after the edit; `sync`: 0 UNTAGGABLE.
- VS2022 build 1 (`trial_build1_errors.txt`): the only compile errors are in Match/PortTop_004150e0.c, where
  re/match/s03/h2_004150e0.c line 24 has C2065 `DAT_007f1a9c` undeclared (a source issue as C: no MGLOBAL or extern for it).
  There are no C2059 errors.
- **The 31 units that failed with C2059 before** (`trial_31_units.tsv`, object file written after the trial's write step):
  **30 compiled**, 1 not (PortTop_004150e0, the C2065 above).
- VS2022 build 2, with 0x004150e0 held (trial `c_hold.txt`), ends at link (`trial_build2_errors.txt`). None of the 30 units
  shows a link error. The LNK2019 lines are in other units:
  - the 4 link-unclean roots the trial retried: 0x0041b540 `_FUN_0041af50_body`, 0x00432080 `_DAT_0067e844` and 3 more,
    0x00456c70 `_PortTop_Bound_00455fe0`, 0x00470670 three `_PortTop_Local_00470670_*`;
  - 2 C units that c_emit adds and that were not in the 31: 0x00550670 `__strncpy` and 0x005b1030 `_thunk_FUN_005b10a0`.
  These are binding-data matters for the follow-up bulk row, not a tool fault. That row should keep the 4 link stops, hold or
  fix 0x004150e0, 0x00550670 and 0x005b1030, and then run its own builds and ddkobj.
- The trial state was discarded (`git reset --hard` to 52efe39bc, untracked trial wrappers removed); the tree matches the
  commit.

## Not done

- The follow-up bulk binding row (c_emit true for the 38 unclean roots) is the next step after this merges.
- `wrapper_text`'s `thunk_names` handling (callee `thunk_FUN_<x>` -> exe body) has no counterpart in the bulk style either.
  The bulk profile does not set `thunk_names` today. 0x005b1030's `_thunk_FUN_005b10a0` is that case: a follow-up can set
  the flag in the bulk profile, or the next tool row can port the block, which is not C-specific.
