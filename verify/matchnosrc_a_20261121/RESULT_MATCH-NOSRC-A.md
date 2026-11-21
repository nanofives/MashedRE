# RESULT MATCH-NOSRC-A (run 53, 2026-11-21)

Verdict: **RED** (match-only row). None of the four targets reached 100%. No promotions file: nothing new is byte-identical.
Gates: not run (match-only row, no build).

Toolchain: `re/tools/match/match.py`, XP DDK cl 13.00.9176 / c2 13.00.9178, flags `/O2 /GS /Ob1`, C. Decomp from
`re/tools/decomp_pc.py` (headless analyzeHeadless on a read-only pool clone, no Ghidra MCP), run from the main checkout
because the worktree has no `mashed_pool/`. Permute: `match_permute.py --rounds 8 --time 600 --jobs 6`, one run per function.

| RVA | Source | First pass | After hand fixes | After permute | Residue |
|---|---|---|---|---|---|
| 0x004128f0 (hud) | re/match/nsa/004128f0.c | 21.3% | 21.3% | **29.1%** | register convention (below) |
| 0x0040be50 (gameplay) | re/match/nsa/0040be50.c | 52.8% | 74.3% | **80.9%** | frame layout, scheduling |
| 0x0040eee0 (frontend) | re/match/nsa/0040eee0.c | 41.7% | 67.1% | **75.2%** | register allocation (car/nrem in ebx/ebp swapped), shared stack slot 0x14 |
| 0x00412190 (render) | re/match/nsa/00412190.c | 79.3% | 84.2% | **86.1%** | deferred-pop flush point, local layout |

By-products (in the same files as the targets' real callers, so the static callees get their register convention):
- 0x0040c5b0: 100.0%, `--bytes` BYTE-IDENTICAL 209 B, relocheck OK (checked=8). It is **already C4 by match**
  (`re/match/s02/0040c5b0.c`, hooks.csv note), so no promotion row.
- 0x00413a00: 92.0% here. It is already C4 by match through `re/match/s03/h2_00413a00.c`, which uses a stand-in callee.

## What each source is, and what is left

**0x00412190.** No args, loop over 6 records of 0x2c bytes at 0x0063bb38. The two matrix blocks are the RenderWare
`RwMatrixSetIdentityMacro` form: chained 1.0 / 0.0 stores, then flags |= 0x20003 (`or ecx,ebp` with ebp = 0x20003 at
0x004124a1). Fixes that helped: no `char` array in the hit struct (a `char[0x38]` pulled in a /GS cookie the original
does not have), locals declared in reverse address order, loop as `i = 0` before the two calls plus a do-while. Left:
the original pops the pending 0x2c of call arguments right after the 0x004c3ac0 call (`add esp,0x2c` at 0x004122fa),
ours defers it past 0x004b4cd0 (`add esp,0x38`). The `fld [pos.y spill]; fadd [0x005cc358]` operand order did not
follow a source operand swap.

**0x0040eee0.** cdecl (car, score), returns 0/1. Fixes that helped: both `if (FUN_0042f500() == 0)` tests written as
`!= 0` first (the original falls into the nonzero path: `je 0x0040f19b` at 0x0040f018 and `je 0x0040f878` at 0x0040f4a7), the
list-scan counter is the stack variable at [esp+0x14] (0x0040ef95, 0x0040efac), `x == k ? 1 : -1` written as two calls (the
original branches to `push 1` / `push -1` before one call, 0x0040f0f9..0x0040f126), and the call pair
0x00422fd0 + 0x0046c700 in each arm. The permuter then took it from 67.1% to 75.2% with ifelse rewrites. Left: the
original keeps car in ebx and the alive count in ebp (0x0040eef2, 0x0040ef0d), ours swaps them, and the original's
slot [esp+0x14] holds the list counter, the team word and the first-found index at different times.

**0x0040be50.** Register-arg static, EAX = slot index (`mov esi,eax` at 0x0040be57). Switch on
`[0x007e9de4 + 4*s] - 3`, table 0x0040c58c, bodies in address order case 8, 3, 4, 5, 6, entry 7 = exit 0x0040c580, so
case 8 is written first. Block-scoped locals per case brought the frame from 0xa8 toward 0x94 and the score from 52.8%
to 74.3%, field-wise copies replace struct copies (the original loads each field `[esi + 0x7eca08]` absolute). Left:
frame layout and scheduling.

**0x004128f0.** Register-arg static: EAX = camera-like object (+0x20 matrix passed to 0x004c3d90, +0x60 -> +0xc/+0x10
ints, +0x80, +0x84), EDI = 0x2c-byte record, one float on the stack ([esp+0x80] at 0x004129b9). Only caller 0x00413a00
(0x00413a27). Our compile gives the record pointer in **ECX** and copies it to EDI (`mov edi,ecx` first), the original
receives it in EDI. Swapping the parameter order, dropping the float parameter and trying /Op, /Ox, /G6, /Ob2 did not
move it. The h2 note on 0x00413a00 got EDI only with a stand-in callee whose other pointer stays in ESI across calls.
Also left: the original copies the camera +0x80/+0x84 and RwGlobals +0x18/+0x1c floats through x87 (`fld`/`fstp` at
0x004128fa..0x00412929), ours through integer moves. [UNCERTAIN] why c2 9178 picks ECX here, see the register line.

## Not verified

The permuted sources are scored only. The permuter's `move` / `ifelse` rewrites were not checked for semantic
equivalence, and no `equiv.py` run was made. These sources are not admitted, not provisional and not C4.

## Raw data (D:/MashedWT/MATCH-NOSRC-A_data, not committed)

- decomp.txt, sha256 0bc6c9a2831d1aa912a1e1022637a3434a211b4fc8c0a53b108cd24f299fd815 (headless decomp of the four)
- o_*.txt original disassembly, permute_*.log, permute/ best variants, v1_* first-pass copies
- helper scripts callers.py, invert42f.py, fix40eee0.py, scope40be50.py

## Next

New open row MATCH-NOSRC-A2 carries the four bodies from these sources (one step up the model ladder: Opus high).
