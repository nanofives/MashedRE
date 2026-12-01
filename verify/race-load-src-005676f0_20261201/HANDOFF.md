# HANDOFF RACE-LOAD-SRC-005676F0 (reboot pause, 2026-12-01 ~17:35)

Worker session cmx54gi6e1l2do31c0l1o0nop (claude3), lead "Run59 WALLS lead" cmx54g7xx1kypo31crj8kcjtd. Row is `working` in the ledger.
Worktree `C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-005676F0`, branch `orch/RACE-LOAD-SRC-005676F0`
(base orch/integration 3451ff0e8). Kind match-only: no build, no gates, no game runs.

## State
- `re/match/rwl06/005676f0.c` raised from **4.0%** (raw g2s) to **94.5%** (454/454 ins, regs 94.3%, ops 95.4%), ddk /O2 /Ob1 /G5.
  rw9044 gave the same scores as ddk on every variant tried.
- Source shape that got there (each lever measured):
  1. Sizes are `ALIGN16(x) = (x + 0xf) & ~0xf` per block (the original's add 0xf / and ~0xf, 0x00567705..0x005677e2).
  2. The carve is `{ int p_ = 0, n_ = off + sz; if (n_ <= total) { p_ = *base + off; off = n_; } dst = p_; }`
     (one store after the join, 0x00567819..0x00567b71). 4.0 -> 23.8.
  3. The total is a sum of **struct members** (`ts.f0 + ... + ts.f25 + szq + szq + sz8x4 + sz8x4`): scalars,
     __inline helpers and `+=` chains are all folded into multiplies by c1/c2. Struct members are not, which gives the
     original's 32-term add chain (probes in `work/probe2.c`, `work/probe3.c`). The sum order is the reverse of the emission.
  4. Declaration order of the size locals steers register allocation (random sweep `work/sweep_decl.py`): 27.5 -> 92.5.
     Then `match_permute.py` round 1 (a move of two declarations): 94.5.
- Committed: 788b0c1b2 (92.5%) and the 94.5% file with this handoff (next commit on the branch).

## Remaining diff (94.5%)
Prologue scheduling only: the original loads p7 into edx and computes A7_4 / A8 with `and edx, 0xfffffff0`, ours uses eax
and `and al, 0xf0` for those two. Plus one register for the `s2->d[4].n = n6` store (orig ebx, ours edi).

## equiv.py (d1a827e7d, merged)
NOT-PROVEN branch-condition at the first compare (+0x0 / 0x005676f0). The two totals differ **only** in the canonical form of
the same alignment: `ins32(x, and8(ext8(x,0),0xf0), 0)` (from `and al,0xf0`) against `and32(x, 0xfffffff0)` (from
`and reg,0xfffffff0`), on A7_4 (arg 28*4) and A8 (arg 32*4). These are the same 32-bit value, but equiv.py has no rule
joining them. Either the source reaches 100% (then this goes away), or a tool row adds the rule (not this row: the
verdict counts only on the merged equiv.py).

## Next (after the reboot)
1. (done before the reboot) 94.5% file committed.
2. One more bounded permuter pass from 94.5%: `py -3.12 re/tools/match/match_permute.py re/match/rwl06/005676f0.c 0x005676f0
   --rounds 10 --walk 60 --jobs 8 --time 1500 --out-dir <scratch>` (run in the background, one attempt).
3. If 100%: `match.py --bytes`, `relocheck.py` (no relocations in this body), then `re/promotions/RACE-LOAD-SRC-005676F0.tsv`
   (header rva, route, evidence, result; `c4_reclass.py batch --tsv` dry run only; RULE 20: it does not merge alone).
   Else: `equiv.py` again, then replace the existing 0x005676f0 line in `re/match/PROVISIONAL.tsv` (one row per RVA) with the
   new best_pct and verdict line, and add the and8/and32 canonical-form gap to `re/orchestrator/UNCERTAIN_REGISTER.md` or a new
   tool row (`roadmap.ps1 add`).
4. RESULT at `verify/race-load-src-005676f0_20261201/RESULT_RACE-LOAD-SRC-005676F0.md`, commit, one line to the lead.
Helper scripts: `verify/race-load-src-005676f0_20261201/work/` (run76.py, gen_s2.py, sweep_decl.py, ourdis.py: side-by-side
disassembly against the original). Frida: none used. No game runs, no builds.
