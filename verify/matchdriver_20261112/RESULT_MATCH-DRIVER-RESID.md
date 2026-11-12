# RESULT MATCH-DRIVER-RESID: RWC-DRIVER-2 residuals (0x004c7a70, 0x004d1e30, 0x004db3e0, 0x005405c0)

Row: MATCH-DRIVER-RESID, branch `orch/MATCH-DRIVER-RESID` @ cc2fbcabc (source + RESULT commit; from `orch/integration` @ 0e277caaf), L2 worker on claude3,
2026-11-12. Kind: match-only (WORKER_RULES "Match-only, tracker and text rows"): no build, no gates. Prior row:
`verify/rwdriver2_20261111/RESULT_RWC-DRIVER-2.md`.

## Verdict

- **0 rows promoted to C4.** None of the four functions reaches 100% under `match.py` with the recorded compiler, so
  `c4_reclass.py batch` had nothing to take (no dry run needed: an empty batch).
- **0x005405c0: 23.8% -> 81.2%** (rw9044, ops 92.7%, 1129/1129 instructions, 2046 differing bytes). The raw g2s
  source is replaced by a rewrite from the disassembly. The residual is one register choice (below).
- **0x004c7a70 97.0%, 0x004d1e30 99.1%, 0x004db3e0 95.2%: unchanged.** New permuter walks with new seeds found 0
  gains (259, 851, 665 + 465 compiles), and the extra flag and source probes below moved nothing.

| rva | source | rw9044 start | rw9044 end | differing bytes (whole symbol) | this row |
|---|---|---|---|---|---|
| 0x004c7a70 | re/match/rwd01/004c7a70.c | 97.0% | 97.0% | 969 (jump displacements, ops 100%) | permuter 259 compiles, 0 gains |
| 0x004d1e30 | re/match/s20/004d1e30.c | 99.1% | 99.1% | 19 | permuter 851 compiles, 0 gains |
| 0x004db3e0 | re/match/rwl01/004db3e0.c | 95.2% | 95.2% | 9 | permuter 665 + 465 compiles (two start points), 12 flag sets, 3 goto layouts: 0 gains |
| 0x005405c0 | re/match/rwl03/005405c0.c | 23.8% | **81.2%** | 2046 | rewritten; permuter 3498 + 231 compiles |

Scores: `py -3.12 re/tools/match/match.py <src> --toolchain rw9044 --bytes` on this branch. Table also in
`scores.tsv`.

## 0x005405c0 (23.8% -> 81.2%)

The old file was raw `g2s.py` output with Ghidra's stack-argument confusion (`FUN_004d54f0(0)` with one argument,
`stack0xffffffe0` globals). The new source is written from the disassembly (`re/tools/match/odis.py 0x005405c0`):

- arg 5 (a texture) NULL or with a NULL raster: tail call `FUN_00540340(arg1..arg4)` (0x005412ab..0x005412c4).
- material data = `*(material + DAT_007dc5dc)` (0x005405e6..0x005405f0); flags at +0x30 == 6 gives a uv block at
  +0x00 (two matrix pointers) and the blend block at +0x18, else the blend block at +0x00 (0x005405f8..0x0054060d).
- a five-way chain on the blend block's +4 / +8 (9,1 or 1,3 / 5,6 / 9,3 / 2,2 / 1,5; 0x0054073c..0x00540e3c), each arm
  setting texture-stage states through 0x004d54f0 and clearing ebx; the 9,3 arm runs ValidateDevice (vtable +0x118,
  0x00540ba5) when DAT_00623d30 is set.
- one draw (DrawIndexedPrimitive +0x148 / DrawPrimitive +0x144); with ebx still 1 a second draw with render states
  saved through `DAT_007d3ff8` +0x24 and restored through +0x20 (0x00541093, 0x005411d4); else the stage reset
  at 0x005411ef.

Steps (rw9044 unless named):

| step | score |
|---|---|
| raw g2s source (start) | 23.8% |
| first rewrite | 65.9% (frame 0x18, original 0x10) |
| address-taken locals (`passes`, the saved render states) declared in their blocks | 68.9% (frame 0x10) |
| blend block chosen by `&data[flags == 6 ? 1 : 0]` | 69.3% |
| 5,6 arm tests `baseTexture == 0` first (permuter round 1, `ifelse`) | 80.7% |
| 9,3 arm the same (all 16 subsets of the four `baseTexture` if/else pairs scored) | **81.2%** |
| same source under the DDK toolchain | 78.2% |

The neighbouring 0x00540340 (same texture-stage sequences) is C4 under the DDK toolchain (no TOOLCHAIN line in
`re/match/rwl03/00540340.c`). The 0x005405c0 rewrite scores 3.0 points lower under the DDK, so the file keeps
`// TOOLCHAIN rw9044`. [UNCERTAIN] which compiler built this object: neither toolchain reproduces the residual below.

**Residual (class b, one register choice).** The original loads the constant 3 of the blend tests into **edx**
(`mov edx, 3` at 0x0054074d, used by `cmp [ecx+8], edx` and `cmp [0x7dc624], edx`) and pushes 3 as an immediate in
every arm. Ours loads it into **esi** at the same point and also pushes esi for every 3 inside the arms, so the
9,1 / 1,3 arm needs a `mov esi, 3` landing pad and the chain's blocks are laid out in another order (on the 69.3%
form that arm sits after the 5,6 arm's first branch). The original also keeps the constant 0 in esi through the ValidateDevice block (0x00540b85 `xor esi, esi`,
then `push esi`, `mov [0x7dc61c], esi`, `cmp ebx, esi`). Ours does not. Measured: renaming every pushed 3 to another
value (experiment only, not a candidate source, on the 69.0% form) scores 85.6% and puts that arm back in place. Tried with no change to
the register choice: 0x004d54f0 prototypes with `unsigned int`, `unsigned char`, `short`, enum and K&R parameters,
`u`-suffixed literals, unsigned or enum blend fields, a signed `DAT_007dc624`, an `__inline` wrapper around
0x004d54f0, the dual / uv assignment written 5 ways, and the flag sets `/G3 /G4 /G6 /GB /Ox /Ob2 /Op /Oy- /O1`
(`/G6` 68.3%, `/Oy-` 63.8%, `/O1` 12.5%, the rest equal; measured on the 69.3% form). 

Permuter: run 1 from the 69.3% form (seed 3914, all rewrite kinds, 3498 compiles) reached 81.9%, but its rounds 2-3
were `move` rewrites that reorder calls to 0x004d54f0 / 0x004d6e70, which changes behaviour, so only its round-1
`ifelse` find was taken (80.7%) and extended by hand to the 9,3 arm (81.2%). Run 2 from 81.2% restricted to rewrites
that cannot reorder calls (`ifelse,cmp,neg,litcmp,tern,commute,signed,initsplit,if2tern`, seed 3916, 231
compiles): 0 gains. The same if/else inversion on the 9,1 / 2,2 / 1,5 arms, the three `DAT_007dc624 == 3` tests or
the `flags & 0x84` test scores 75.0-79.5%. The other header forms of the dual / uv assignment (plain if/else, `!= 6`
first, assign-then-override) score 78.9-79.1% with the two arm swaps.

**Toy check (this row).** A 25-line toy with the same shape (an if-chain on two struct fields comparing against 9 / 1
/ 3 / 5 / 6, arms calling a cdecl `f(int, int, int)` with constant arguments) compiled directly with
`tools/vc6pp/bin/cl.exe /O2 /Ob1 /G5 /FAs` keeps 3 in edi and pushes edi 22 times, as our 0x005405c0 does. The
same under the DDK compiler: edi, 22 pushes. Variants with no change: the tests in an `__inline` helper, `f` as a
global function pointer, `f` as `__stdcall` (19 pushes, still edi), `f` returning int, the constant through a
`(int)(char)3` cast, a block-scope local in each arm, the chain inside its own block with a local, an extra
variable assigned 3. So with both compilers available here, the natural source shape gives our register choice,
and no tried shape gives the original's. [UNCERTAIN] whether another source shape or another compiler build
(VS.NET 2002 retail c2 13.00.9466, not on this machine per memory `c4-by-byte-match-decision`) gives the original's
choice. Toy sources: `D:/MashedWT/MATCH-DRIVER-RESID_data/toy/`.

## 0x004db3e0 and 0x004c7a70: the duplicated return tail

Both residuals are the same choice (RWC-DRIVER-2): where the compiler duplicates a return tail, the original's
conditional branch targets the **earlier** copy (the one after the success path) and ours targets the later one.
This row tested it on 0x004db3e0 with the return label written between the success code and the cleanup
(`if (fail) goto fail; ... done: return r; fail: ...; goto done;` and the `else { goto fail; }` form): 72.4% and 93.3%.
The compiler moves the merged return block to the end of the function whatever the source order, so in ours the
success path always gets the copy. Also tried on 0x004db3e0 with no change: `/Zi`, `/Z7`, `/Gs`, `/Gi`, `/Gm`, `/Oi-`,
`/Ob0` (95.2%), `/Ge` 83.0%, `/Og-` 18.2%, `/Og /Oi /Ot` 56.0%, `/Os` forms 44.4%.

A front-end swap was tried as a probe of "compiler build vs source shape": the DDK `c1.dll` (13.00.9176) with the 9044
`c2.dll`, and the DDK driver with the 9044 back end. Both refuse to run (`C1900: Il mismatch between 'P1' version
'20001025' and 'P2' version '19980831'`, and `D2027: cannot execute c2.dll`), so the 9044 back end only accepts the
VC6-era IL and no other front end is testable with the tools on this machine. [UNCERTAIN] remains as RWC-DRIVER-2
wrote it: no source form tried flips the branch target, and no second 9044-era c2 build is available.

## 0x004d1e30

Residual unchanged (case 5: the original copies the format to edi between the argument pushes and runs
`not / shr 0xf / and 1` on edi after them). This row added only a permuter walk (851 compiles, seed 3911, 0 gains)
on top of RWC-DRIVER-2's 431.

## Port side

`re/match/rwl03/005405c0.c` is not in `mashedmod/exe_sources.rsp` and no port TU includes it (grep of `mashedmod/`), so
the rewrite changes no build. No build, gate or `ddkobj.py` run (match-only row).

## Files

- Changed source: `re/match/rwl03/005405c0.c` (rewrite, `// TOOLCHAIN rw9044`, 81.2%).
- Evidence: this RESULT, `scores.tsv`.
- Trackers: none changed (0 promotions).
- Raw data (not committed), `D:/MashedWT/MATCH-DRIVER-RESID_data/`:

  | file | sha256 |
  |---|---|
  | perm_1e30.log (0x004d1e30 permuter) | c348c88c7471c0203f57345910daa58bccb19f26502d8293ed14d62fac28f787 |
  | perm_db.log (0x004db3e0 permuter, 95.2% start) | 40380415928de6ca59ad4247c896b0dfa549cebba01870741f3593c3bc457cd4 |
  | perm_dba.log (0x004db3e0 permuter, 93.3% start) | 84298554c233b7e2bf3f6d86aed240f8868a880c4f94891016f7d2cc5d4c2017 |
  | perm_7a70.log (0x004c7a70 permuter) | 779d08a2d851f1c0af8f807b2ceab836c3ad77ebf6313c7f4db9165873a6a643 |
  | perm_5405.log (0x005405c0 permuter run 1) | e637d7b0b22de8fff3ba5afc1cc628df2deb813d47e09cdce8e706284c887d22 |
  | perm2_5405.log (0x005405c0 permuter run 2) | 80536f716c56f1fdc3aefac679a18e8cead988d547103cbfd4aba4280fa5d060 |
  | perm1_best_005405c0.c (run 1 best, 81.9%, call order changed, not used) | 1ed7962e724f551ca6b716e92ab863983c29d95c4c14273ca5e255922d7d4adb |
  | o_5405c0.txt (original disassembly) | 1645a0d3c5abe66de163742a3001030514e54a7139cab94a8161e0e0351c1e6a |
  | toy/toy.c, toy/toy.asm (9044), toy/toy_ddk.asm | 4f7769911efbe17e0f5c649a950ba933e9540434b82a8cdb3187b7879a763976, 20a822186b9f5773b82cac7568a7d98eadb54f8aa3081488ae8f7f54918c9034, b6eb6db49ae628988438cf920b6b57365e7113ab3ac9681f1cb72047eb19c8ef |
  | db_g3.c (0x004db3e0 goto layout) | 08a583ec4c7d02294858e2e1d0623b96801b0f2b10b578b9fb0376f331ec60b7 |
  | x1.c (0x005405c0 renaming experiment body) | a08271c5a4d3db9ff3e637b0bb422f005e0af4067cf2ce2682b184ef8688fa76 |

## Follow-ups

- 0x005405c0: the constant-3 register choice is worth 16 points and is not reached by any source shape tried with
  the two compilers on this machine. The same compiler question covers the tail-copy residual of 0x004c7a70 and
  0x004db3e0. A row with a third compiler build (VS.NET 2002 retail) would test all three at once.
- 0x004c7a70, 0x004d1e30, 0x004db3e0: further permuter time is not justified (now 578, 1282, 1375 compiles in total
  with 0 gains across two rows).
