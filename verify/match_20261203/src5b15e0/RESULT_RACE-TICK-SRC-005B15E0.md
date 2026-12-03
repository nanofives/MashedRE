not met: 0x005b15e0 raised from 23.2% to 62.7% (regs 48.5%, ops 80.6%, 695/711 insns) under rw9044 /O2 /Ob1 /G5; not byte-identical (2348 B against 2417 B), relocheck BAD (code offsets), equiv.py NOT-PROVEN. Parked by L0's decision after the 60-minute register-plan push.

# RESULT RACE-TICK-SRC-005B15E0 (run 63, claude3, Opus 5.5 high, 2026-12-03)

state: parked. Source re/match/s27/005b15e0.c (sha256 7e054ced55cb3e42218c8e8824f1ec27c1a69ca5ae4563ef2b26c1d5b6f1d862, LF).
Branch orch/RACE-TICK-SRC-005B15E0 from 758210f95. Worktree D:\MashedWT\RACE-TICK-SRC-005B15E0, locked (rule 52), kept.
Row kind: match-only. No build, no arm, no frida harness, no object build. match.py / relocheck / equiv / equiv_dyn ran from the D:
worktree with MASHED_MATCH_MAIN = the main checkout (read-only). Session moved claude2 -> claude3 before any work (R50).

## Which +0x44 callback runs (closes the RACE-TICK-SRC-005AB710 register line)

verify/census_tick1_20261203/ticks1_300_set.tsv:758: 0x005b15e0 0 calls in tick 1, 32 calls between ticks (first after tick 2), other
threads 0. verify/census_20261116/census_T2-RACETICK-CENSUS.tsv:4946: 0x005b15e0 race-tick 34 calls. 0x005b2e70 has a census site
(sites.tsv:6139) and no row in either call table. So 0x005b15e0 is the callback on ref1; it gates the 300-tick compare, not tick 1.
The register line was closed on orch/RACE-TICK-SRC-005AB710 at b9ed04ed8 / bbc8f07af. 0x005b2e70 was dropped (L0).

## Progress (each step committed and pushed at once)

| step | change | score | sha |
|---|---|---|---|
| seed | Ghidra decompilation, flag tests as volatile byte reads, 0x20000 branch flipped | 23.2 | c7ff956b1 |
| permute (drive.py, 10 steps) | statement / declaration rewrites; step 10 = declaration order and types of the locals (removes our whole-function zero register in ebp, flag tests become memory tests as at 0x005b15fa) | 47.0 | 9cb30d117 |
| volatile flag word | every +0x188 read-modify-write as `*(volatile int *)` (the original reloads and stores per statement: two separate ORs at 0x005b1773..0x005b1797, where a plain int merges them into `or al, 0x44`), then permute from that basin | 58.4 | b95e65465 |
| hand | &0x10 block in the original order: `param_3 == 4` arm first (0x005b1746 `jne 0x5b1773`), flag ORs before FUN_005ab2f0 and the callback before FUN_005b1500 (undoes two permuter moves across calls) | 61.3 | e12a02a8d |
| hand | 0x400 test as a plain read (one load serves the 0x200 clear and the 0x400 test, 0x005b1bc4 / 0x005b1c1a); 0x80d / 0x80e tests on param_5[0x20] directly (no jump threading: shared pushes before the inner test, 0x005b17fb..0x005b1806) | 62.2 | 567cc0a8e |
| hand | ring-loop stores through param_5[0x52] with the 0x10 test arm first: 0x12 / 2 now held in ebx / ebp across the loop (0x005b1656 / 0x005b165b) | 62.7 | 1abf0ff83 |

Searches with no gain (variant files in D:\MashedWT\RACE-TICK-SRC-005B15E0_data\var, logs in this folder): declaration climb over all
moves and int/uint/unsigned/undefined4 swaps of the 10 locals (115 compiles, at 47.0 and again at 58.4); parameter types (5 forms);
volatile vs plain on each of the 6 dword flag tests (64 masks, best +0.2); constants 0x12 / 2 in named locals (c2 propagates them);
32 + 23 ring-loop expression forms; local copies of param_3 / param_5 first or last (6 forms); iVar9 initialised at entry or `register`;
drive.py / drive2.py / drive3.py / drive4.py permutes (drive*.log), the last two stalled after 4 reseeds; a final 1,683-compile permute
restricted to rewrites that cannot move statements across calls (no gain). Flag sweep (rw9044 and ddk, 10 flag sets): /O2 /Ob1 /G5 best.

## Residue at 62.7% (356 differing lines in match_show_final_62.7.txt)

1. **Register plan (the main class).** The original assigns: param_5 -> esi (0x005b15e7), param_3 -> ebp (`mov ebp,[esp+0x14]` at
   0x005b15e2, compared with 4 at 0x005b15eb, 0x005b173d, 0x005b17ce, 0x005b1873, 0x005b1954, 0x005b1af5, 0x005b1bcf, 0x005b1c32),
   iVar9 -> edi in every region (0x005b161b `mov edi,[edx+0x20]`, 0x005b186e `xor edi,edi`, 0x005b194d `xor edi,edi`, 0x005b1c35
   `mov edi,[eax+0x20]`), ebx for iVar3 and the region constants (0x005b1656 0x12, 0x005b194f `xor ebx,ebx`, 0x005b1a6d
   `mov ebx,[esi+0x124]`, 0x005b1c5a), ebp reused for 2 in the ring loop (0x005b165b, param_3 dead on that path) and 1 in the init
   loops (0x005b1e1f / 0x005b1e4f with ebx = 0). Ours: param_3 -> edi (`mov edi,[esp+0x1c]` at +0x8), iVar9 -> ebx or ebp by region.
   Every later scratch choice (eax/ecx/edx rotation) shifts with it. The structure matches: both compare param_3 with 4 eight times
   and push 5 / 6 at the same block kinds. No source lever tried moved param_3 off edi.
2. **Ring-entry addressing.** Ours scales the index as `lea eax,[eax+eax*4]; shl eax,2` and addresses `[eax+ecx+0x10]`; the original
   keeps `idx*5` and uses `[eax+ecx*4+0x10]`, reloading the index after the volatile byte test (0x005b1660..0x005b167f).
3. **Block layout.** LAB_005b16e4 (the 0x20000 test and the FUN_00550bc0 path) sits inline after the semaphore block in the original
   (0x005b16e4..0x005b170d) with the FUN_005b8130 / FUN_005b2190 tail last (0x005b1f37..0x005b1f50); ours places the label block after
   the 0x400 test.
4. Length 2348 B against 2417 B (695 against 711 instructions).

## Semantics

The permuter's statement moves can cross calls; two such moves were found and undone by hand (61.3 step). equiv.py on the final
source: `0x005b15e0 NOT-PROVEN branch-condition: region ours +0x572 / orig 0x005b1efb ...`. equiv_dyn (cross-check only, R49) gives
DIFFERS same=16 inc=6 diff=10 on the 62.2% source and the identical tally on the 23.2% seed (the differing events are the self-address
argument 0x005b15e0 and callee-saved register snapshots at the FUN_005ab2f0 / FUN_005b2190 calls). The source is therefore not
admitted and not listed in PROVISIONAL.tsv; no hooks.csv row was added (the function stays a named stop on the stack,
PortTop_AStop_005b15e0). [UNCERTAIN] that the original declared the +0x188 flag word volatile: it rests on the reload pattern
(register line added).

## Checks run

| check | result |
|---|---|
| match.py --bytes re/match/s27/005b15e0.c (rw9044) | 62.7% (regs 48.5%, ops 80.6%), 695/711 insns, 2348 B, 1967 differing unmasked bytes |
| relocheck.py | `0x005b15e0 BAD checked=29 unchecked=3` (call targets at differing offsets; expected below 100%) |
| equiv.py | NOT-PROVEN (above) |
| equiv_dyn.py --only 0x005b15e0 --runs 32 (62.2% and seed) | DIFFERS 16/6/10 on both (cross-check only) |

Not run: builds, object build, ddkobj, selftest, arms, replay. No frida harness, so no frida-<hash> folders from this row.

## Greps (rule 16 / L-189)

- re/orchestrator/UNCERTAIN_REGISTER.md at 758210f95: 0 hits for 005b15e0; the 005AB710 branch carries the closed callback line; this
  branch adds one line (volatile flag word).
- verify/provinsitu_ref1_20261121/t2_nonc4.tsv:379 `0x005b15e0 none 34 None unbound 0`; census lines above.
- hooks.csv / PROVISIONAL.tsv / ADMITTED.tsv at 758210f95: no 0x005b15e0 row.

## To resume

Start from re/match/s27/005b15e0.c at this branch's head. The lever not yet found is what makes c2 9044 give param_3 ebp and iVar9 edi;
items 2 and 3 above are likely to follow it. A probe function that reproduces "param_3 compared 8 times, iVar9 in 4 disjoint regions"
and toggles one source property at a time is the next step.
