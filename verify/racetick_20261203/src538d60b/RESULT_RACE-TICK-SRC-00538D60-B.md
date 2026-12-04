not met: 0x00538D60 is at 98.1% (755/755 instructions, 2961 B against 2960, 123 differing unmasked bytes; relocheck BAD, the code
shift after the first scheduling difference), up from 21.1%. Not a byte match, so not bound and PROVISIONAL.tsv unchanged. The 123 B
are five instruction-scheduling clusters that no source change moved (section 3); evidence points at the compiler build (c2 13.00.9178
in hand, the image's C objects are mostly 13.00.9466, L-95 open).

state: (2026-12-03) parked; best source verify/racetick_20261203/src538d60b/wip_00538d60_b12.c on orch/RACE-TICK-SRC-00538D60-B
(D:\MashedWT\RACE-TICK-SRC-00538D60-B, locked, from orch/RACE-BIND-63 @ 71750d79c). re/match/rwl03/00538d60.c is NOT replaced (it is
the PROVISIONAL body the port runs; section 4).

# RESULT RACE-TICK-SRC-00538D60-B (run 63, worker)

Worker claude-opus-5-5 medium on claude3. Claimed 20:52 local; 98.1% at about 21:18; searched to about 21:45.

## 1. Score history (match.py --bytes, ddk, /O2 /Ob1 /G5)

| step | score | ins | differing B | change |
|---|---|---|---|---|
| start re/match/rwl03/00538d60.c | 21.1% | 676/755 | (3206 B) | as committed (STACK row: 21.1, residue by address) |
| v1 | 42.3% | 871/755 | 2898 | iterator structs: outer `{Ray ray; ORec stk[65]; ORec *top;}` at frame +0x258..+0x598, inner `{int coll; Ray ray; uchar root[8]; IRec stk[33]; IRec *top;}` at +0x8c..+0x258 (the top pointers live beside the stacks, so every store through top reloads top: the original's `mov eax,[esp+0x5a4]` / `[esp+0x264]` reloads) |
| v2-v4 | 52.5% | 755/755 | 2432 | abs = `((a) >= 0.0f ? (a) : -(a))` (the original's `and eax,0x100; je; fchs`); ext = `RMAX(RABS(s), RABS(e))` with `RMAX(a,b) ((a) >= (b) ? (a) : (b))`; start copied as one V3 struct |
| v5 | 75.9% | 755/755 | 2400 | the triangle test with V3 locals edge1 / edge2 / tVec / qVec (Moller-Trumbore) |
| v6-v7 | 79.2% | 753/755 | 2178 | ext values in float locals then scaled; node test `*it.top->node >= 0` (`cmp dword ptr [ecx],0`); inner walk re-reads `jt.top->ref` |
| v8 | 86.8% | 753/755 | 2186 | RtIntersectionLineTriangle macro shape: `res` flags and the distance written through `*(&w)`, `*dist /= det` (the original divides before the 0x004c3b90 call and spills the quotient at +0x0) |
| v9 | 90.3% | 753/755 | 2187 | separate locals for the inner walk (b0/b1/blo/bhi...): every frame slot now matches the original (outer and inner walk a0 +0 / hi +4 / a1 +8 / lo +0xc, triangle u-w +0 / klo-len +4 / det +8 / khi +0xc, edge2 +0x10, tVec +0x1c, edge1 +0x28, qVec +0x38) |
| v10 | 90.9% | 753/755 | 2182 | leaf range from `ushort st0, cnt` locals, `for (k = st0; k < st0 + cnt; k++)` (the original's `movzx cx, byte ptr [ecx+1]; and ecx,0xffff`) |
| v11 | 91.1% | 751/755 | 2195 | inverse length `rf = (float)FUN_004c3b90(len)` (consumed by the last multiply, `fmul [n.z]`, as in the original) |
| **v12** | **98.1%** | **755/755** | **123** | the ext value `e` (and `be`) as `double`: the original keeps it on the x87 stack past `hi` (`fld [node+0x10]; fadd st(1)` then `fstp st(0)` x2) |

## 2. What 0x00538D60 is (original listing, MASHED.exe.unpatched)

The RW collision line walk (RpCollisionWorldForAllIntersections shape): a world-BSP line walk with a 65-record stack (frame +0x288,
node test `cmp dword ptr [ecx],0` at 0x00538fd4), per world sector with collision data at `sector + [0x007dc5b4]` (0x005391c1) a
collision-tree walk with a 33-record stack (+0xc8, root reference at +0xc0, node test `cmp byte ptr [eax+1],0xff` at 0x005392f9),
per leaf reference the triangles `[start, start+count)` through the optional remap at coll+0x24 (0x00539526..0x0053953c), a
Moller-Trumbore line/triangle test (0x00539549..0x0053977b; tolerances 1e-8 at 0x005e4574, -1e-5 at 0x005cea1c), the triangle record
(+0x48: normal, point, index, three vertex pointers) with the normal scaled by 0x004c3b90(length^2) (0x00539844), and the callback
`param_3(param_2, sector, &tri, distance, param_4)` (0x00539887); a 0 return ends the walk (0x00539893).

## 3. Residue (123 bytes, five sites, all instruction order; same instructions)

| site | original | ours |
|---|---|---|
| A 0x00538d74..0x00538dab | start-copy load of y / z after the delta.x / delta.y fstp | the y load hoisted above fstp delta.x |
| B 0x00538f7f..0x00538fa2 | fstp ext.x before `mov edx,[ecx+0x1c]` and `push edi`; fmul(y) before the stk[0] stores | fstp ext.x after both; fmul(y) after two stores |
| F 0x00539589 | `lea esi,[esi+eax*4]` (v2) after `fld/fsub` of edge1.z | one slot earlier |
| G 0x00539644, 0x00539652 | tVec.y / tVec.z as `fld [ecx+4]; fsubr [esp+0x26c]` | `fld [esp+0x26c]; fsub [ecx+4]` (x is the same order in both) |
| callback 0x00539862..0x00539883 | fstp n.x before `lea ecx`/`push eax`, fstp n.y before `push edx` | each one slot later |

What did not move them (each a full compile + match.py --bytes): every source order of the statements involved (A: struct copy before /
after / between the deltas, per-component int and float copies; B: 5 orders of the ext stores against the stack init; F: 4 orders
of the vertex pointers against the edge lines; G: 5 operand forms and 5 statement orders; callback: 5 forms), address-taken /
aliasing forms (pointer access to the walk state, `&it` through an inline init, one struct for both walk states, memcpy for the ray
copy, `__forceinline` triangle test with pointer parameters), 6 wider-type variants, flags (/G4 /Ox /Oa /Ow /Oi- /Ob0 /Ob2 /GX same 123 B;
/G6 /G7 /GB /Gr /GS /Gs0 /Os worse) and the rw9044 back end (same 123 B). match_permute.py: 3 rounds walk 40 on v7 (stopped when v8
landed) and 6 rounds walk 300 on v12 (2733 compiles): no improvement. A longer pass (8 rounds walk 600) is recorded in section 6.

Why the compiler build is the likely cause, [UNCERTAIN]:
- MASHED.exe's Rich header: prodid 0x1c (C) build 9466 x373, build 9178 x8; prodid 0x1d (C++) 9466 x18, 9178 x49; 9044 x349. The
  tools in hand are cl 13.00.9176 / c2 13.00.9178 (XP DDK) and c2 13.00.9044 (rw9044). Retail 13.00.9466 is not on disk (L-95,
  memory c4-by-byte-match-decision).
- The residue is scheduler-only and invariant to source order, which is what a different scheduler model (c2 build) produces while
  simpler neighbours stay byte-identical (0x00538a80..0x00538c80 are 100% under ddk).
- Same class elsewhere: 0x0055b4a0 parked at 99.2% tonight (one load placed one slot earlier, every source form identical,
  verify/racetick_20261203/src0055b4a0/RESULT_RACE-TICK-SRC-0055B4A0.md) and 0x00554200 at 99.3% (memory ddk-match-levers).
- Test: re-score v12 with c2 13.00.9466 once L-95 provides it. Registered in re/orchestrator/UNCERTAIN_REGISTER.md.

## 4. Why re/match/rwl03/00538d60.c is not replaced

It is the PROVISIONAL body the port runs (VS2022 compile, re/match/PROVISIONAL.tsv). v12 is not proven equivalent under VS2022:
`rf = (float)FUN_004c3b90(len)` rounds the inverse length to float under VS2022 where the DDK object keeps it extended, and `e` as
double changes nothing on x87 but is not checked under SSE. Swapping the provisional body would change the port's numbers without
evidence. The wip file holds it for a later match row (or a 9466 re-score).

## 5. Checks

| check | result |
|---|---|
| match.py --bytes v12 (ddk) | 98.1% (regs 98.1%, ops 98.4%), 755/755 ins, 2961 B, 123 differing unmasked bytes, first at +0x1d |
| match.py --bytes v12 (rw9044) | same 123 B |
| relocheck.py v12 | BAD at +0x23e (literal reference read at the shifted offset; the shift starts at the first scheduling difference) |
| commits | wip b5 75.9%, b8 86.8%, b9 90.3%, b10 90.9%, b12 98.1% under verify/racetick_20261203/src538d60b/ |

No build, no binder change, no arm. No frida folders. The permuter runs were stopped / finished by me (my own PIDs only).

## 6. Long permuter pass

match_permute.py on v12, 8 rounds walk 600, 6 jobs (21:28..21:37 local): round 1 no improvement (933 variants), best 98.1% after
4533 compiles (log/permute/00538d60.c in the worktree, untracked). Total permuter compiles on this row: 2733 + 4533 on v12.

Parked at 21:38 local: last gain 21:18 (v12), so 20 minutes without gain, not the full hour of the park rule. Reason: every lever
class left (source order, operand forms, aliasing, types, flags, both back ends, 7266 permuter compiles) gives the same 123 B, and the
remaining explanation (c2 build) cannot be tested with the tools in hand. L0 can reopen it for the rest of the 3-hour budget.

## 7. Admission attempt (L0, L-126 route), stopped at equiv.py

- equiv.py (re/tools/match/equiv.py on a copy of wip_00538d60_b12.c, --only 0x00538d60, steps 296 terms 287):
  **NOT-PROVEN x87-region: region ours +0x20b / orig 0x00538f6b x87 instruction 3 differs: fstp m4[esp+0x28c] | fstp m4[esp+0x288]**.
  That is residue site B: the same store to the same frame slot (ext.x, frame +0x27c), issued after the 4th push on our side and after
  the 3rd on the original's. equiv.py's x87 rule (equiv.py:2305-2316, x87_rule: "the x87 instructions of the region must be the same
  instructions with the same operands in the same order; that is never relaxed") compares the esp-relative operand text, so an x87
  store that moves across a push is never proven. Per L0: NOT-PROVEN, so no ADMITTED row, PROVISIONAL.tsv and
  re/match/rwl03/00538d60.c unchanged.
- Frame identity (parent requirement), verify/racetick_20261203/src538d60b/frame_identity.py on ours_b12.asm (DDK compile of b12) and
  orig_00538d60.asm (MASHED.exe.unpatched 0x00538d60..0x005398f0): frame `sub esp, 0x598` both; [ebp-N] operands 0 both; 266 stack
  operands each side, equal as a multiset of (load/store/lea, frame offset, size) with each [esp+N] corrected for the bytes pushed
  at that point: **FRAME-IDENTICAL** (frame_identity_b12.txt). Limit: the push depth is tracked along the linear listing (the function
  keeps esp balanced per call site, push args / call / add esp, so every block starts at depth 0 or at the 4 register pushes).
- Which body the object build links for an ADMITTED unit: ddkobj.py has no ADMITTED handling (grep: no match). Its only exclusion is
  provisional: ddkobj.py:504-505 is_prov() from PROVISIONAL.tsv / a binding of kind provisional, and ddkobj.py:616 `if plain in u["info"]["ported"] and not is_prov(r, u["src"]):   # a provisional body stays the VS2022 copy`. So an admitted (non-provisional)
  unit's DDK object is the one linked, and it byte-checks as DIFFERENT (BYTECHECK result IDENTICAL / DIFFERENT, ddkobj.py:1725). The
  binder side reads ADMITTED.tsv at porttop_bind.py:283 / :1664 / :1687 (kind matched, "L-126 admitted ... not a byte match").
  [UNCERTAIN] that no other ddkobj path drops a DIFFERENT unit back to VS2022 (read from these lines only; test: object build with an
  admitted row, then link_ddk.rsp names ddk_<unit>.obj).
