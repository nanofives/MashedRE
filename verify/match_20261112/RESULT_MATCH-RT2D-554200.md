# RESULT MATCH-RT2D-554200: compiler shaping for 0x00554200 (Rt2d path stream read)

Verdict: RED. 0x00554200 stays at 99.3% under rw9044 (141/141 ins, regs 99.3%, ops 100%). Source body unchanged; the
header comment of `re/match/s24/00554200.c` gains a run 41 note (comment only). No promotion TSV (nothing matched).
Match-only row: no build, no gates. Branch `orch/MATCH-RT2D-554200` from `orch/MATCH-RT2D-RESID` b7414f7ae.

Toolchain and flags: the file's own `// TOOLCHAIN rw9044` (VC6 SP5 cl 12.00.8804 + Processor Pack c2 13.00.9044,
L-131) and `// FLAGS: /O2 /Ob1 /G5`, C. Command: `py -3.12 re/tools/match/match.py re/match/s24/00554200.c --only 0x00554200 --show`.
The source is not #included by mashedmod (checked: no PortTop include of `re/match/s24/00554200.c`), so no VS2022 compile was needed.

## The residual (unchanged)

Block 0x0055428d..0x005542b4, original vs ours (current source):

| # | original | ours |
|---|---|---|
| 0x00554295 | `mov eax,[esp+0x20]` (hdr.extra) | same |
| 0x00554299 | `lea ecx,[ecx+ecx*2]` | same |
| 0x0055429c | `mov [esi+0x18],esi` (parent) | `mov [esi+0x10],eax` (extra) |
| 0x0055429f | `mov [esi+8],edx` (flagA) | `mov [esi+0x18],esi` |
| 0x005542a2 | `mov [esi+0x10],eax` (extra) | `mov [esi+8],edx` |
| 0x005542a5 | `mov edx,[0x7d3ff8]` | same |

## What was measured this run (about 10,800 compiles)

1. **Flag sweep** on the current source and on form (d) (store through `obj->parent`): `/G3 /G4 /GB /Ox /Op /Gf /Ogtyb1`
   leave 99.3% / 94.3%; `/G6` 82.3%, `/Oy-` and `/Og /Oi /Ot` 73.9%, `/O1` 38.3%. Flags are not the lever.
2. **Statement order sweeps** (all at or below 99.3%):
   - 5,640: every order of flagB / count / parent / flagA / extra store, with and without an `extra` temp and a `size`
     temp, extra stored directly, through the temp, or through `obj->parent`.
   - 270: parent-routed flagA and extra stores x order x size from `count`, `obj->count`, `obj->parent->count`.
   - 720: the three hdr reads (count, flags, extra) into locals in all 6 orders at the top x 120 store orders. Reading
     extra at the top costs (best 92.9%): the original's load sits after the flagB store.
   - 496: `count *= 0x18` / `count = count * 0x18` (multi-definition count) at every position. c2 still sinks the multiply
     to the call.
   - 2,520: stores through `result` and `obj->parent = result` (1 or 2 swaps) x 120 orders. `result` is copy-propagated
     to `obj`; no effect.
   - 800: local declaration order (400 orders x forms (c) and (d)). Scores identical across orders: declaration order is
     not a lever.
3. **Multi-definition temporaries** (temp reused from `c`, `buf`, `flags`, or `int extra = 0`): all 93.6%, same as form (c).
4. **Dead or redundant stores** (`obj->extra = hdr.extra` then a second store through `obj->parent` or `obj`): c2 keeps
   both stores, 78.5% to 99.3%.
5. **Pointer to the field** (`px = &obj->extra; ... *px = extra;`, `((int *)obj)[4]`, `*(int *)((char *)obj + 0x10)`):
   94.3% / 93.6%, the same as forms (d) / (c).
6. **Float `extra` in both structs**, direct copy x 120 orders: identical to int (99.3% best).
7. **Typed RwGlobals** (`char *` global; a struct with `rwmalloc` at +0x108 accessed as `g->rwmalloc` or
   `((RwG *)g)->rwmalloc`): 99.3% (char *), 97.9% (struct, changes registers in other blocks).
8. **Malloc call forms** (unsigned / swapped / `sizeof` products, `[0]` indexing, function-pointer local): no gain;
   a function-pointer local adds an instruction (83.8%).

## New finding: the block can be produced, at a cost elsewhere

Form (d) plus the global loaded into a local right before the call:

```c
      extra = hdr.extra;
      obj->parent = obj;
      obj->flagA = flags & 1;
      obj->parent->extra = extra;
      g = DAT_007d3ff8;                       /* int g; */
      buf = (*(MallocFn *)(g + 0x108))(count * 0x18, 0x301a1);
```

gives the original's exact order of all eight instructions from 0x00554295 to 0x005542a2, including
`lea ecx,[ecx+ecx*2]` right after the hdr.extra load (85.1%, regs 88.7%, ops 100%). What is left: the global goes to
eax instead of edx (`mov eax,[0x7d3ff8]` is the 5-byte A1 form, so every later jump target moves by one), and the
item-array read size uses `lea edx` instead of `lea eax` at 0x005542c7. The mechanism, read off the outputs: in every
form where the extra store comes last (d, pointer-to-field), c2 gives the `count * 0x18` product eax and the lea stays
after the stores; when another value holds eax at the multiply (here `g`), the product stays in ecx and the scheduler
hoists the lea next to the load, as in the original. Placing `g` anywhere else (before the stores, between them,
before `FUN_00554150`, as `char *` or `unsigned`, 147 variants) scores 80.1% to 94.3% with other registers moved.
[UNCERTAIN: which source form keeps eax busy at the multiply with the global in edx. Evidence missing: a variant that
does it. The `g` form is the first that reproduces the block's instruction order.]

A micro test harness (the case-1 block alone in a small function, rw9044 `/O2 /Ob1 /G5 /FAs`) reproduces the current
output exactly for the direct form, but not for the temp forms (there the extra store stays last), so the full
function is the only reliable test bed.

## Not tried yet

- `g` (or another value in eax) combined with permutations of the item-array read and the 0x1a1 chunk code, to move
  the global back to edx.
- The permuter (`match_permute.py --walk`) started from the `g` form.

## Files

- `re/match/s24/00554200.c`: header comment only (run 41 note); score re-checked at 99.3% after the edit.
- `verify/match_20261112/RESULT_MATCH-RT2D-554200.md`: this file.
- Variant generators and per-variant outputs stayed in the session scratchpad. They are not evidence for a promotion.

# Attempt 2 (run 41, second Opus-high attempt, 2026-11-12)

Verdict: RED. 0x00554200 stays at 99.3% under rw9044 (141/141 ins, regs 99.3%, ops 100%). Source body unchanged
(header comment gains an attempt-2 note, score re-checked at 99.3% after the edit). No promotion TSV. No build, no
gates, no game run (match-only row). About 33,400 compiles, toolchain and flags as above.

## Scheduler and allocator facts measured this attempt (c2 13.00.9044, `/O2 /Ob1 /G5`)

- The block scheduler reorders stores to different offsets of esi freely (source `B C P X F` comes out with the
  parent store before the flagB store) and hoists `push 0x301a1` above stores, but never moves an hdr load
  (`[esp+..]`, address-taken local) above an obj store (source `B C P F X` keeps the `[esp+0x20]` load after the
  flagA store). Ties between the three late stores follow source order (direct `X P F` stays `X P F`, form (d)
  `L P F X` comes out `P F X`). So the original's block needs the extra load before the parent and flagA statements
  and the extra store after them in c2's statement list, which only a surviving temporary gives.
- Every form where that temporary survives changes the register pairs at the malloc call. Census of 1,500 random
  bodies restricted to the original's memory order (load before P and F, store after both), with the merge blocked by
  a store through `obj->parent` on X, F, C or B, with and without a `g` local, and with the five prefix statements
  shuffled. (product, global) pairs seen: (eax, ecx) 382 + 155, (eax, edi) 118 + 31, (ecx, eax) 86 + 18,
  (eax, edx) 62 + 17, (edx, eax) 43, (edx, edi) 14, (eax, ebx) 17 + 6, plus forms where the lea is not the `ecx*2` form.
  The original's pair (ecx, edx) with the late store did not appear once. The direct form is the only one that gives
  (ecx, edx), and it places the extra store first.
- [UNCERTAIN: which source form keeps both the original's store order and the (ecx, edx) pair. Evidence missing: a
  variant that does it. In 33,400 compiles this attempt and about 10,800 in attempt 1, none did.]

## Variants tried this attempt (none above 99.3%)

| Family | Compiles | Best |
|---|---|---|
| size temp x `g` local x extra form (temp + direct store, temp + `obj->parent` store), all statement orders | 960 | 99.3 (direct) / 98.6 (late store) / 87.9 (g) |
| `__forceinline` / `static __forceinline` setter taking (obj, flags, count, hdr.extra), 6 body subsets x all store orders x 2 argument orders x call before / after the other stores | 1,240 | 99.3. Inline parameters are merged like a single-use temp |
| extra form (direct, d, g) x 8 multiply spellings (`0x18 * count`, `count * 3 * 8`, `(count * 3) << 3`, unsigned, `obj->count`) x 7 item-array read spellings (nested if, int compare, `0x18 * obj->count`, unsigned, `* 3 * 8`) | 168 | invariant: 99.3 / 94.3 / 85.1 |
| multi-definition temps reusing `c`, `ret`, `buf` (cast), `hdr.type` x stores via obj / obj->parent / result / obj->parent->parent x orders | 168 | 99.3 (only when the store lands first) |
| global-pointer local types (`MallocFn *` slot pointer, `void *`, `MallocFn *` indexed, `int *`, `unsigned`) x 5 positions, in direct and (d) forms | 54 | 99.3 (pfn in direct form, store first). (d) + `void *` g at pos 3 puts the global in edx but the product in eax (87.9) |
| random bodies: extra form x g x size x multiply source x full prefix permutation | 3,000 | 99.3 |
| g + size temp placements (LPFGZX family) | 12 | 87.9: the size temp is sunk to the call, product eax |
| side effects inside one expression (`obj->extra = hdr.extra + (P, F, 0)`, `| ^ - * &` variants, reversed operands) | 20 | 98.6: c2 hoists the comma side effects as statements before the load |
| local declarations moved into a block scope `case 1: { ... }` (all subsets of count, flags, buf, c, extra, g) x forms dir / c / d / g | 135 | invariant: 99.3 / 93.6 / 94.3 / 85.1 |
| stores through `obj->parent` / `obj->parent->parent` as merge blockers on B, C, F, X (1 or 2 of them) x every order of B C L P F X | 4,800 | 99.3 (store first). With the late store kept (e.g. `L P obj->parent->flagA X`): 94.3, product eax |
| extra store inside the malloc call arguments (`count * 0x18 + (X, 0)`, `(X, count * 0x18)`, in the target or hint) | 20 | 94.3: hoisted as a statement, same as (d) |
| multi-definition count (`count *= 0x18`, `count = count * 3` + `* 8` / `<< 3`, `count *= 3`) at every position, with temp + direct / parent store, with and without g | 2,800 | 99.3 (store first) |
| no `count` local (`obj->count = hdr.count`, multiply `obj->count` or `obj->parent->count`) x forms dir / c / d / g x all orders | 12,240 | 95.0: the count load moves after the stores |
| `register` on count / flags / extra / g x forms dir / c / d / g | 36 | invariant |
| boolean spellings of flagA / flagB (`? 1 : 0`, `!!`, `!= 0`, `>> 1`, `== mask`) x forms dir / d / g | 108 | invariant |
| `match_permute.py --walk 400` from the g form (seed 3) and from form (d) (seed 5), 900 s each | 3,485 + 2,680 | g: 93.6. d: returned to the 99.3 body (moved the store back up) |

## Remaining diff (unchanged)

One store out of place at 0x0055429c..0x005542a2: the original stores parent (`mov [esi+0x18],esi`), flagA
(`mov [esi+8],edx`), then extra (`mov [esi+0x10],eax`). Ours stores extra first, then parent and flagA. Every other
instruction of the 141 matches, registers included.

## Next

Fable 5.2 high on claude3 (gate 1: Opus high failed twice on this RVA). Leads not yet measured: c2's own switches
(`/d2...` debug dumps of the scheduler or allocator), if any can be made to print the statement list; a source form
where the extra value comes from a second, non-mergeable read (for example an hdr field read through a pointer
that c2 does not copy-propagate).
