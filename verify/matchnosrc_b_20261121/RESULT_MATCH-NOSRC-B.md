# RESULT MATCH-NOSRC-B (run 53, 2026-11-21)

Verdict: **RED** (match-only row). None of the four targets reached 100%. No promotions file: nothing is byte-identical.
Gates: not run (match-only row, no build, no game run).

Per the lead's rule the sources are committed at the best bounded permute and go to the replay sweep as they are.

Toolchain: `re/tools/match/match.py` (`--bytes`). DDK cl 13.00.9176 / c2 13.00.9178 `/O2 /GS /Ob1` for the game code,
`rw9044` `/O2 /Ob1 /G5` for 0x005b8200 (picked by a flag/toolchain sweep, below). Decomp from `re/tools/decomp_pc.py`
(headless, pool slot 0, no MCP). Permute: `match_permute.py`, one unconstrained run per function (600 s, 400 s for
0x0047be80), then one run restricted to the semantics-preserving rewrite kinds (below).

| RVA | Subsystem | Size | Source | First pass | Best (kept) | Residue |
|---|---|---|---|---|---|---|
| 0x00487280 | render | 2679 B | re/match/nsb/00487280.c | 38.1% | **43.0%** (658/675 ins, 2303/2665 B differ) | shrink-wrapped prologue + frame 0x164 |
| 0x005b8200 | audio | 877 B | re/match/nsb/005b8200.c | 43.3% (ddk) | **83.7%** (338/338 ins, 594/874 B differ) | nested-loop stack slots, one addressing form |
| 0x004883b0 | sky | 2738 B | re/match/nsb/004883b0.c | 19.4% | **18.1%** (810/785 ins, 2146/2820 B differ, regs 65.7%) | extra EBP save, frame +4 |
| 0x0047be80 | track | 235 B | re/match/nsb/0047be80.c | 86.4% | **86.4%** (81/81 ins, 43/235 B differ) | shrink-wrapped prologue |

relocheck: not run to a verdict, it applies only at 100% (on 0x005b8200 it reports BAD from the byte drift, as expected).

## What each source is, and what is left

**0x00487280** (`cdecl(world, mtx, bbox, out, rec)`, returns 0/1). Camera through FUN_004260b0, then FUN_004c0ed0 on
cam+4 (0x004872c6, Ghidra dropped that argument), FUN_004c4dc0 inverse into a local matrix (0x004872dd), +0x20 row copied
to 0x0070305c..0x00703064 (0x004872f4..0x00487318). 0x005cf47c (2.0) is a variable in the source: a literal 2.0 folds
to `fadd st,st`, the original multiplies `fmul [0x005cf47c]` (0x004872f9). FUN_00547230 path against rec's three
vertex pointers (+0x1c..+0x24, guard 0x004873e0..0x0048740a), else FUN_00538c80 with callback 0x00487180 (0x00487570).
Identity in RwMatrixSetIdentityMacro store order (0x00487627..0x0048765f), cross product (0x004877a9..0x004877d8),
8 corners, +-1000 extents, `tan(acos(dot))` (CRT 0x004a3384 = CRT::acos in hooks.csv, fptan), scale and translate.
Left: the original pushes only EBP before the `FUN_004260b0() == 0 || world == 0` test and has its own epilogue there
(0x004872bc..0x004872c5), EBX/ESI/EDI pushed after (0x004872c9); ours saves all four first. Our frame is 0x168, the
original's 0x164 (0x00487280), so every esp-relative operand is shifted by 4.

**0x005b8200** (`cdecl(block)`, returns block or 0). Fix-up of a loaded block: arrays of 0x20, 0x14 and 0x28 byte
elements after a 0x2c header, string copies advanced by `(RwGlobals+0xf4)(p) + A` masked to `~(A-1)`,
A = DAT_00914700 (0x005b823d..0x005b824c). Flag sweep: ddk `/O2 /GS /Ob1` 43.3%, rw9044 `/O2 /Ob1 /G5` 59.5% with the
first source; byte strides (`n * sizeof(int)` hoisted, `shl ecx,2` at 0x005b8260) and element pointers per loop took it
to 83.7%. Left: in the two nested loops the original keeps the outer index in the argument slot [esp+0x1c], the outer
offset in [esp+0x10] and the inner index in [esp+0x14] (0x005b83f3..0x005b841d), ours swaps index and offset slots;
the third loop addresses `lea eax,[ebx+ecx]` / `mov ecx,[ebx+ecx+4]`, ours `add eax,ebx` / `mov ecx,[eax+4]`.
Declaration order and sharing the loop counters did not move it (VC6 front end).

**0x004883b0** (`cdecl(frame)`). 128 records of 0x38 bytes from 0x0086ae24 (esi = 0x0086ae4c at 0x00488450, signed
end test at 0x00488e17, written as an index loop), 16 vertices per enabled record, eight per pass (k += 8 at
0x00488df6). 0x005cc31c / 0x005cc320 / 0x005cc32c / 0x005d757c are `.rdata` reals written as literals 3.0 / 1.0 /
0.5 / 0.0 (the literal gives the original's `fld var; fmul [const]` order, an extern global does not).
The percent fell from 19.4% to 18.1% while regs rose 45.6% -> 65.7%: the fixes aligned the code, and the remaining
4-byte frame shift misaligns every esp operand. Left: ours saves EBP (register pressure in the vertex block, the original
updates the colour pointer with `add [esp+0x18],ecx` at 0x00488620), the record copy (integer moves in ours, `fld`/`fstp`
in the original at 0x004884cf..0x004884e0), and the dot-product term order (x first at 0x004884b4).

**0x0047be80** (register args ECX = normals out, EDX = triangles, EBX = vertices, stack = count). The source is the
MATCH-S13 held copy, moved into its own file with the caller 0x0047bf70 and siblings kept for the register
convention; only 0x0047be80 is annotated. The permuter found nothing in 331 compiles with a 40-step walk. Left as S13
recorded it: the original tests the count (0x0047be94) before pushing EBP/ESI/EDI (0x0047be9c), ours saves ESI first,
and one fsub is one slot later.

## Permuter rewrites that were rejected

`match_permute.py` `swap` and `move` reorder statements with no dependency check. On 0x00487280 the unconstrained run
reported 63.6%, reached by moving `FUN_004c39b0(&out->right, &dd)` above the three `dd` assignments and `s.x = w` above
the `w` assignment; on 0x004883b0 it moved `dir.z = ...` below the `FUN_004c39b0(&dir, &dir)` call. All three change
what the function computes, so they were dropped. The safe parts were kept (operand swaps, `a < b` -> `b > a`,
`unsigned k` whose values stay 0..15). The constrained run (kinds cmp, swapcmp, ifelse, tern, litcmp, mulswap,
if2tern, commute, incform, loopfor, forwhile, initsplit) found no further gain on 0x00487280 (292 compiles) or
0x004883b0. A dependency guard on `swap`/`move` would stop the permuter from reporting such scores (harness note, not
done here).

## Not verified

The sources are scored only. No equiv.py run, no replay. They are not admitted, not provisional and not C4. Their
semantics rest on reading the decomp and listing, see the UNCERTAIN register line `MATCH-NOSRC-B (source semantics)`.

## Raw data (D:/MashedWT/MATCH-NOSRC-B_data, not committed)

- decomp.txt, sha256 b6bd19e55bc1a16fc2bec00f1c4e91b4e4f633e703793b9bf0f4f3f64cddce01 (headless decomp + callers of the four)
- o_*.txt original listings, final_*.txt match --bytes output, v1_/v2_ hand versions, safe_* subsets
- permute_*.log, permute/ and permute_safe/ best variants

## Next

The four sources go to the replay sweep in the original on ref1 (lead's plan). No MATCH-NOSRC-B2 row written.
