DRAFT (in progress): RVAs bound 0 of 5; stop not yet re-measured

# RESULT RACE-TICK-SRC-NOROW-A (run 60, G1, race-path row)

Branch `orch/RACE-TICK-SRC-NOROW-A` from orch/integration ff689c541, worktree `.worktrees\RACE-TICK-SRC-NOROW-A`.
Worker claude-opus-5-5 high (claude3). Evidence commits of RACE-FRAME-WALL-00426030 taken by **cherry-pick**: 1e86dbce9
(MASHED_CODE_TRAP=1 in the ROLOAD stack) -> 5dd15eca0, 881ca96ed (TRAINING CODEPTR rows) -> 7b64a9674 (one conflict:
verify/raceload_20261202/framewall/frame_census.py did not exist on the base; resolved to 881ca96ed's version).

## 1. 0x00451280 (TRAINING per-track hook record, slot 0 at .data 0x005f340c, table 0x005f33f8)

- Ghidra (pool slot Mashed_pool11 via MCP): `function_at 0x00451280` -> no function. Read with
  `re/tools/decomp_pc.py --create` (transient function, read-only clone) and `re/tools/match/odis.py` (302 B, pc_funcs.csv
  0x00451280..0x004513ae from 881ca96ed's flow_extent.py).
- Source `re/match/racepath/00451280.c` (hand source, /O2 /GS /Ob1, ddk). `match.py --bytes`: 100.0%, 84/84 ins,
  **302 B whole symbol BYTE-IDENTICAL**. `relocheck.py`: **OK checked=15 unchecked=0**. Not inline asm, not naked.
- Callees (call sites in 0x00451280): 0x004511c0 (0x0045128b), 0x0048bd90 (0x00451292), 0x00475090 (0x004512a3),
  0x0040bb30 (0x004512fa), 0x00489dc0 (0x00451302), 0x00489ce0 (0x00451359), 0x00558ca0 (0x00451387), 0x004758f0
  (0x0045139f, only when dword [0x00636ad4] != 0). 0x004511c0, 0x0048bd90, 0x00475090, 0x004758f0 have no hooks.csv row and
  no pc_funcs.csv row (Ghidra missed them; flow_extent.py: 93 / 57 / 239 / 177 B, no overlap).
