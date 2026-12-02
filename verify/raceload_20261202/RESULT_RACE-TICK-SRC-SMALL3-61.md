(draft, prep stage) RACE-TICK-SRC-SMALL3-61: sources 3 of 3 BYTE-IDENTICAL + relocheck OK; bind, builds and arms not yet run

# RESULT RACE-TICK-SRC-SMALL3-61 (run 61, G2, race-path row)

Branch `orch/RACE-TICK-SRC-SMALL3-61` from orch/integration 5d850fb38, worktree D:\MashedWT\RACE-TICK-SRC-SMALL3-61 (C: had no
free worktree slot, lead G2). Worker claude-opus-5-5 high (moved claude2 -> claude3 at step 0 for Ghidra MCP).

## 1. Sources (RE axis; match.py --bytes + relocheck.py, MASHED_MATCH_MAIN = main checkout, read-only)

| rva | size | source | flags | match.py --bytes | relocheck | census n1 class (aa1257f50) |
|---|---|---|---|---|---|---|
| 0x005a8680 | 19 B | re/match/racepath/005a8680.c (new) | /O2 /Ob1 /G5 | BYTE-IDENTICAL 7/7 ins | OK 0/0 | A (4 window calls) |
| 0x00451460 | 140 B | re/match/racepath/00451460.c (new) | /O2 /GS /Ob1 | BYTE-IDENTICAL 46/46 ins | OK 7/0 | A (1) |
| 0x004514f0 | 36 B | re/match/racepath/004514f0.c (new) | /O2 /GS /Ob1 | BYTE-IDENTICAL 12/12 ins | OK 3/0 | A (1) |

Output: verify/raceload_20261202/small3/match_relocheck.txt @ f2df65841.

- 0x00451460 and 0x004514f0 have no Ghidra function (pool slot Mashed_pool11, `decomp_function` "no function found"); read with
  `re/tools/decomp_pc.py --create --xrefs --port --callees` (transient function, read-only clone, no xrefs found) and capstone over
  original\MASHED.exe.unpatched. Extents from re/console/pc_funcs.csv (0x00451460..0x004514ec 140, 0x004514f0..0x00451514 36).
- 0x005a8680: Ghidra function present, one DATA xref 0x005a82b6 in 0x005a8060 (stored at [p+0x3c]). Flags of the neighbouring
  RW-audio units in re/match/s25 (/O2 /Ob1 /G5).
- None is inline asm or naked.
