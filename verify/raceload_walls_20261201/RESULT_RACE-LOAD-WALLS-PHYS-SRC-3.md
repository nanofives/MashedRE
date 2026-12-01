Not met: 0 of 2 walls byte-identical. 0x005646c0 rose from 89.7% to 99.7% (1289 to 16 differing bytes, one store's slot left) and stays provisional. 0x00565260 stays at 29.5%: a rewrite scored 28.9% and was not kept.

# RESULT RACE-LOAD-WALLS-PHYS-SRC-3 (run 58, 2026-12-01)

Row: match-only, the two RW-Physics walls RACE-LOAD-WALLS-PHYS-SRC-2 left provisional. No exe body was added. No bind state was
touched. porttop_bind.py was not run, no librw binding was added and equiv.py was not edited. Sources were worked from the original
disassembly (re/tools/match/odis.py, the PHYS-SRC-2 listings in D:\MashedWT\RACE-LOAD-WALLS-PHYS-SRC-2_data). The hand ports were not
read.

Branch `orch/RACE-LOAD-WALLS-PHYS-SRC-3`, worktree `.worktrees/RACE-LOAD-WALLS-PHYS-SRC-3`, created from
`orch/RACE-LOAD-WALLS-PHYS-SRC-2` @ cca92507e as briefed. **Stacked (RULE 12):** see "Base" below.

## Per wall

| rva | size | before | after | source | evidence |
|---|---|---|---|---|---|
| 0x005646c0 | 1465 | PROVISIONAL 89.7% (1289 differing bytes, 389/390 ins) | **PROVISIONAL 99.7%** (16 differing bytes, 390/390 ins), row replaced, not appended | re/match/rwps/005646c0.c | checks_src3.txt; relocheck BAD from the shifted offsets (below); equiv NOT-PROVEN at the __chkstk event (tool gap, unchanged) |
| 0x00565260 | 747 | PROVISIONAL 29.5% | **unchanged** (29.5%, source and row not edited) | re/match/rwps/00565260.c | checks_src3.txt |

Counted apart: **match C4: 0. Replay C4: 0.** ADMITTED: 0. PROVISIONAL: 2 (one row replaced, one row unchanged). No promotions TSV:
no wall reached 100%.

## 0x005646c0: what moved it (each lever measured with match.py on the source)

1. **Outer counter in EAX, plus the `mov ebp, eax` copy (0x005646f0..0x0056470a).** Two levers, both needed: `cur = boxes[sp]`
   written before `cell = stk[sp]`, with `cell` an `unsigned short` (was `unsigned int`).
   - cur-first alone: 87.5%. The copy appears (`mov ebp, edx`), but sp goes to EDX, the loop entry turns into a `jmp`, and the
     sp / node frame slots swap.
   - With cell as `unsigned short`: 99.5%. The cell load becomes `mov ax, [esp+eax*2+0x68]` + `and eax, 0xffff`, as at 0x00564701.
   - The 22 variants PHYS-SRC-2 listed did not move this residue, and none of them combined the two levers.
   - With cell as `unsigned int` or `int`, cur-first stays at 87.5% for every sp type.
2. **Reload order at the second visit exit (0x00564b2e).** The original reloads ECX (j, [esp+0x14]) before EDX (j2, [esp+0x10]).
   - The DDK reloads the two in reverse order of first occurrence in the source.
   - Naming j2 first while keeping `j = 0; j2 = -1;` in that order fixes it: the dead initializer `int j2 = -1;` gives 99.7%, as
     do a dead `j2 = 0;` at entry, `j2 = -1` after `stk[0] = 0` and `j2 = -1` after the cur copy.
   - Swapping the init order (`j2 = -1; j = 0;`) fixes the reloads but moves `xor ecx, ecx` (99.2%).
   - Swapping `j++; j2--;` swaps the slots (97.9%). Declaration order has no effect.
3. **Semantics unchanged.**
   - cell holds the same 16-bit value (stk is `unsigned short`).
   - `j2 = -1` is overwritten before any read.
   - The cur copy reads boxes and the cell load reads stk, two separate arrays.

**Residue (16 bytes, first at +0x1ca).** `mov dword ptr [esp+0x18], 0xff` (mask = 0xff) sits after
`fstp [esp+0x3c]; fld [esp+0x44]; fmul [0x5e5418]` in the original (0x00564898). In this build it comes before the fstp. Every
later instruction is identical: same size, shifted by 3 instructions. relocheck reports BAD only because of that shift (`+0x1dc
const __real@3ecccccc: ours cccccc3e vs orig@0x000000ff`). Variants that left it in the same slot (match.py, each 99.7% or lower):

| class | variants |
|---|---|
| source position of `mask = 0xff` | after each of the 12 blend statements, before the visit loop, after `sp--`, end of the previous iteration |
| aliasing | m through `B5641b0 *mp`, mask address-taken (`int *pm`), `*pm = 0xff`, `*(volatile int *)&mask = 0xff`, mask as `int[1]`, mask and m in one struct (both orders), cur copied with intrinsic memcpy |
| types / scope | mask unsigned int / long, mask or m (or both) block-scoped in the loop body or the j loop |
| if-forms | `if/else` 0xaa / 0xff, `?:`, negated, `mask &= 0xaa` on the first compare |
| constants | literals as `extern const float`, as MGLOBAL floats (operand order flips: `fld [g]; fmul [local]`, 83.6..94.6%), `(1.0f - 0.6f)`, local float variables, `0.4f` |
| blend shape | single-expression blends and float temps (81.5..81.8%), a helper function (not inlined at /Ob1, 76.2%) |
| toolchain / flags | ddk and rw9044 with /G5 /G6 /GB /Ox /Op /Oy-: /G5 (ddk or rw9044) is the only 89.7 / 99.7 family |

[UNCERTAIN] what places the store. The measured fact: the DDK scheduler puts it in the first FP stall slot after the third
fmul in every variant above, and the original does not. No variant changed that. Test for a later row: a source form that gives
the store a dependency on `fld [esp+0x44]` or `fstp [esp+0x3c]`.

PROVISIONAL.tsv verdict line, refreshed with the merged tool (1ed7ceb1a): `0x005646c0 NOT-PROVEN call-sequence: region ours +0x0 /
orig 0x005646c0: ('chkstk', 0x2ad8) | ('chkstk', 0x2ad8)` (equiv_005646c0_src3.txt). This is the equiv.py:2752 identity compare
that PHYS-SRC-2 reported (tool row EQUIV-CHKSTK-EVENT-EQ, owned by L0).

## 0x00565260: not moved (29.5% kept)

The source was not changed. I measured a rewrite and did not keep it (sources in D:\MashedWT\RACE-LOAD-WALLS-PHYS-SRC-3_data\x0.c,
x1.c, vars\K*.c, T*.c, L*.c, S1*.c). What it showed:

- **Search loops.** The original keeps the current node in a register next to pp:
  - pp = &next[n], with n = next[n] loaded through the full address, 0x005652f8..0x00565304;
  - f = *pp after the loop, 0x00565327.
  - The committed source walks through pp only. The node-variable form gives the original's loop shape, but the whole function
    still scores 24.7..28.9%.
- **k compare.** The original does `and eax, 0x3f; and eax, 0xffff; cmp eax, 0x3f; cmp ax, 0xffff` (0x00565292..0x005652a7).
  - `unsigned int k = (unsigned short)(w & 0x3f)` gives the 32-bit and 16-bit compares but drops the `and eax, 0xffff`.
  - An `unsigned short` k gives two 16-bit compares.
  - Neither reproduces all four instructions.
- **Block layout.** The DDK puts the k == 0x3f block after the epilogue in every form measured:
  - `||` and `&&` forms, both if/else orders, the negated condition;
  - switch with k as unsigned int, unsigned short or int;
  - the tail's `return` as `goto done` or as break plus a flag.
  - The original lays it out right after the compare (0x005652b1).
- **Frame slots differ.** In the original:
  - c spills to the id parameter slot [esp+0x20] (0x005652a1);
  - f spills to the p parameter slot [esp+0x1c] (0x0056540a);
  - head2 and the slot pointer go to the two locals [esp+0x10] / [esp+0x14] (0x005653a2, 0x005653b1).

## Checks run

| check | result |
|---|---|
| match.py --bytes re/match/rwps/005646c0.c | 99.7% (regs 99.7, ops 99.7), 390/390 ins, 1465 B, 16 differing bytes, first at +0x1ca (checks_src3.txt) |
| match.py --bytes re/match/rwps/00565260.c (unchanged) | 29.5%, 703 B, 618 differing bytes (checks_src3.txt) |
| relocheck.py, both | 0x005646c0 BAD checked=22 unchecked=1 (__chkstk), the one bad entry is the +0x1dc shift above; 0x00565260 OK 1/0 (checks_src3.txt) |
| equiv.py (merged 1ed7ceb1a) on 0x005646c0 | NOT-PROVEN, call-sequence at the __chkstk event (equiv_005646c0_src3.txt). 0x00565260 not re-run (source unchanged) |
| VS2022 `cl /c /TP /W3 /DMATCH_PORT` on 005646c0.c | rc 0, no warnings (vs2022_compile_src3.txt) |
| prov_drop.py (dry run) | KEEP 0x005646c0 and 0x00565260 (not-included, provisional); nothing of this row to drop |
| PROVISIONAL.tsv duplicate keys (`cut -f1 \| sort \| uniq -d`, working tree and `git show HEAD:...` after commit) | prints nothing |
| L-184 / L-189 grep, both RVAs: re/orchestrator/UNCERTAIN_REGISTER.md, verify/provinsitu_ref1_20261121/PROMOTIONS.tsv, every `*verdict*` file under verify/, re/, log/orch/ | 0 hits. No replay or crash evidence for either RVA |
| mashed_lock.py status | free. No build, ddkobj check, selftest or arm was run by this row |
| builds, ddkobj check, selftest, knob boot, G-CTRL / B / 12x4 | not run: match row, no exe TU includes these sources (prov_drop: not-included), so no ddkobj unit can turn DIFFERENT from this row |
| frida-<hash> folders in %LOCALAPPDATA%\Temp | 29 present, no harness run by this row, 0 deleted |
| disk | C: 103 GB free, D: 574 GB free |

Raw data (D:\MashedWT\RACE-LOAD-WALLS-PHYS-SRC-3_data): var.py (the variant runner) and its specs s1..s19 / t1..t4, every
variant source and match listing under vars\, base.txt (the 89.7% listing), v0_src2.c (PHYS-SRC-2's source), v1/v2 (99.5 / 99.7
steps), x0/x1 (the 0x00565260 rewrite), prov_drop.txt. Nothing in this RESULT depends on them beyond the committed files.

## Base

Stacked on `orch/RACE-LOAD-WALLS-PHYS-SRC-2` (cca92507e), which is itself stacked on PHYS-SRC (588e30ccd). At commit time
`git merge-base --is-ancestor` is false for both against orch/integration @ 9151b7651, so the branch carries the four PHYS-SRC / PHYS-SRC-2 commits under this row's commit and needs a rebase once they merge. This row ran no ddkobj check, selftest or arm, so nothing it reports depends on the
base.

## Unfinished scope

- New open row **RACE-LOAD-WALLS-PHYS-SRC-4** (MATCH):
  - 0x005646c0 from 99.7%: the mask-store slot at 0x00564898, the [UNCERTAIN] above.
  - 0x00565260 from 29.5%: block layout of the k == 0x3f path, the k compare's `and eax, 0xffff`, and the parameter-slot spills
    of c and f. Start from the node-variable search loops above.
- 0x005646c0 at 99.7% is a candidate for EQUIV once EQUIV-CHKSTK-EVENT-EQ lands. The only remaining difference is the place of one
  constant store with no reader in its block.
