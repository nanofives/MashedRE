DRAFT (in progress): RVAs bound 1 of 5 (0x00451280, with its 5 class-L callees); stop not yet re-measured

# RESULT RACE-TICK-SRC-NOROW-A (run 60, G1, race-path row)

Branch `orch/RACE-TICK-SRC-NOROW-A` from orch/integration ff689c541, worktree `.worktrees\RACE-TICK-SRC-NOROW-A`.
Worker claude-opus-5-5 high (moved claude2 -> claude3 at step 0 for Ghidra MCP). Evidence commits of
RACE-FRAME-WALL-00426030 taken by **cherry-pick** (not merge): 1e86dbce9 (MASHED_CODE_TRAP=1 in the ROLOAD stack) ->
5dd15eca0, 881ca96ed (TRAINING CODEPTR rows) -> 7b64a9674 (one conflict: verify/raceload_20261202/framewall/frame_census.py
did not exist on the base; resolved to 881ca96ed's version). CODEPTR-FAIL-CLOSED is **not merged** on this branch.

## 1. Sources (RE axis; all ddk /O2 /GS /Ob1, match.py --bytes + relocheck.py)

| rva | size | source | match.py --bytes | relocheck | census n1 class |
|---|---|---|---|---|---|
| 0x00451280 | 302 B | re/match/racepath/00451280.c (new) | BYTE-IDENTICAL | OK 15/0 | L (1 call) |
| 0x004511c0 | 93 B | re/match/racepath/004511c0.c (new) | BYTE-IDENTICAL | OK 9/0 | L (1) |
| 0x0048bd90 | 57 B | re/match/racepath/0048bd90.c (new) | BYTE-IDENTICAL | OK 7/0 | L (1) |
| 0x00475090 | 239 B | re/match/racepath/00475090.c (new) | BYTE-IDENTICAL | OK 9/2 (unchecked: the /GS cookie symbols) | L (1) |
| 0x004758f0 | 177 B | re/match/racepath/004758f0.c (new) | BYTE-IDENTICAL | OK 5/0 | C (0 calls) |
| 0x0048bc20 | 355 B | re/match/racepath/0048bc20.c (new) | BYTE-IDENTICAL | OK 16/0 | L (1) |
| 0x00489dc0 | 657 B | re/match/s14/00489dc0.c (rewritten, was 39.5%) | BYTE-IDENTICAL | OK 37/0 | L (1) |
| 0x004721e0 | 256 B | re/match/racepath/004721e0.c (new) | BYTE-IDENTICAL | OK 10/0 | L (104 to anchor) |

- 0x00451280, 0x004511c0, 0x0048bd90, 0x00475090, 0x004758f0, 0x0048bc20: no Ghidra function (`function_at` null on pool
  slot Mashed_pool11); read with `decomp_pc.py --create` (transient, read-only clone) and `re/tools/match/odis.py`.
  pc_funcs.csv +5 rows (flow_extent.py extents: 0x004511c0 93, 0x0048bd90 57, 0x00475090 239, 0x004758f0 177,
  0x0048bc20 355). C1 rows by `re/tools/c1_add.py` for the 7 RVAs that had none.
- Promotions: `re/promotions/RACE-TICK-SRC-NOROW-A.tsv`, 8 rows route match, `c4_reclass.py batch` dry run 8 PASS.
- 0x0048bc20 holds 0x00722138 as a file-static in the C view (DDKOBJ-STATIC-GLOBALS form, MGLOBAL in the C++ view): extern,
  cl keeps the 0x00722138 load after the [q+4] store; the original loads it first (0x0048bcd0) and places the store after
  both pushes (0x0048bcdb).
- 0x00489dc0: its PROVISIONAL.tsv row (39.5%, NOT-PROVEN, replay CRASH) is dropped by `prov_drop.py --only 0x00489dc0 --apply`
  (byte-identical + relocheck OK + included by Match/PortTop_00489dc0.cpp:16).

## 2. Rule-26 census (ref1 recipe, arm n1)

`verify/raceload_20261202/norowA/census_n1_classes.tsv` @ 9508096a4 (script census.py / census_classes.py, root
D:\MashedWT\RACE-TICK-SRC-NOROW-A_root2, mashed_image.bin 81cc7775 = ref1): dn_warp 108 (ref1 108), 13 counters installed,
0 failed. 0x00484360 / 0x004b42c0 / 0x004228f0 class B (first call after the anchor: 50879 / 10635 / 10135 calls).
