parked: 0x00538d60 at 21.1% (re/match/rwl03/00538d60.c unchanged; best variant here 20.8%) after ~15 min of frame shaping; the residue is
structural (frame layout, record copy form), far from the 70% park line, and needs a dedicated compiler-shaping worker (permuter-scale),
not the stack worker's budget. No PROVISIONAL drop, no promotion, no bind change: 0x00538d60 stays a named stop on the stack.

# RESULT RACE-TICK-SRC-00538D60, match attempt (run 63, stack worker, orch/RACE-BIND-63)

Row id note: roadmap.ps1 claim RACE-TICK-SRC-00538D60 was REFUSED (id 'merged', run 61); L0 to open a new id if this goes on.
Start: re/match/rwl03/00538d60.c (// FLAGS /O2 /Ob1 /G5, no TOOLCHAIN line = ddk): 21.1% (regs 34.7%, ops 75.1%), 676 of 755 original
instructions (0x00538d60..0x005398f0, 2960 B). rw9044 gives the same 21.1%. No vendored RenderWare collision source exists in the tree.

## Variants tried (verify/racetick_20261203/src538d60_63/wip_00538d60_v4.c = the last one)

| variant | change | score | frame (ours / original 0x598) |
|---|---|---|---|
| v0 | as committed | 21.1% | 0x574 |
| v1 | inverse-delta arms `!= 0` first (the original takes the fdiv arm first: jnp at 0x00538dd0 / 0x00538e05 / 0x00538e3a) | 20.7% | 0x574 |
| v2 | ostk[64], istk[32] (the original's ostk spans 0x298..0x598 = 64 records, istk 0xd8..0x258 = 32) | 20.7% | 0x55c |
| v3 | declaration order tri, iray, ref0, istk, ray, ostk | 20.7% (same code: the compiler does not place by declaration order) | 0x55c |
| v4 | ray record 16 floats (the original copies 0x40 B, esp+0x258..0x294 -> 0x8c..0xcc) | 20.8% | 0x57c |

## Residue by address (original side)

- Frame: sub esp,0x598 at 0x00538d60 (ours 0x57c with v4); 7 dwords of locals not reproduced.
- Ray record: start at esp+0x258, delta 0x264, inv 0x270, ext 0x27c, 4 more dwords to 0x294; stored start/delta interleaved per component
  (0x00538d6c..0x00538db8: mov edx,[eax]; mov [esp+0x258],edx; fstp [esp+0x264], ...); ours stores all three start dwords first.
- Sector entry copy 0x00539230..0x005392c3: 16 dwords moved with unrolled mov pairs into esp+0x8c..0xcc; ours compiles `iray = ray` as
  rep movsd (so the original's copy is not a plain struct assignment, or the record is not one struct).
- After the copy the original reuses esp+0x264 (ray.delta[0]'s slot) as the irec spill (0x005392ef mov [esp+0x264],ebp): the outer ray
  is dead in the inner walk there, which our source does not express.
- Stack records: ostk base 0x298 (ours 0x28c), istk base 0xd8 with ref0 at 0xd0 (0x005392b5 lea eax,[esp+0xd0]; 0x005392ca); tri record at
  0x58 (header of re/match/rwl03/00538d60.c).
- abs pattern 0x00538e51..: fcomp [0x5d757c] then a reload fld [ecx] and `and eax,0x100; je` before fchs; ours fcom / test ah,5.

## Why it matters for the stack

Its record-301 and record-302 replay differences are frame artifacts (RwMatrix pads read by SSE transforms, and FUN_00420870's
`rep movsd` copy at 0x00420b40 of a matrix holding stack residue: RESULT_RACE-TICK-SRC-00538D60-WRITER.md), so only a body on the
original's frame (a byte match) removes them (L0 routing 2026-12-03, as 0x00462950 / NAME16).
