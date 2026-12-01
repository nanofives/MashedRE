Not met: 1 of the 3 RW-Physics walls of this row has a byte-identical source (0x00564c80, C4 by match once the train applies re/promotions/RACE-LOAD-WALLS-PHYS-SRC-2.tsv). 0x005646c0 has a new provisional source at 89.7%, and 0x00565260 rose from 25.3% to 29.5% and stays provisional. With RACE-LOAD-WALLS-PHYS-SRC, 10 of the 12 RW-Physics walls now have a byte-identical source (was 9).

# RESULT RACE-LOAD-WALLS-PHYS-SRC-2 (run 58, 2026-12-01)

Row: checked sources for the RW-Physics walls RACE-LOAD-WALLS-PHYS-SRC left open: 0x00564c80 and 0x005646c0 had no
source, and 0x00565260 had a provisional source at 25.3%. Row kind: match-only. No exe body was added, no bind state was
touched, porttop_bind.py was not run and no librw binding was added. The hand ports (Collision/Rwp*.cpp) were not read: every source
was written from the original disassembly (re/tools/match/odis.py) with the Ghidra decompilation (decomp_pc.py, pool
slot 10, read-only) as a reading aid. RenderWare-Physics is not vendored (L-145), so no libid route.

Branch `orch/RACE-LOAD-WALLS-PHYS-SRC-2`, worktree `.worktrees/RACE-LOAD-WALLS-PHYS-SRC-2`, created from
`orch/RACE-LOAD-WALLS-PHYS-SRC` @ 588e30ccd as briefed. **Stacked (RULE 12):** `git merge-base --is-ancestor 588e30ccd
orch/integration` is false (integration @ 9151b7651), so the branch still carries the two PHYS-SRC commits under this row's
commits. It needs a rebase onto orch/integration once PHYS-SRC merges. This row has no ddkobj check, selftest or arm, so
nothing it reports depends on the base.

## Per wall

| rva | size | before | after | source | evidence |
|---|---|---|---|---|---|
| 0x00564c80 | 1179 | no source (raw g2s 29.6%, unreviewed) | **C4 by match** (TSV line `0x00564c80	match	re/match/rwps/00564c80.c	1	<RESULT>`) | re/match/rwps/00564c80.c | match.py --bytes 100.0%, BYTE-IDENTICAL 1179 B; relocheck OK 9/0 |
| 0x005646c0 | 1465 | no source (raw g2s 10.8%, unreviewed) | **PROVISIONAL** (new row), 89.7% | re/match/rwps/005646c0.c | match 89.7% (regs 91.0, ops 99.2, 389/390 ins); equiv NOT-PROVEN call-sequence at entry (below) |
| 0x00565260 | 747 | PROVISIONAL, 25.3% | **PROVISIONAL**, 29.5% (row replaced, not appended) | re/match/rwps/00565260.c | match 29.5% (regs 54.2, ops 71.1, 185/190 ins); relocheck OK 1/0; equiv NOT-PROVEN, first difference moved from the entry to orig 0x00565384 |

Counted apart: **match C4: 1** (pending the train's `--apply --strict`). **Replay C4: 0.** ADMITTED: 0. PROVISIONAL: 2
(0x005646c0 new, 0x00565260 replaced).

PROVISIONAL.tsv verdict lines (verbatim tool output in the cited files):
- `0x005646c0	NOT-PROVEN	call-sequence: region ours +0x0 / orig 0x005646c0: ('chkstk', 0x2ad8) | ('chkstk', 0x2ad8)` (equiv_005646c0_src2.txt)
- `0x00565260	NOT-PROVEN	branch-condition: region ours +0x50 / orig 0x00565384: ...` (equiv_00565260_src2.txt; the term is
  the 16-bit compare of the node id word with param_2 at the slot-list search entry)

## Source notes (NO-GUESSING)

All three: XP DDK cl 13.00.9176 / c2 13.00.9178 (default ddk toolchain), `// FLAGS: /O2 /Ob1 /G5`. Every block in each
source header is cited by address. Field names are mechanical.

**0x00564c80** (byte-identical). Match levers, each measured with match.py on this source (scores in order: 24.9% first
draft, 44.8, 66.6, 70.3, 68.8, 70.0, 74.1, 81.1, 88.3, 85.8, 96.2, 100.0):
- block order: the oct == 0xffff insert (0x00564dfc) is the if-body and the leaf insert follows (0x00564e85), not the
  insert inside the descent loop;
- the box records (param_1 + id*0x20, param_1 + k*0x20) are expressions, not pointer variables. A pointer variable took a
  register the original gives to an integer;
- the id-word flag is `|= 0x8000` / `&= 0x7fff` on the word. The DDK narrows those to the byte ops at 0x00564f2e /
  0x005650d2. A byte-typed access does not;
- the 8-word fill is a do-while with `base = c*10` after `i = 0` (0x00564fc5..0x00564fe8);
- the callees 0x00565120 / 0x00565160 / 0x005651b0 are declared with unsigned short parameters (the original pushes c
  unmasked at 0x00565082). 0x00564310 is declared returning unsigned short, with o an unsigned int
  (`mov bx, ax` + `and ebx, 0xffff` at 0x00565057). The callees' own sources (re/match/rwps/00565120.c, 005651b0.c,
  re/match/rwl05/00565160.c, 00564310.c) declare these as unsigned int and mask inside: same cdecl stack slots and EAX,
  different declared width. These callees are used read-only, and no other file was changed.

**0x005646c0** (89.7%). It is an explicit-stack walk over the grid (frame 0x2ad8, __chkstk at 0x005646c5), and the node-list
visit appears twice in the original (0x0056473d and 0x00564a0c). The source writes it once as a macro. Levers measured: the visit branch is
the if-body (bit 15 set) and the child push the else (58.7% to 83.1%); the pair-bit index is an expression, not a
variable (to 88.5%); `sp++` after the last child store (to 89.7%). The child-box pointer is a float pointer at
boxes[sp]+0x14, because the original addresses the child box from ESI = esp + sp*32 + 0x2fc (0x005649b1) (to 59.8% from
58.7%). Residue: the outer counter sp is carried in EBP here and in EAX in the original (0x005646f0..0x005646ff,
which also drops the original's `mov ebp, eax`), and `mov [esp+0x18], 0xff` is scheduled one x87 instruction earlier than
0x00564898. 22 further variants (sp loop form, declaration order, statement order at the loop top, cell / sp / mask types,
`register`, constants as globals) did not move it past 89.7%. relocheck reports BAD because the body is 5 bytes shorter
and the offsets no longer align. Every relocation names the right target (0x007dc8c8, 0x007dc8cc, 0x00563e70, the
constants 0x3f19999a / 0x3ecccccc that sit at 0x005cc318 / 0x005e5418 per the 0x005641b0 source); __chkstk is unchecked.
0x00563e70 is declared here with unsigned int parameters (the original masks param_3 before the push at 0x0056483d). Its
own source declares unsigned short.

**0x00565260** (29.5%, was 25.3%). I rewrote it from the disassembly rather than editing the 25.3% source. The
unlink searches walk only through pp, with the list-head copy as the one memory local (0x005652d5 / 0x005653b1). c is
computed before k, and k is an unsigned int holding (unsigned short)(w & 0x3f), with the second compare cast to
unsigned short. That matches 0x00565284..0x005652a7 exactly (`and eax, 0x3f` + `and eax, 0xffff`, the 32-bit compare
at 0x0056529e and the 16-bit one at 0x005652a7). Equiv's first difference moves from the function entry to orig
0x00565384. Residue: the DDK build places the k == 0x3f block after the function tail, where the original falls into it at
0x005652b1. Six layout forms (negated condition, swapped compare order, two goto layouts, two switch forms) all place it the same
way. 21 variants in all. The behaviour is unchanged from the 25.3% source, including the recount loop that never
advances its node index (the original tests i != 0x3ff once at 0x00565464, then loops on n < 0x1f).

## equiv.py tool gaps found (for a tool row; equiv.py was not changed)

1. **__chkstk events never compare equal.** equiv.py:2752 (`if ea is not eb`) compares call events by identity. Two equal
   `('chkstk', 0x2ad8)` tuples therefore fail as `call-sequence`, so every function with a stack probe is NOT-PROVEN at its
   entry. Test: a scratch copy that compares tuple events by value (run from re/tools/match/, deleted after the run, never
   committed) gets past the probe and stops at orig 0x005646f5 on a partial-register term
   (equiv_005646c0_src2_scratchfix.txt). The verdict in PROVISIONAL.tsv is the merged tool's (1ed7ceb1a).
2. **Partial-register terms are not reduced to one form.** Examples: `and32(ins32(x, ld16(..)), 0xffff)` against
   `zx32(ld16(..))` (0x005646c0 at 0x005646f5, scratch run), and the ext16 compare forms at 0x00565384. The same class
   stopped 0x00565260 in RACE-LOAD-WALLS-PHYS-SRC.

## Checks run

| check | result |
|---|---|
| match.py --bytes, 3 sources | 0x00564c80 BYTE-IDENTICAL; 0x005646c0 89.7% (1289 differing bytes); 0x00565260 29.5% (618) (checks_src2.txt) |
| relocheck.py, 3 sources | 0x00564c80 OK 9/0; 0x00565260 OK 1/0; 0x005646c0 BAD from misaligned offsets (above) (checks_src2.txt) |
| equiv.py (merged tool 1ed7ceb1a), 0x005646c0 and 0x00565260 | NOT-PROVEN, both (equiv_005646c0_src2.txt, equiv_00565260_src2.txt) |
| c4_reclass.py batch --tsv re/promotions/RACE-LOAD-WALLS-PHYS-SRC-2.tsv (dry run, no --apply) | 1 pass, 0 refused, 0 skipped (c4_reclass_dryrun_src2.txt) |
| prov_drop.py (dry run) | KEEP 0x005646c0 and 0x00565260 (not-included, provisional); nothing to drop |
| PROVISIONAL.tsv duplicate keys (`cut -f1 \| sort \| uniq -d`, working tree and `git show HEAD:...` after commit) | prints nothing |
| VS2022 C++ compile of the 3 sources (`cl /c /TP /W3 /DMATCH_PORT`) | clean, no warnings (vs2022_compile_src2.txt) |
| L-184 / L-189 grep for the 3 RVAs: re/orchestrator/UNCERTAIN_REGISTER.md, gate_verdicts_manual.tsv and the *verdict* tables under verify/, re/, log/orch/, verify/provinsitu_ref1_20261121/PROMOTIONS.tsv | 0 hits. scripts/ghidra/call_targets_verdicts.json: 3 hits per RVA, call-target lines only, no verdict on behaviour. No replay or crash evidence exists for any of the 3 |
| mashed_lock.py status | free (no build, ddkobj check, selftest or arm was run: match row) |
| builds, ddkobj check, selftest, knob boot, G-CTRL / B / 12x4 | not run: match row, no exe TU includes these sources, so no ddkobj unit can turn DIFFERENT from this row |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 6 present, no harness run by this row, 0 deleted |
| disk | C: 102 GB free, D: 574 GB free |

Raw data (D:\MashedWT\RACE-LOAD-WALLS-PHYS-SRC-2_data): orig_00564c80.asm, orig_005646c0.asm, orig_00565260.asm (odis.py),
decomp.txt / decomp_port.json (decomp_pc.py), the g2s drafts (18.4% / 8.7%, not used), and the variant sources and match
listings. Nothing in this RESULT depends on them beyond what the committed files above show.

## Unfinished scope

New open row **RACE-LOAD-WALLS-PHYS-SRC-3** (MATCH): 0x005646c0 from 89.7% (outer-counter register, one store's schedule)
and 0x00565260 from 29.5% (block placement of the k == 0x3f path). Suggested tool row **EQUIV-CHKSTK-EVENT-EQ**: compare
tuple call events by value at equiv.py:2752, plus the partial-register normal form. Until that row lands, no function with
`__chkstk` can be EQUIV.
