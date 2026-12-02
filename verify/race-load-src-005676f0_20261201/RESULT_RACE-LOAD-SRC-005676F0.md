not met: 0x005676f0 4.0% -> 95.8%, not 100% (no promotion TSV); equiv.py NOT-PROVEN (and al,0xf0 vs and reg,0xfffffff0), PROVISIONAL line replaced

# RESULT RACE-LOAD-SRC-005676F0 (run 59, MATCH section, G1b)

**0x005676f0: 4.0% -> 95.8% (rw9044; 95.4% ddk), 454/454 instructions. Not 100%, so no promotion TSV. equiv.py NOT-PROVEN;
the PROVISIONAL.tsv row for 0x005676f0 is replaced with the new score and verdict line (status provisional).**

Row kind: match-only (no build, no gates, no game runs, no Frida). Branch `orch/RACE-LOAD-SRC-005676F0` on orch/integration
3451ff0e8. Worker cmx54gi6e1l2do31c0l1o0nop (claude3, then PFB after claude3 reached 95%), lead cmx54g7xx1kypo31crj8kcjtd.
The work paused once for the LIVING-PC reboot (HANDOFF.md in this folder) and resumed at 94.5%.

## 1. What the function does (from the disassembly, 0x005676f0..0x00567bf8)
cdecl, 8 args, no calls, no globals (relocheck: checked=0 unchecked=0). Mechanical description:
- Computes 10 block sizes from args 5..8, each `(x + 0xf) & ~0xf`: arg5*4, arg5*64, (arg5/4)*16, (arg5/3)*4, arg6*48,
  arg6*32, arg7*4, arg7*8, arg7*64, arg8*4 (0x005676f3..0x005677e2).
- total = sum of 32 such sizes (0x00567794..0x0056780e).
- `*(arg1+8) = align16(*(arg1+8)); *arg4 = that; *(arg1+8) = align16(*(arg1+8) + total)` (0x00567803..0x00567822).
- 31 carves: `p = 0; if (off + size <= total) { p = *arg4 + off; off += size; } store p` into the +0 word of 9 12-byte records
  of arg2 (0x0056782b..0x00567919) and 22 records of arg3 (0x00567968..0x00567b71), then stores counts (args 5..8,
  align16(arg5), arg5/3) and zeros into the other record words (0x00567919..0x00567965, 0x00567b71..0x00567bee).
  The record meaning is not established: no semantic names are claimed.

## 2. Source levers (each measured with match.py, ddk unless noted)
| step | change | score |
|---|---|---|
| 0 | raw g2s source (Ghidra drops the aligns, folds the sum) | 4.0 |
| 1 | aligned sizes, typed records, carve with one store after the join (`p_ = 0, n_ = off + sz; if (n_ <= total) {...}`) | 23.8 |
| 2 | total as a sum of **struct members** (`ts.f0 + ...`): c1/c2 fold scalars, `__inline` helpers and `+=` chains into multiplies (probes `work/probe1..6.c`), struct members stay a 32-term add chain like the original, with a 0x20 frame | 27.5 |
| 3 | declaration order of the size locals (random sweep, `work/sweep_decl.py`, 460 orders) | 92.5 |
| 4 | match_permute.py from 92.5 (round 1 move) | 94.5 |
| 5 | match_permute.py from 94.5 after the reboot (swap, move; round 3 no improvement after 3090 compiles) | 95.4 |
| 6 | `// TOOLCHAIN rw9044` (L-131, RenderWare rows) | 95.8 |

The sum order of the struct members is the reverse of the original's emission order (probe `work/probe3.c`: the emission of
a member chain is reversed). Commits: 788b0c1b2 (92.5), ac9bbb462 (94.5, handoff), this commit (95.8).

## 3. What is left
Prologue scheduling only: the original computes arg7*4 and arg8*4 in edx with `and edx, 0xfffffff0`
(0x005676fe..0x00567706, 0x0056777a..0x00567787); ours computes both in eax with `and al, 0xf0`. One register differs on the
`*(arg2+0x38) = arg6` store (orig ebx at 0x00567919, ours edi).

## 4. equiv.py (tool commit d1a827e7d, the merged one)
`0x005676f0 NOT-PROVEN branch-condition: region ours +0x0 / orig 0x005676f0` (full line: `equiv_final.txt`). The two
totals in the first compare contain the same 32 terms. They differ only in the term form of two of the sizes:
`ins32(x, and8(ext8(x,0),0xf0), 0)` (ours, from `and al, 0xf0`) against `and32(x, 0xfffffff0)` (orig) for x = arg 28*4 + 0xf
and x = arg 32*4 + 0xf. Replacing the low byte of x by (low byte & 0xf0) equals x & 0xfffffff0 for every x (the upper
24 bits are untouched in both forms), so the two totals are the same value. equiv.py has no rule that joins the two forms,
so the verdict stays NOT-PROVEN: no admission (an equiv verdict counts only on the merged equiv.py). New tool row
EQUIV-AND8-ALIGN-FORM (opened by this row) asks for that canonical-form rule. With it, the comparison would continue past
the first branch. Nothing past it is claimed.

## 5. PROVISIONAL.tsv
The existing 0x005676f0 row (raw source, 4.0, RACE-LOAD-WALLS-PHYS-CRT) is replaced, not appended: source unchanged path,
flags `/O2 /Ob1 /G5 (TOOLCHAIN rw9044)`, best_pct 95.8, NOT-PROVEN with the line above, status provisional. The replay column
keeps the old IDENTICAL-FOR-600 marked "on the previous raw g2s source, not re-run on this source": that replay verified the
old file, not this one. `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` prints nothing (also on the
working file before the commit).

## 6. Checks run
| check | result |
|---|---|
| `match.py re/match/rwl06/005676f0.c --bytes` (rw9044) | 95.8% (regs 95.8, ops 96.3), 454/454; not byte-identical |
| `match.py ... --toolchain ddk` | 95.4% |
| `relocheck.py re/match/rwl06/005676f0.c` | OK, checked=0 unchecked=0 (no relocations in the body) |
| `equiv.py re/match/rwl06/005676f0.c` (d1a827e7d) | NOT-PROVEN branch-condition (section 4) |
| PROVISIONAL duplicate-key check | empty |
| mashed_lock status before the permuter runs | free |
No build, no ddkobj check, no binder selftest, no game arm, no Frida (match-only row). Frida temp folders: none created by this
row (no harness run). No ddkobj unit is newly DIFFERENT from this row: it changes no binding and runs no object build. Whether the
object build substitutes this source is unchanged (it stays a provisional, non-100% unit).

## 7. Unfinished scope
- 100%: the prologue scheduling in section 3. Two permuter passes stopped at 95.4 / 95.8. Not attempted again (one attempt per row).
- The equiv canonical-form rule: tool row EQUIV-AND8-ALIGN-FORM.
- The replay of this new source (PROV-INSITU form) was not run.
- No promotion TSV (needs 100% + relocheck OK).

## 8. Files
- `re/match/rwl06/005676f0.c` (the source), `re/match/PROVISIONAL.tsv` (one line replaced).
- `verify/race-load-src-005676f0_20261201/equiv_final.txt`, `HANDOFF.md`, `work/` (helper scripts and compiler probes; they
  carry scratchpad paths and are kept as a record).
