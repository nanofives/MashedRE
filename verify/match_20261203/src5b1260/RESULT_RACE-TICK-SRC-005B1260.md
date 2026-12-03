met: 0x005b1260 byte-identical under rw9044 /O2 /Ob1 /G5 (663 B, 0 differing unmasked bytes), relocheck OK (checked 19, unchecked 0); promotion TSV re/promotions/RACE-TICK-SRC-005B1260.tsv passes c4_reclass batch (dry run). Bind not done (stack worker).

# RESULT RACE-TICK-SRC-005B1260 (run 63, claude3, Opus 5.5 high, 2026-12-03)

state: done. Source final at 95d6c211b (re/match/s27/005b1260.c, sha256 be85c2218080c0c1c053af534e3732ef8d7bf571df37687528978d3bafe3de23).
Branch orch/RACE-TICK-SRC-005B1260, merged 1bd70d44b first (4573fd229). Worktree D:\MashedWT\RACE-TICK-SRC-005B1260, locked (rule 52).
No game run, no build, no slot, no frida run (match-only row). Next step belongs to the stack worker (orch/RACE-BIND-63).

Row kind: match-only. match.py / relocheck / equiv run from the D: worktree with MASHED_MATCH_MAIN = the main checkout
(read-only: it holds tools\vc6pp and original\MASHED.exe.unpatched; the orch-integration worktree has no tools\vc6pp).

## Steps (each committed and pushed)

| commit | change | rw9044 |
|---|---|---|
| e4ca896e2 (run 62) | head start | 86.1% |
| 82d200b6e | the three `param_1[0x62] |= imm` arms through a volatile lvalue | 99.5% (ops 100%) |
| 95d6c211b | the zero stores to param_1[0x55], [0x56], [0x54], [0x57], [0x5e], [0x53] through volatile lvalues | 100.0%, byte-identical |

## What closed it

1. Flags word (param_1[0x62], +0x188). The original loads it into the rotating scratch register and ors the full register:
   `mov ecx,[esi+0x188]; or ecx,1; mov [esi+0x188],ecx`, then `edx` with `or edx,2`, then `edx` with `or edx,0x10` in the case-1 arm
   (match.py --show, original column, after the `cmp [esi+0x144],ebx` and `cmp [esi+0x168],ebx` tests). A plain `|=` under c2 9044
   gives `mov eax,[m]; or al,imm; mov [m],eax` outside the scratch rotation (probe t1.c / t2.c: `|=`, `x = x | c`, bitfields, int
   vs uint, a copied pointer, a char* offset all give eax / or al; only a volatile lvalue gives `or ecx,1` / `or edx,2`). With the
   flags in the rotation, every later register (the lea for FUN_005aeea0's argument, the FUN_005b73b0 argument, the 0x10 arm) lines
   up: 99.5%.
2. The param_1[0x58] store (+0x160). The original loads param_2[10] into eax before the zero stores and stores it after
   `mov [esi+0x178],ebx`, before `mov [esi+0x14c],ebx`. A direct copy keeps load and store adjacent at every position in the block
   (placement sweep, 132 layouts, best 99.5%); a local puts the store in place but drops the load out of the scratch rotation
   (79.8%: every later scratch shifts by one). With the six zero stores before it written through volatile lvalues, c2 9044 sinks the
   non-volatile 0x160 store past that run and keeps the load in the rotation: 100%. All ten zero stores volatile gives 99.5% (the 0x160
   store then lands one place later than the original's), so the set is exactly these six.
   [UNCERTAIN] which declaration in the original source made these fields volatile (a volatile struct member, a volatile-qualified
   sub-struct): the byte match fixes the access qualifiers, not the declaration. Nothing depends on it (C4 by match certifies the bytes).

## Checks run

| check | result |
|---|---|
| match.py --bytes re/match/s27/005b1260.c (rw9044, /O2 /Ob1 /G5) | 100.0%, 208/208 ins, 663 B whole symbol, 0 differing unmasked bytes, BYTE-IDENTICAL |
| relocheck.py re/match/s27/005b1260.c | 0x005b1260 OK checked=19 unchecked=0 |
| equiv.py (final source) | EQUIV [BYTE-IDENTICAL] |
| equiv.py (99.5% source, 82d200b6e) | EQUIV [ORDER], mode frame, rules A6-paired-pop, A6-pinned-pop, jmp-threading (steps 778, terms 1425) |
| equiv_dyn.py --runs 32 (final) | SAME same=32 inc=0 diff=0, float same=64 inc=0 diff=0 (cross-check only, R49) |
| equiv_dyn.py --runs 32, default and --seeded (99.5% source) | SAME 32/0/0, float 64/0/0 both |
| c4_reclass.py batch --tsv re/promotions/RACE-TICK-SRC-005B1260.tsv (dry run, no --apply) | 1 pass, 0 refused: "0x005b1260 match PASS byte-identical 663 B, relocheck OK (19/0)" |
| C++ parse of the source (// LANG c++, c1xx) | compiles (?FUN_005b1260@@YAIPAIPAH@Z); the VS2022 exe build is the stack worker's |
| match_permute.py --rounds 3 --walk 60 on the 99.5% source | no improvement (618 compiles); not used |

Not run (match-only row): VS2022 build, object build, ddkobj check, binder selftest, any arm. No replay.

## Greps (rule 16 / L-189)

- re/orchestrator/UNCERTAIN_REGISTER.md: 0 hits for 005b1260 before this row; this row adds one line (the CRASH reading below).
- verify/provinsitu_ref1_20261121/VERDICTS.tsv: `0x005b1260 FUN_005b1260 C2 game audio 63.0 ... CRASH confirmed 2 of 2; rep_054328_007_1:
  read 0x53 at eip 0x53`. That crash ran the old 63.0% source, which stored the byte at FUN_005b1240 / FUN_005b1250 into param_2[0] /
  param_2[1] where the original stores the addresses (run 62 section below). A callback pointer of one byte value explains an eip of
  0x53 [UNCERTAIN: not re-run; test = the ref1 in-situ replay of the new source]. The new source stores the addresses
  (`mov dword ptr [edi], 0x5b1240` reloc-masked equal, relocheck OK).
- re/match/PROVISIONAL.tsv, re/match/ADMITTED.tsv: no row for 0x005b1260 (nothing to drop or replace).

## Hand-off to the stack (orch/RACE-BIND-63)

- 0x005b1260 is today the named stop `#define FUN_005b1260 PortTop_AStop_005b1260` (mashedmod/src/mashed_re/Match/PortTop_005b7750.cpp:14,
  stop body PortTop_AudioStops.cpp:46). The bind replaces it with re/match/s27/005b1260.c (TOOLCHAIN rw9044); its callees FUN_005ab090,
  FUN_005adfe0, FUN_005ae010, FUN_005ae0b0, FUN_005aea10, FUN_005aeea0, FUN_005b1500, FUN_005b73b0, FUN_005b8040 and the three
  address-taken FUN_005b1240 / FUN_005b1250 / FUN_005b15e0 need bodies or stops on the RFWAD path.
- Rule 20: the promotion TSV makes binder plans stale if it merges alone. It should merge with (or right before) the stack's
  regeneration, or the stack worker takes re/promotions/RACE-TICK-SRC-005B1260.tsv into its own commit.
- The volatile accesses change nothing on the object build (the DDK object is the original's bytes); under VS2022 they only forbid
  store merging.

---

## Run 62 (history, kept as written)

# RESULT RACE-TICK-SRC-005B1260 (run 62, claude3, Opus 5.5 medium, 2026-12-03)

**Not byte-matched: 0x005b1260 raised from 63.0% to 86.1% under rw9044 /O2 /Ob1 /G5 (ops 100%, 208/208 instructions). ddk 59.1%.
The old source also had a semantic defect, fixed here. Head start for run 63; no replay (match below 100%).**

Branch orch/RACE-TICK-SRC-005B1260 from 0daacf6e2, worktree D:\MashedWT\RACE-TICK-SRC-005B1260, match.py with MASHED_MATCH_MAIN = the
main checkout (read-only).

## Steps (each committed and pushed)

| commit | change | rw9044 | ddk |
|---|---|---|---|
| (start) | re/match/s27/005b1260.c as found | 63.0% | 63.0% |
| 2ce85b24e | `// TOOLCHAIN rw9044`; param_1[0x51] takes FUN_005aea10's result; FUN_005b1240 / FUN_005b1250 / FUN_005b15e0 and the strings at 0x00634288 / 0x00634280 as addresses; flag arms `!= 0` first; param_2[5] as switch | 79.3% (ops 100%) | 55.3% |
| 840b0963f | param_1[0x58] / param_1[0x5f] as direct copies from param_2 (no local) | 85.1% | 58.2% |
| 567e4d7bc | 0x58 copy first in the zero-store block, 0x5f copy last (sweep_pos.py over all 132 placements) | 86.1% | 59.1% |

## Semantic defect in the old source

The original stores the result of FUN_005aea10(param_1[0x58], 0x3080e) into param_1[0x51]: `call 0x5aea10; add esp,8; cmp eax,ebx;
mov dword ptr [esi+0x144], eax` (match.py --show, original column, before 0x005b13ae). The old source stored FUN_005b8040's result into
param_1[0x51] before that call and dropped FUN_005aea10's result. It also stored the byte at FUN_005b1240 / FUN_005b1250 into param_2[0] /
param_2[1] where the original stores the addresses (`mov dword ptr [edi], 0x5b1240`), and passed the dword at 0x00634288 / 0x00634280 to
the two compare calls where the original pushes the addresses. All are fixed in 2ce85b24e. Any earlier run of the old source on a
path through this function ran different code from the original.

## Residual at 86.1% (match.py --show)

- One store placed differently: the original stores param_1[0x58] (mov [esi+0x160], eax) after the 0x178 zero store; here directly
  after the load. Loading through a local instead puts the store in place but breaks the scratch-register phase (80.8%).
- The flag updates (|= 1, |= 2, |= 0x10): the original uses rotating scratch registers (ecx, edx, edx) with `or reg, imm`; here eax
  with `or al, imm` (2 bytes shorter each, so later jump offsets shift). `|=`, `1 | x`, casts and a pointer temporary do not change it.
- The 0x10 arm: the original loads the flags, stores 0x80d to param_1[0x20], then ors and stores; here the flags update comes first.
- Scratch registers at the FUN_005aeea0 / FUN_005b73b0 / FUN_005ab090 argument setups (lea / push in ecx / edx where the original
  uses eax / ecx / edx).
