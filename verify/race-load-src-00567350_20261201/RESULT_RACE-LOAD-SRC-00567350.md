not met: 0x00567350 raised from 8.2% to 83.2%, not 100%; equiv.py EQUIV (default mode); PROVISIONAL.tsv line replaced, no promotion TSV.

# RESULT RACE-LOAD-SRC-00567350 (run 59, WALLS lead, G1b split)

Row kind: match-only (no build, no gates, no game run, no Frida harness). Branch orch/RACE-LOAD-SRC-00567350, base
orch/integration 3451ff0e8. Worker cmx54gk0b1l3no31ct9us6lfe (claude3, then PFB after the 95% license switch). Two LIVING-PC
token-leak reboot pauses; HANDOFF.md in this folder records both.

## 1. Numbers

| | before | after |
|---|---|---|
| source | re/match/rwl06/00567350.c (Ghidra-shaped, no TOOLCHAIN line) | same path, rewritten, `// TOOLCHAIN rw9044`, `// FLAGS: /O2 /Ob1 /G5` |
| match.py (own toolchain) | 8.2% (regs 54.7, ops 62.1, 228/232), ddk | **83.2%** (regs 87.9, ops 94.8, 228/232), rw9044 |
| match.py --toolchain ddk | 8.2% | 78.4% |
| match.py --bytes | not identical | 635 B symbol, 616 differing unmasked bytes |
| equiv.py | NOT-PROVEN (branch-condition, PROVISIONAL.tsv before this row) | **`0x00567350	EQUIV	[ORDER,LAYOUT,VALUE-FLOW]`** |

equiv.py = the merged tool at the integration head (file last changed in d1a827e7d), default mode, no --relax-icall.
relocheck.py: not run (only required at 100%).

## 2. What the original does (capstone of MASHED.exe.unpatched, work/orig.txt)

q = n/4 (cdq/and 3/sar 2 at 0x0056735b..0x00567363, n = arg5). Seven sub-block sizes, each aligned separately with
(x+0xf)&~0xf: A = q*8 (0x0056736f), F = (q*2)*4 (0x0056737c), G = (q*2)*96 (0x00567379, 0x005673f8), E = m*4 (0x0056738c, m = arg6),
B = k*4 (0x00567398, k = arg7), D = (n/3)*64 (0x00567393..0x005673b4), C = q*16 (0x005673b1). total = C + 2D + 4C + 2A + B + 4E + 2F + G
(0x005673c9..0x00567410). Arena cur at arg1+8 aligned and stored to *arg4 (0x005673e2..0x00567402), then
cur = ALIGN16(cur + total) (0x0056740d..0x00567419). Fourteen sub-allocations `ptr = 0; if (off + size <= total) { ptr = *arg4 + off;
off += size; }` (signed jg, 0x0056741c..0x00567569) into arg3[0], [7], [10], [13], [4], [16], [1], [19], [28], [25], [34], [37] and
arg2[0], [3]; then 13 stride stores ALIGN16(q*2), ALIGN16(m), ALIGN16(k), ALIGN16(q), ALIGN16(n) (0x00567569..0x005675c6).
The new source writes exactly these terms; equiv.py proves it against the original.

## 3. Residual (the remaining 16.8%)

- The total: the original adds the C size five times as separate `add eax, ebx` (0x005673d0..0x005673d6). In the source, the
  C variable the allocations share is substituted into the sum and cl combines the leaves (lea x*2 / x*4).
- The m load at 0x00567357 (before the pushes) and the spill slots of A / q / B ([esp+0x10] / [esp+0x0c]-pushed / [esp+0x18])
  come out rotated.
- Levers found (rw9044): a one-statement sum is canonicalised regardless of term order; a size variable with 2+ uses stays a
  separate add; one shared variable for the four C allocations gives C ebx as in the original (0x0056755a); unsigned C sizes
  make the whole allocation chain identical (75.4%) but split C into two temps in the total.
- Searched without passing 83.2%: 5040 assignment orders x 2 arena placements, 5040 sum orders (int and unsigned C), 256
  compare/add sharing patterns for C/E/A/F, 128 unsigned group subsets, inline-function and macro forms, flag variants
  (/G6, without /Ob1, /Ox). Generators and candidates: work/ (gen7350.py, gen2.py, search.py, search2.py, best.c).

## 4. Tracker output

- re/match/PROVISIONAL.tsv: the single 0x00567350 line replaced in place (best 83.2, equiv EQUIV, status provisional, evidence
  this RESULT). `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` printed nothing.
- No re/promotions TSV (not 100%). No hooks.csv edit.
- ADMITTED.tsv: not written. EQUIV in default mode qualifies under L-126, but the admission record needs the caller scan
  (caller 0x0055f800) and the cross-check tally; filed as a follow-up row.
- No exe TU includes re/match/rwl06/00567350.c (grep of mashedmod), so no ddkobj unit changes: not run, not needed for this kind.
- The replay column now says this source was not replayed (the previous source was IDENTICAL-FOR-600).

## 5. Checks run

| check | result |
|---|---|
| match.py re/match/rwl06/00567350.c | 83.2% rw9044 |
| match.py --bytes | 616 / 635 B differ |
| match.py --toolchain ddk | 78.4% |
| equiv.py re/match/rwl06/00567350.c | EQUIV [ORDER,LAYOUT,VALUE-FLOW] |
| prov_drop.py (dry run) | 0x00567350 not listed |
| PROVISIONAL uniq -d on HEAD | empty |
| frida-<hash> folders | none created (no harness run) |

## 6. Unfinished scope (new open rows)

- MATCH-00567350-RESID: raise 83.2% -> 100% (C-sum leaves vs C register choice, prologue m load, A/q/B slots).
- EQUIV-ADMIT-00567350: ADMITTED.tsv record for the EQUIV verdict (caller scan of 0x0055f800, cross-check tally).
