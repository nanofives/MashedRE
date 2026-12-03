# RACE-TICK-SRC-53DBA0-430250 (run 62, claude3, Opus 5.5 medium)

Branch orch/RACE-TICK-SRC-53DBA0-430250 from orch/integration 94b2963a3. Match-only row; no binding (the stack worker binds).

## (2) 0x00430250 FUN_00430250, 53 B, re/match/s07/00430250.c: 71.4% -> 100% BYTE-IDENTICAL

- Extent: 0x00430250..0x00430284 (ret `c3` at 0x00430284, `90` padding from 0x00430285, next function 0x00430290). 53 B = Ghidra body.
- Checks run (MASHED_MATCH_MAIN = main checkout):
  - `match.py re/match/s07/00430250.c --bytes`: 100.0% (regs 100.0%, ops 100.0%), 21/21 ins, flags /O2 /GS /Ob1, tc ddk;
    53 B whole symbol, 0 differing unmasked bytes -> BYTE-IDENTICAL.
  - `relocheck.py re/match/s07/00430250.c`: `0x00430250 OK checked=2 unchecked=0`.
- Lever: explicit else arms, `if (param_2 == 0) return 0; else { ...; if (i == 0xd) return 0; else return &DAT_007f0cb0[i]; }`.
  Without them c2 9178 placed the shared `xor eax,eax; ret` at the end (71.4%). 13 other forms tried (goto into the
  early return, __inline lookup helpers returning pointer or index, result variable, `&&` loop condition, `>= 0xd`),
  all 71.4% or lower under ddk. rw9044 reached 87.0% at best (did not merge the two returns), not used.
- Promotion: re/promotions/RACE-TICK-SRC-53DBA0-430250.tsv (route match, no --apply).
