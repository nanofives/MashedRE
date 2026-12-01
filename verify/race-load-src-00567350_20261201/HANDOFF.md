# RACE-LOAD-SRC-00567350 handoff (2026-12-01, paused for the LIVING-PC token-leak reboot)

Worker: session cmx54gk0b1l3no31ct9us6lfe (claude3, Opus 5.5 high). Lead: "Run59 WALLS lead" cmx54g7xx1kypo31crj8kcjtd.
Worktree: C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RACE-LOAD-SRC-00567350, branch orch/RACE-LOAD-SRC-00567350
(based on orch/integration 3451ff0e8). Ledger row set to working. Row kind match-only (no build, no gates, no harness run,
so no frida-<hash> folders were created by this row).

## State
- Baseline: re/match/rwl06/00567350.c = 8.2% (DDK default toolchain, no TOOLCHAIN line). Not yet modified.
- Toolchain: this function scores best under `// TOOLCHAIN rw9044` (neighbour 0x00568d20, same arena shape {.., .., cur at +8},
  went 100% under rw9044 in RACE-LOAD-WALLS-PHYS-CRT-2). Flags /O2 /Ob1 /G5.
- Original decoded (work/orig.txt, capstone of MASHED.exe.unpatched 0x00567350..0x005675cf): q = n/4 (n = arg5);
  terms A = ALIGN16(q*8), B = ALIGN16(k*4) (k = arg7), C = ALIGN16(q*16), D = ALIGN16(n/3*64), E = ALIGN16(m*4) (m = arg6),
  F = ALIGN16((q*2)*4), G = ALIGN16((q*2)*96); total = 5C + 2D + 2A + B + 4E + 2F + G; arena cur (arg1+8) aligned, *arg4 = cur,
  cur = ALIGN16(cur + total); then 14 sub-allocations "ptr = 0; if (off + s <= total) { ptr = *arg4 + off; off += s; } dst = ptr"
  in order G->p3[0], F->p3[7], F->p3[10], E->p3[13], E->p3[4], E->p3[16], E->p3[1], B->p3[19], A->p3[28], A->p3[25],
  C->p3[34], C->p3[37], C->p2[0], C->p2[3]; then 13 stride stores (ALIGN16(q*2), ALIGN16(m), ALIGN16(k), ALIGN16(q), ALIGN16(n)).
- Candidates in work/ (score with `py -3.12 work/mine.py work/<f>.c mine | head -1` from the worktree root):
  - v11.c 37.9%: one variable per allocation, separate ptr per alloc. **equiv.py (integration head) = EQUIV
    [ENC,LAYOUT,FRAME,VALUE-FLOW]** in default mode (the old 8.2% source was NOT-PROVEN).
  - v17.c 82.3% / v16c.c 81.9%: the four C allocations share one variable s_c0 -> callee-saved register rotation fixed
    (C=ebx, G=esi, E=edi as in the original), but the sum's C terms recombine (s_c1..s_c4 become single-use and are substituted).
  - v21.c / v23.c 37.9%: sum structure exactly like the original (C+2D lea, then C x4 separate adds, A x2, B, E x4, F x2, G)
    but registers rotated (C in esi, G edi, E ebx).
- Learned levers (rw9044 c2): a one-statement sum is canonicalised (order irrelevant); a size variable with 2+ uses stays a
  separate leaf (separate `add`), a single-use one is substituted and identical leaves combine (lea x*2 / x*4); callee-saved
  register choice follows the pre-CSE variable use counts (shared variable for the C allocs gave C=ebx). Declaration order
  does nothing; assignment order gfcbdae best. Separate ptr per alloc fixed the spill slots (ptr0 in arg1's slot, 0 in arg3's).

## Next
1. Combine: keep the sum's C leaves as distinct 2+-use variables (v21 shape) AND give the C temp the highest pre-CSE use count
   (v16c shape). Ideas not yet tried: C allocs compare with own var and add with shared var while the sum lists the own vars
   (v21 did cmp own + add s_c0 -> sum right, rotation wrong); try more uses on the shared s_c0, or E allocs splitting cmp/add
   vars to lower E's weight; search with work/search2.py + work/gen2.py (`py -3.12 work/search2.py gen2 build_c c`, set S/paths).
2. At 100%: match.py --bytes + relocheck.py, write re/match/rwl06/00567350.c with `// TOOLCHAIN rw9044`, PROVISIONAL.tsv drop
   rule check (prov_drop.py), re/promotions/RACE-LOAD-SRC-00567350.tsv (route match), c4_reclass.py batch --tsv dry run.
   Otherwise: commit the best source, equiv.py on it, replace the 0x00567350 PROVISIONAL.tsv line (one row per RVA) with the
   new verdict line (EQUIV -> per L-126 this is an admission candidate: ADMITTED.tsv needs the caller scan; caller 0x0055f800).
3. RESULT at verify/race-load-src-00567350_20261201/RESULT_RACE-LOAD-SRC-00567350.md, commit, one line to the lead.
