# RACE-TICK-SRC-53DBA0-430250 (run 62, claude3, Opus 5.5 medium)

(1) 0x0053dba0: not matched, 84.0%; PROVISIONAL with in-situ ref1 replay IDENTICAL-FOR-N 600 of 600, 2 of 2, body executed 16 calls. (2) 0x00430250: 100% BYTE-IDENTICAL, relocheck OK, promotion TSV.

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

## (1) 0x0053dba0 FUN_0053dba0, 679 B, re/match/rwl03/0053dba0.c: 75.6% -> 84.0% rw9044, not matched 

- Extent: 0x0053dba0..0x0053de46 (ret `c3` at 0x0053de46, `90` padding from 0x0053de47, next function 0x0053de50). 679 B = Ghidra body.
- `match.py re/match/rwl03/0053dba0.c` at c27a60972: 84.0% (regs 84.9%, ops 92.9%), 219/225 ins, /O2 /Ob1 /G5, tc rw9044.
- Lever: nested allocation ifs give the original's exit topology (shared free block 0x0053de31 falling into the bare
  return tail 0x0053de3a; own inline tris-failure exit at 0x0053dc49).
- A second structure (scratch, not committed) reaches regs 86-88% / ops 97-98% but a lower exact score (75.6%): `top = 0`
  right after the FUN_0053d5a0 call, `if (root->type < 0) result = tree; else { loop; result = tree; }`, `else result = 0`
  on tree == NULL. It reproduces the loop entry `jmp 0x0053dd6d` and the per-path result stores 0x0053dd1a / 0x0053dd4c /
  0x0053de0c. Its residual is zero-register choice only: c2 here uses ecx (the map loop counter) as the zero for the
  compares at 0x0053dd0d / 0x0053dd1f / 0x0053dd2b / 0x0053dd48, where the original uses esi (`xor esi, esi` at 0x0053dd03).
- Remaining residual (both structures): the original keeps two zero registers at entry (esi: hints, compares, the
  +0x30 / +0x10 stores; ebx: `result = 0` at 0x0053dbb6 and `mov eax, ebx` at 0x0053de3c). Every source form tried gives one.
- Tried without gain: separate dummy u16 / int / pointer for the root index (75.1-78.7), result as a register variable,
  tree / root / out / m / node initialised to 0 and returned at the bare tail (const-propagated, 84.0 unchanged), casts
  on the 0 constants and the hints, goto-based exits (71.1-75.6), `top = 0` at 6 positions, 4 map-loop forms, 9 flag sets
  under rw9044 (best 84.0), match_permute.py 1859 compiles (n_early form, seed 62: no gain) and 2880 compiles (second
  structure, seed 63: 79.6).
- equiv.py (current source): NOT-PROVEN branch-condition, region ours +0x17a / orig 0x0053dd23 (numTris guard read after
  the FUN_0053d5a0 call).
- In-situ ref1 replay (rule 33): body blob `verify/match_20261203/prov/bodies_53dba0.json` (provlink OK, 672 B, built from
  c27a60972's source), arm `verify/match_20261203/prov/run_arm.py` (PROV-INSITU-REF1 recipe, own data folder
  D:/MashedWT/RACE-TICK-SRC-53DBA0-430250_data, root D:/MashedWT/PROV-INSITU-REF1_root). Results:
  - dba0_a1 (body) vs fresh controls dba0_c0, dba0_c1: IDENTICAL-FOR-N 600 of 600 (allowed blocks 12), menu 300 + race 300.
  - dba0_a2 (body) vs dba0_c0, dba0_c1: IDENTICAL-FOR-N 600 of 600.
  - control check dba0_c1 vs dba0_c0 (+ref1): 600 of 600.
  - install: 1 site, 0 failed, jmp_ok true (prov_install.json); body executed: calls_total 16 per run, calls_to_anchor 16,
    calls_before_warp 0 (prov.json): all 16 calls in the race load.
  - Against the old references ref1/ref2 both the body runs and control c0 differ at tick 0 in block 0x911c00 (page
    0x00911000) only; the controls show it too, so it is environment, not the body. Fresh controls are the compare base,
    as in the recent PROVISIONAL rows (0x004b42c0, 0x004228f0).
  - Evidence copied: verify/match_20261203/prov/{a1,a2,c0,c1}/ (meta.json, prov.json, prov_install.json),
    TICKS_SHA256.txt (sha256 of each ticks.bin), cmp_a1.json, cmp_a2.json.
  - Write-set leg: not run (not needed for PROVISIONAL; old run WRITESET_TABLE.tsv:152 says escapes, so no replay C4).
- PROVISIONAL.tsv: one new row 0x0053dba0 (status provisional), differing instructions listed (rule 40, below 90%).
- frida temp: 0 folders before, 4 new after the arms, 4 deleted. Prior evidence for the old 66.2% source:
  verify/provinsitu_ref1_20261121/VERDICTS.tsv:218 IDENTICAL-FOR-600, 16 calls.
