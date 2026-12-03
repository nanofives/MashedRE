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
