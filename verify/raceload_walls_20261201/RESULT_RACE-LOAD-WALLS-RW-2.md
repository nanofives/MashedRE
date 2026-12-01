# RESULT RACE-LOAD-WALLS-RW-2 (run 58, 2026-12-01)

**Not met: 0 of the 4 walls moved to C4 or to an admission, and 0 of the 2 replays ran. The one stop that moved:
0x0053dba0 went from 66.2% to 74.2% (typed C, not bindable). The replay of 0x0045de80 / 0x00489dc0 is BLOCKED because
the desktop was locked all session (LogonUI running; D3D9 CreateDevice fails, the same D3D9-NOTAVAIL the merge train's
render precheck logged at 08:34). The bodies, the root and the driver are staged so the replay can run as soon as
someone unlocks the desktop. Unfinished scope is filed as RACE-LOAD-WALLS-RW-3.**

Worker: claude3, Opus 5.5 high (moved from claude2 for Ghidra MCP). Branch `orch/RACE-LOAD-WALLS-RW-2` from
`orch/RACE-LOAD-WALLS-RW` @ 13f42d38e. Row kind: match / equiv, match-only (no exe TU includes any changed source).

## Counts (Decision B: measured)

| item | before | after |
|---|---|---|
| replay-C4 (`c4=frida-replay`) | 0 | **0** (no replay ran) |
| match C4 (`c4=match`) | 0 | **0** |
| ADMITTED | 0 | 0 |
| walls of this row closed | 0 of 4 | **0 of 4** |
| 0x0053dba0 match score | 66.2% (ddk, raw g2s) | **74.2%** (rw9044 and ddk, typed C) |
| 0x0053dea0 / 0x00420290 / 0x0053d2b0 | 76.6 / 86.7 / 55.0 | unchanged |

No `re/promotions/RACE-LOAD-WALLS-RW-2.tsv`: nothing reached a promotion leg.

## (1) Replay of the two fixed PROVISIONAL bodies: BLOCKED

| rva | source replayed (RULE 13) | link | verdict |
|---|---|---|---|
| 0x0045de80 | `13f42d38e:re/match/s10/0045de80.c` (sha256 `ec0d4896...9f19a37`) | provlink OK, 224 B, 43.0% | **not run** |
| 0x00489dc0 | `13f42d38e:re/match/s14/00489dc0.c` (sha256 `5476f29c...c59074d5`) | provlink OK, 576 B, 39.5% | **not run** |

VERDICTS lines that stand (verify/provinsitu_ref1_20261121/VERDICTS.tsv, against the bodies before the RW fixes):
`0x0045de80 ... b2_035802_049_1 ... DIVERGED@300 confirmed 2 of 2; tick 300 race blocks 0x68d400..0x68e800` and
`0x00489dc0 ... b3_060610_102_1 ... CRASH confirmed 2 of 2; rep_080743_022_1: read 0x4 at eip 0x4`. No new VERDICTS line.

What ran:
- Harness: `verify/raceload_walls_20261201/replay_rw2/` = the REPLAY-FALLBACK-8 scripts (`mkbodies.py`, `run_arm.py`,
  `driver.py`) with this row's data folder, root and label. They were copied unchanged except for the paths. The ref1 argv
  is unchanged. `SOURCES.tsv` names the two sources at 13f42d38e. `mkbodies.py` linked both with provlink and wrote
  `SOURCES_SHA256.txt`.
- Root `D:\MashedWT\RACE-LOAD-WALLS-RW-2_root`: `mashedwt_cleanup.py prep` of `original\`, plus
  `original\mashed_image.bin` from `extract_image.py` (sha256 `81CC7775...F6D4F871DEA9AFCD8`, RULE 15). MASHED.exe
  `b9977dab`, gamesave.bin `bd187881`, d3d9.dll `47901951` and mashed_re_dev.asi `906f8601` all equal the ref1 root
  (PROV-INSITU-REF1_root).
- The `c0` control arm exited at boot with rc 0xFFFFFFFF, 4 times between 08:30 and 08:32 (one census arm included).
  A plain boot of MASHED.exe with no Frida, run under the lock, exited the same way 5 times (0.5 to 3.5 s), through
  08:50.
  - Cause: the workstation is locked. `LogonUI` is running and session 1 is the console session.
  - The merge train's render precheck at 08:34 saw the same machine state: `D3DERR hr=0x8876086C (D3D9-NOTAVAIL):
    display locked/asleep` (D:/MashedWT/mtrain_data/20261201_082448/merge_train.log).
  - Another worker's c0 at 08:00 on an identical root booted (FIX-0055F800-CRASH_data/c0.log), so the root and the
    tooling are not the cause.
- Each arm ran under `test-slot` with `mashed_lock.py run` inside. `mashed_lock.py status` was printed before each arm:
  free every time, plus one PRIORITY-HOLD (merge-train-probe, 08:34) that the lock waited out. No body ran, so there is
  no install check and no write-set leg.
- To run it: `test-slot bash -c 'py -3.12 verify/raceload_walls_20261201/replay_rw2/driver.py c0 && ... census &&
  ... verdict'` (timeout 7200000), with the sandbox off and the desktop unlocked.
- Tool note: `prov_compare.py` crashes with `KeyError: 'allowed_blocks'` when a run ends with no ticks (rc 6,
  ckpts 1). It should print a verdict instead of crashing.

## (2) Walls

| rva | calls_to_anchor | before | after | what was tried (all compiles under match.py, `MSYS_NO_PATHCONV=1`) |
|---|---|---|---|---|
| 0x0053dea0 | 672 | 76.6% rw9044 | **76.6%, untouched** | `match_permute.py` 2834 compiles (rounds + 400-step walk, seed 58), no gain. 42 declaration moves: each local to the front or the back, and `bestAxis` at every position. All 42 scored 76.6. The frame slot order (bestAxis at orig +0x38 against ours +0x10, two adjacent slot pairs swapped) does not follow declaration order under this compiler. |
| 0x0053dba0 | 66 | 66.2% ddk (raw g2s) | **74.2% rw9044 and ddk, new typed source committed** | see below; equiv.py NOT-PROVEN branch-condition at 0x0053dd23 |
| 0x00420290 | 4 | 86.7% ddk | **86.7%, untouched** | 8 inline-function clamp forms (`static __inline` with return, lo/hi params, pointer form, do/while(0)): 71.1 to 77.8. 5 goto/loop forms with the 100-clamp after the return: 84.4 to 86.7 (g1 gets the jnp/fcom order but c2 pulls the 100 block back inline as jp + jmp). 48 sequential-if orders and compare spellings: max 86.7. |
| 0x0053d2b0 | 3 | 55.0% rw9044 | **55.0%, untouched** | 5-parameter RW plugin-callback signature (adds `size`), no obj copy, slot macro, void* obj: 53.2 to 55.0. All 120 orders of the 5 local declarations scored 53.2 (no effect). Call result through a temp: 53.2 to 57.7 (57.7 drops 5 instructions). `match_permute.py` 1370 compiles: 55.9 (not kept: a swap at the same register-allocation level). The original keeps obj in ebp and recomputes obj+offset after each call (0x0053d362, 0x0053d3b2). c2 here hoists obj+offset into esi before the call. |

### 0x0053dba0 (re/match/rwl03/0053dba0.c, commit 36fb219b6)

The raw g2s body was rewritten as typed C, using the 0x3c-byte build-param record of 0x0053dea0:

| field | offset |
|---|---|
| verts | +4 |
| tris | +8 |
| triangle base | +0xc |
| depth | +0x10 |
| bbox (FUN_004c1800 / FUN_004c1840) | +0x14 |
| numTris | +0x2c |
| firstTri | +0x30 |
| sorted | +0x38 |

The other types:
- **Output node:** 16 bytes, written as two 8-byte halves {type, leaf count, index, split value}. The left half
  stores type | 1 at +0 (0x0053dd80). The right half stores type at +8 (0x0053dd78).
- **Traversal stack:** 33 {dst, node} pairs at frame +0x20 (0x0053dd61).

Score steps:

| step | score |
|---|---|
| typed body, first form | 45.8 |
| `numNodes = FUN_0053e7f0(root)` as its own statement (the original makes this call before any FUN_0053d5a0 argument, 0x0053dcef) | 49.3 |
| int nodeIndex | 71.6 |
| permuter | 72.4 |
| `- 1` folded into the numNodes statement | 72.9 |
| separate u16 dummy for the root index store | 73.8 |
| firstTri (+0x30) zeroed, not numSorted | **74.2** |

Tried without gain:

| variant | score |
|---|---|
| early returns per allocation | 60.9 |
| explicit `result = 0` on tree == NULL | 70.7, regs 76.0 |
| while / for loop forms | 72.4 / 59.1 |
| int dummy | 73.3 |
| map as copy, ternary, noMap flag, `!map` | 74.2 |
| permuter on the 74.2 form (2058 compiles) | no gain |

Residual:
- The original keeps two zero registers: ebx = result (0x0053dbb4) and esi = constant 0 (0x0053dd03). c2 here uses one.
- The tris-alloc failure has its own epilogue (0x0053dc49).
- map lives in ebp, loaded before the 0x0053e7f0 call (0x0053dcdc).
- The loop is entered by a jmp into its body (0x0053dd6d).

equiv.py (tool commit 1ed7ceb1a, unchanged on this branch) gives `NOT-PROVEN branch-condition: region ours +0x168 /
orig 0x0053dd23`: ours reloads map from its argument slot after the 0x0053d5a0 call. Not admitted, and there is no
PROVISIONAL row for 0x0053dba0.

## Checks run

- `match.py` on every variant: scores in the tables. Final `re/match/rwl03/0053dba0.c`: 74.2% (regs 76.9%, 206/225),
  under both rw9044 and ddk.
- VS2022 C++ compile (`cl 19.44 /TP /O2`) of the new source in the binder TU form (`#define MATCH_PORT 1` +
  `extern "C" { #include }`): rc 0, 0 errors.
- `equiv.py` on the new 0x0053dba0 source: NOT-PROVEN (line above).
- No exe TU, `exe_sources.rsp` or ddkobj list includes any of the four sources (`grep` of `mashedmod/src` and
  `re/tools/ddkobj`). So there is no build, ddkobj check, knob boot, selftest or `porttop_bind.py` (rules 1, 14). Head
  numbers stand (IDENTICAL 2473/2584, DIFFERENT 85), and no unit is newly DIFFERENT.
- `re/match/PROVISIONAL.tsv` was not changed. `git show HEAD:re/match/PROVISIONAL.tsv | cut -f1 | sort | uniq -d` printed
  nothing. `prov_drop.py`: not applicable (no source became byte-identical).
- `re/tools/bind/state` was not touched.
- Frida temp: 2 frida-<hash> folders before the first arm, 6 after the last. The 4 new ones (created 08:30 to 08:32,
  one per detorig launch) were deleted, and only those.
- G-CTRL / B: not run (match/replay row).
- UNCERTAIN_REGISTER / VERDICTS greps: no decision question was raised, so none was needed. The VERDICTS lines for the
  two replay bodies are quoted above.

## Base

Run at the end of the row: `orch/integration` does not contain 13f42d38e (`git merge-base --is-ancestor` exit 1), so
this branch is stacked on `orch/RACE-LOAD-WALLS-RW`. RULE 12: it counts only after a rebase onto the merged head. It
binds nothing, so there is no stacked ddkobj, selftest or arm result to re-run. The commit to take is 36fb219b6 plus
the RESULT commit.

## Unfinished scope (new row RACE-LOAD-WALLS-RW-3, open)

1. Replay 0x0045de80 / 0x00489dc0 once the desktop is unlocked (staged as above). A replay-C4 promotion then needs
   IDENTICAL-FOR-600, the install check, the body executed, no STUB and the write-set leg (`driver.py ws`).
2. Match or equiv 0x0053dea0, 0x0053dba0, 0x00420290 and 0x0053d2b0, residues as listed.

## Raw data (not committed), `D:\MashedWT\RACE-LOAD-WALLS-RW-2_data\`

| file | sha256 |
|---|---|
| bodies_rw2.json | c66212980120174c3b605d673aba2f442c88284f7de4ca1ad5ae435c2a609366 |
| c0.log | 4c649e9c973366b0cb4a3aa492cefac49220595638a8dfb5d54c6c533081585c |
| census.log | 5f78e29e061ad99e5cd9d561976a689d86159daf09e13aff8b7f524bfc0f29ba |
| D:/MashedWT/rw2_replay1.log | 1708f20f45502915bd430445f573026f381d06ffaf6a8f1594fbd249864355a1 |
| v_d2b0_perm.out (120 declaration orders) | e54c43d17a5abb688fd81fd277af4becfbd7fac76681ad27959b779e657c271b |
| v_dea0a.out (42 declaration moves) | 35d7a03b3e1777df7619e9a8f661fbd7a7c855f6f06bb0034a863f293b4d3218 |
| perm_dba0_t3.log | 5d39acc8913d75e126cc1e82b1abd2a8ae304fa43517f97002aec5725bac80fd |
| perm_dba0_fds.log | 11cbbf7f0c734046b4362bf4050e89f85061cb00736a1f9916e6211338774ada |
| perm_dea0.log | 657629340b309520f24196dcefdca1af86c6aeecd5cb1ea7be117ea4eeffe788 |
| perm_53d2b0.log | 0f7f99bdcaddb2bf0aacf527d73a09f92ad01c7b097b7745be7eb760dba28551 |
| perm_53dba0.log | a4f204ed253b0c1faa1cd76feeb0e5c4212d0adddc437877b91c3721e97395b8 |

The variant sources are in `v\`, the typed drafts in `t1_rw.c` .. `t7_rw.c` / `f_*.c`. None is cited as evidence for a
promotion.
