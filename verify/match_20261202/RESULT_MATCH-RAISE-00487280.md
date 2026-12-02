not met (no byte match), match of 0x00487280 raised from 58.7% to 93.6% (re/match/racepath/00487280.c @ 36ad64ba7, match.py --bytes: 403 of 2677 B differ); the source stays PROVISIONAL (equiv NOT-PROVEN), in-situ ref1 replay on the new source IDENTICAL-FOR-N 600 of 600, 2 of 2, 0 allowed blocks

# RESULT MATCH-RAISE-00487280 (run 61, G1, match + PROVISIONAL refresh)

Worker claude-opus-5-5 high on claude3 (moved from claude2 at the lead's request). Branch `orch/MATCH-RAISE-00487280` from
orch/integration 5d850fb38, worktree `.worktrees\MATCH-RAISE-00487280` (C:, match.py). Raw data
`D:\MashedWT\MATCH-RAISE-00487280_data` (hashes: verify/match_20261202/raise487280/RAW_SHA256.txt).
Checkpoint: verify/raceload_20261202/RESULT_RACE-TICK-SRC-00487280.md @ 4bad11b2d (58.7%, NOT-PROVEN at the x87 load
order at 0x004872c6, PROVISIONAL on in-situ ref1 600 of 600). Owned RVA: 0x00487280 only.

UNCERTAIN_REGISTER / VERDICTS hits (L-189): no line of re/orchestrator/UNCERTAIN_REGISTER.md and no row of
verify/provinsitu_ref1_20261121/VERDICTS.tsv names 0x00487280 (the 0x00487180 row of VERDICTS.tsv:178 is the old tlr
source, superseded by the admitted re/match/racepath/00487180.c). No decision question raised.

## 1. Result (match and replay-C4 counted apart, RULE 9)

| rva | source | match.py --bytes | relocheck | equiv.py (tool d1a827e7d) | equiv_dyn 32 runs | listed as |
|---|---|---|---|---|---|---|
| 0x00487280 | re/match/racepath/00487280.c @ 36ad64ba7 (sha256 67c02514...) | 93.6% (regs 93.6, ops 97.9), 671/675 ins, 403 of 2677 B differ, first at +0x113 | BAD, checked=46 unchecked=0 (offsets do not line up past the first length difference) | NOT-PROVEN x87-motion at orig 0x004872c6: `mov m4[esp+0xcc],ecx` moved across x87 instruction 15 `fadd m4[esp+0xcc]` | random 18 same / 14 differ (only stack-local addresses passed to callees: the frame residue of section 3), seeded 32 same | PROVISIONAL.tsv (row replaced, one row per RVA) |

Byte-matched 0, replay-C4 0, promotion TSV none (not 100%). The source is semantically the checkpoint source (same
statements per the listing 0x00487280..0x00487cf6); only declarations, scopes and operand forms changed.

## 2. What moved the score (DDK cl 13.00.9176 / c2 13.00.9178, /O2 /GS /Ob1), each measured with match.py --bytes

| step | lever | score |
|---|---|---|
| checkpoint | | 58.7% (2298 B) |
| 0 | `if (cam == 0) return 0; if (world == 0) return 0;` (the checkpoint's probe m_nested.c): the shrink-wrapped prologue of the original, ebx/esi/edi pushed after the two tests (0x004872c9) | 45.6% (2243 B; the percent drops while the alignment re-syncs, bytes improve) |
| 1 | delta.x as `DAT_0070305c.x * (0, DAT_005cf47c)`: the comma operand is loaded first, so `fld [0x5cf47c]` hoists above the 0x0070305c stores (orig 0x004872e2). Closes the old equiv first difference at 0x004872c6 instruction 2 | 46.1% (2205 B, frame unchanged) |
| 2 | `if (data.found == 0) return 0; if (FUN_0045c110(...) != 0) return 0;` as two ifs: c2 keeps the not-found block in source order (orig 0x00487554..0x0048761d), the `||` form moved it to the end | 61.0% |
| 3 | `line.end = delta;` then `line.end.y = line.end.y + (0, obj->pos.y)` (z alike): orig reads line.end.y/z from memory after the copy (0x0048739d, 0x004873c1) | 63.2% |
| 4 | one vector for the hit-block scale (`rec->a * 0.02`) and the tail scale (`w * m->right`), separate from the 0x004c39b0 argument: orig keeps x in st0 and spills only y/z | 70.4% |
| 5 | block-scoped `n` (0x004c39b0 argument) and `d` (0x004726f0 argument) | 78.1% |
| 6 | `q` term order `q.x + (0, ltm->up.x)` (orig `fld [ebx+0x10]` first, 0x00487667) | 78.4% |
| 7 | frame: `t` block-scoped in `if (rec != 0)`, `q`+`r` one struct, `maxY`/`maxX` one 2-float array, a second float for the tan result | 93.0% (frame size 0x164 as orig) |
| 8 | `m->flags |= 0x20003` after the twelve matrix stores (orig 0x0048763d / 0x0048765f) | 93.2% (411 B), checkpoint 9d142523b |
| 9 | dot product parenthesised `(x*rx + y*ry) + z*rz`: from step 2 on c2 emitted (y + z) + x, the original sums (y + x) + z (0x00487bf2..0x00487c11); any explicit grouping gives the original order (all nine forms tried compile the same) | 93.6% (403 B) |

Frame map, normalised to esp after `sub esp,0x164` (ours from /FAs, orig from the listing with push depth tracked):

| local | orig | ours |
|---|---|---|
| minX / t / a | 0x00 | 0x00 |
| maxY, maxX | 0x04, 0x08 | 0x04, 0x08 (mx[0], mx[1]) |
| w / minY / w2 | 0x0c | 0x0c |
| q, r | 0x10, 0x1c | 0x10, 0x1c (qr.q, qr.r) |
| c[8] | 0x28 | 0x28 |
| delta | 0x88 | 0x88 |
| 0x004c39b0 arg n | 0x94 (shared with the scale vector e) | 0x94 (shared with d) |
| line | 0xa0 | 0xa0 |
| data | 0xbc | 0xbc |
| scale | 0x10c | 0x118 |
| 0x004726f0 arg d | 0x118 | 0x94 |
| scale vector e | in n's slot 0x94..0x9f | 0x10c |
| inv | 0x124 | 0x124 |

Measured (compile sweeps, frame maps in the data folder): declaration order never moved a slot; a function-scope
address-taken local gets its own slot; a block-scoped address-taken local shares a slot with locals dead over the
block's extent (the extent, not the live range: a block opened before 0x0045c030 kept `n` out of `q`'s slot); slot
order follows reference count / size. No variant put `e` into `n`'s slot while `d` kept its own slot at 0x118: every
variant that packs `e` with `n` moved that slot below `c` (0x28).

## 3. Residue (403 B)

1. Frame: `e`, `d`, `scale` slots (table above): every access to them differs in its disp32.
2. Scheduling, instruction set equal: `fld [edi+0x34]` vs the line.end.y store (orig 0x00487393), line.type store
   (0x004873c8); hit block `mov data.a.z` vs `fxch` (0x0048748d); q stores (0x00487686..0x004876bf); `fstp a`
   (0x004876f1); r = q copy order (0x0048772b..); cross product load (0x004877a9..); min/max initialiser stores before
   the c[] fill (0x004877ed..0x00487805).
3. Operand order: data.f4c `fld t; fmul [0x5cf47c]` (orig 0x00487535; ours loads the constant first, unchanged by
   comma, double casts, a temp or statement position). Commutative, so no value effect.
4. Tail (step 9 closed the dot-product order): orig stores maxY - minY as a float to maxY's home (0x00487c1d) and divides by it (`fdivr dword`, 0x00487c49);
   ours spills a double temp (`fstp qword` / `fdivr qword`) with every form tried (named float, block float, w2, inline,
   float-cast tan). The tail vector: orig keeps e.x in st0 (`fld [b.x]; fadd st(1)`, 0x00487ca3), ours stores it.
5. `mov eax, 1` before the final `add esp, 0x20` (0x00487ce7).

## 4. Replay re-run on the new source (RULE 13 / 33, the evidence leg for PROVISIONAL)

Harness: verify/match_20261202/raise487280/run_arm.py (= verify/raceload_20261202/ticksrc487280/run_arm.py, ref1 recipe
unchanged, own data folder and lock label), bodies from provlink_pair.py (provlink.link of the two racepath sources, both
status OK, 0 unresolved), root D:\MashedWT\PROV-INSITU-REF1_root, compares re/frida/prov_compare.py strict (no allowed pair).

| run | source of 0x00487280 | vs | verdict | install | calls |
|---|---|---|---|---|---|
| c0, c1 (14:00, 14:01) | none | each other | IDENTICAL-FOR-N 600 of 600, 0 allowed blocks | - | - |
| b2 | 36ad64ba7 (93.6%) + admitted 0x00487180 | c0 and c1 | IDENTICAL-FOR-N 600 of 600, 0 allowed blocks | 2 sites, 0 failed (jmp_ok) | 0x00487280 276, 0x00487180 96; 0 before the anchor |
| b3 | same | c0 and c1 | IDENTICAL-FOR-N 600 of 600, 0 allowed blocks | 2 sites, 0 failed | 276 / 96 |

Committed extracts: raise487280/cmp_strict_b2_c0.json, cmp_strict_b2_c1.json, cmp_strict_b3_c0.json, cmp_strict_b3_c1.json,
cmp_c1_c0.json, cmp_b2_c0c1.json, cmp_b3_c0c1.json (pair c0/c1 allowed, also IDENTICAL), prov_b2.json, run_all.log.

**First run on the 93.2% checkpoint 9d142523b: DIVERGED** at tick 300 (first race tick), blocks 0x006c3400 / 0x006c3800
(page 0x006c3000), raw 0x006147d8, b2 and b3 against both controls, controls c0 = c1 600 of 600
(raise487280/run1_diverged/). Bisect on the same day and harness, 0x00487180 unchanged:

| arm | source | verdict vs c0 |
|---|---|---|
| o4 | checkpoint 4bad11b2d (58.7%) | IDENTICAL-FOR-N 600 of 600 |
| x1 | + two-if prologue | IDENTICAL-FOR-N 600 of 600 |
| x3 | + comma on delta.x | IDENTICAL-FOR-N 600 of 600 |
| x4 | + split found / 0x0045c110 returns | DIVERGED at 300 |
| x7, x9 | later steps | DIVERGED at 300 |

The x3 / x4 listings differ in block placement, two commutative operand swaps in the cross product (exact) and the
dot product feeding 0x004a3384: x3 `y, x, faddp, z, faddp` (the original's order, 0x00487bf2..0x00487c11), x4
`y, z, faddp, x, faddp`. Step 9 put the original order back and the re-run above is IDENTICAL. equiv_dyn.py
(32 seeded runs) reported SAME on the diverging source too, so it does not see this reassociation.

## 5. Checks

| check | result |
|---|---|
| match.py --bytes (committed source 36ad64ba7) | 93.6%, 403 B differ |
| relocheck.py | BAD checked=46 (expected below 100%) |
| equiv.py (tool d1a827e7d) | NOT-PROVEN x87-motion at orig 0x004872c6 instruction 15 (was instruction 2) |
| equiv_dyn.py --runs 32 / --seeded | DIFFERS 18/14 (stack addresses) / SAME 32 |
| VS2022 compile (after step 9) of mashedmod/src/mashed_re/Match/PortTop_00487280.cpp (/EHa /W3 /O2 /DMASHED_STANDALONE, the exe TU that includes the source) | rc 0, no warning |
| provlink (verify/match_20261202/raise487280/provlink_pair.py) | 0x00487280 OK 2788 B, 0 unresolved; 0x00487180 OK 260 B |
| PROVISIONAL.tsv duplicate keys (`git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d`) | empty (row 0x00487280 replaced in place) |
| prov_drop.py (dry run) | 0x00487280 not listed for a drop (below 100%) |
| full builds, ddkobj check, binder selftest | not run: match-only row, no bind state, rsp or build input changed (a PROVISIONAL row keeps its unit out of the object build, ddkobj.py load_provisional; the checkpoint RESULT section 4 lists 0x00487280 as a one-function unit on its VS2022 body) |
| G-CTRL / B / 12x4 | not run (match-only row) |
| frida-<hash> folders | 8 before; 16 new during the row: 14 from this row's 14 detorig runs (start times match each arm), deleted; 2 (13:49:19, 13:50:17: no arm of this row started at those times) left |

## 6. Not done

1. Byte match: residue of section 3. The frame slot of `e` / `d` / `scale` is the largest single item; the
   tail double spill and the f4c operand order resisted every form listed.
2. frida-replay C4 for 0x00487280: needs the write-set leg (`--prov-wlog`).
3. The stop after 0x00487280 on a port arm stays blocked by 0x00451280 in the load (RACE-TICK-SRC-NOROW-A).
