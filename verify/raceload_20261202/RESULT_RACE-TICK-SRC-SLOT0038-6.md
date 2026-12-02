Met: 6 of 6 class-A +0x38 slot targets of 0x005f99c0 bound on the race-tick path (5 byte-matched, c4=match by the branch promotion TSV; 1 PROVISIONAL, class P4, ref1 replay IDENTICAL-FOR-N 600 of 600, 2 of 2). Race ticks completed: not measured by this row (no trap-1 arm here; L0 runs the scored arm on the merged head after drain 5).

# RESULT RACE-TICK-SRC-SLOT0038-6 (run 61, G1)

Branch `orch/RACE-TICK-SRC-SLOT0038-6`, stacked on `orch/RACE-TICK-SRC-00454A20` @ c5995b54c (rule 32). Byte-matched count 5,
replay-verified count 0 (the PROVISIONAL body is not C4).

Scope: the six class-A +0x38 slot targets of the slot table 0x005f99c0 called every tick (2725 calls) through 0x0045b9b0,
census `D:/MashedWT/RACE-TICK-SRC-00454A20_data/slot_table_classes.tsv` (RACE-TICK-SRC-00454A20). None had a Ghidra
function, a hooks.csv row or a source.

## 1. Ghidra (transient create)

`py -3.12 re/tools/decomp_pc.py 0x00455f50 0x00457b70 0x0045abb0 0x0045b300 0x00454b30 0x00453690 --create --callees
--callers --json` (pool slot Mashed_pool11, acquired and released by the tool; read-only clone, nothing persisted).
Raw output `D:/MashedWT/RACE-TICK-SRC-SLOT0038-6_data/decomp6.json`
(sha256 63297aceadc4fa9d784c668939ef4e1922d86d5747781df84eab10cd0c233c0f). Extents added to `re/console/pc_funcs.csv`:

| RVA | slot | size | callees |
|---|---|---|---|
| 0x00454b30 | 0x005f9b38 | 154 | 0x004770a0, 0x004c3b30, 0x004a2c48 (_ftol), 0x004b5750 |
| 0x00453690 | 0x005f9bb8 | 133 | 0x00474d60, 0x004e6680, 0x00489910 |
| 0x00455f50 | 0x005f9a38 | 119 | 0x0040e350, 0x00489c30 |
| 0x0045abb0 | 0x005f9ab8 | 101 | 0x00489910 |
| 0x0045b300 | 0x005f9af8 | 79 | (indirect only) |
| 0x00457b70 | 0x005f9a78 | 39 | 0x004770a0 |

Per-function mechanics with addresses are in each source's header comment.

## 2. Sources and match (XP DDK cl 13.00.9176 / c2 13.00.9178, /O2 /GS /Ob1, C)

| RVA | source | match.py --bytes | relocheck | object build (ddkobj) |
|---|---|---|---|---|
| 0x00454b30 | re/match/racepath/00454b30.c | 100.0%, 154 B BYTE-IDENTICAL | OK 12 / 1 unchecked (__ftol) | IDENTICAL |
| 0x00453690 | re/match/racepath/00453690.c | 100.0%, 133 B BYTE-IDENTICAL | OK 10 / 0 | IDENTICAL |
| 0x0045abb0 | re/match/racepath/0045abb0.c | 100.0%, 101 B BYTE-IDENTICAL | OK 7 / 0 | IDENTICAL |
| 0x0045b300 | re/match/racepath/0045b300.c | 100.0%, 79 B BYTE-IDENTICAL | OK 4 / 0 | IDENTICAL |
| 0x00457b70 | re/match/racepath/00457b70.c | 100.0%, 39 B BYTE-IDENTICAL | OK 4 / 0 | IDENTICAL |
| 0x00455f50 | re/match/racepath/00455f50.c | **86.4%** (115 B vs 119 B) | BAD (layout shift) | provisional: VS2022 body kept |

0x00457b70 was rewritten C++-clean (typed RsFn, `void *` callee) after the first VS2022 build refused the `code()` form
(C2197 / C2664); still BYTE-IDENTICAL, relocheck OK.

### 0x00455f50 residual
The original loads edi before esi (0x00455f5c / 0x00455f61) and pads the B-table test at 0x00455f80 with `lea esp,[esp]`
(0x00455f7c), the pad cl emits for a loop head; ours loads esi first and has no pad. Tried (none past 86.4%): init order
swap, decrement order swap, index loop i = 4..0 (75.0%), top-tested while, continue form, Ghidra int* form (61.7%),
do{}while(0) around either test, while(..){..break;}, decrement-before-test (81.8%), permuter 4 rounds / walk 60 (515
compiles, no gain). `equiv.py`: NOT-PROVEN indirect-call-esp-reset (the pad reads as an ESP restore).

## 3. ref1 replay of 0x00455f50 (PROV-INSITU, original MASHED.exe)

Body: `re/tools/prov/provlink.py --rvas 0x00455f50` -> `D:/MashedWT/RACE-TICK-SRC-SLOT0038-6_data/prov/prov_455f50.json`
(OK, 128 B, source re/match/racepath/00455f50.c). Root `D:\MashedWT\RACE-TICK-SRC-SLOT0038-6_root` (MASHED.exe b9977dab,
mashed_re_dev.asi 906f8601, d3d9.dll 47901951, gamesave.bin bd187881, mashed_image.bin 81cc7775: equal to the ref1 root).
Launcher `verify/raceload_20261202/slot00386/run_arm.py` (ref1 argv, test-slot outside, mashed_lock inside).

| arm | result |
|---|---|
| c1, c2 (no body) | rc 0, 600 ticks |
| p1 (body) vs c1/c2 and vs c2/c1 | IDENTICAL-FOR-N 600 of 600 (13 allowed blocks), menu 300 / race 300 |
| p2 (body) vs c1/c2 and vs c2/c1 | IDENTICAL-FOR-N 600 of 600 (13 allowed blocks) |
| install / executed | 1 site, 0 failed, jmp_ok; calls 0 before the anchor, 2725 total (p1 prov.json) |

Committed: `slot00386/replay_compare.txt`, `p1_prov.json`, `p2_prov.json`, `RAW_SHA256.txt` (arm logs and prov files on D:).
The allowed set is 13 blocks (c1 vs c2 differ there), where the 0x00563020 precedent had 0.
[UNCERTAIN] whether the FUN_0040e350() == 6 branch of 0x00455f50 ran in the replay window (calls > 0 is the rubric's
"executed"; the branch body is not counted separately). Line in re/orchestrator/UNCERTAIN_REGISTER.md.
Bound PROVISIONAL (class P4): PROVISIONAL.tsv one new row, `cut -f1 | sort | uniq -d` prints nothing; log/orch/DECISIONS.md
"auto, class P4" line.

## 4. Bind (generated with the tool only; rule 32 stack on c5995b54c, earlier restacks on b4eccb751 / 3e4b04e25 discarded)

| step | result |
|---|---|
| state | raceload roots.txt +6; rules.tsv `prov_bind 00455f50` |
| `plan --profile raceload` | 439 / 227 / 53 -> **445 / 227 / 54** (bind +6; new named stop 0x004b5750, C2, called by 0x00454b30 only when a record's +0x00 == 2) |
| `write` raceload | 8 files: the 6 wrappers, PortTop_RaceLoadStops.cpp (+0x004b5750), PortTop_BulkRefs.cpp |
| `samesrc` / `externs` | 13 pairs (existing) / 0 unguarded |
| `sync` | rsp +6, allowlist +0 |
| `bindings --profile raceload --rva <6>` (rule 14) | added 6, updated 0, no foreign row changed (6 diff lines) |
| `codeptr_image.py --write` | CP_IMG_FIX 149 -> **155**: 0x005f9a38, 0x005f9a78, 0x005f9ab8, 0x005f9af8, 0x005f9b38, 0x005f9bb8 trap -> bound |
| binder `selftest --applied` | **PASS** on the rebased head (raceload 445/227/54 IDENTICAL), `slot00386/binder_selftest_applied.txt` |

## 5. Builds and object check (tree of this branch; c5995b54c adds verify/ files only over e6b1724cf)

| check | result |
|---|---|
| mashed_lock status before builds / check | free |
| VS2022 build (`MASHED_NO_DEPLOY=1`) | Build OK, 0 errors; mashed_re.exe sha 784c50f4087b080b (copy D:/MashedWT/RACE-TICK-SRC-SLOT0038-6_data/mashed_re_vs.exe) |
| object build (`MASHED_DDKOBJ=1`) | Build OK, 0 errors; mashed_re_ddk.exe sha 60c963d604f89671 |
| `ddkobj.py check` | IDENTICAL **2597/2744**, DIFFERENT **93** (stack head c5995b54c: 2592/2739, 93): +5 IDENTICAL = the five matched units, none of this row's RVAs DIFFERENT, DIFFERENT count unchanged; 0x00455f50 keeps its VS2022 body (provisional by rule). `slot00386/ddkobj_check.txt` |
| match.py --bytes + relocheck | all six sources (section 2) |
| c4_reclass batch dry run | 5 PASS, 0 refused (`slot00386/c4_reclass_dry.txt`) |
| frida-<hash> folders | before 0, after 0, none deleted |
| PROVISIONAL uniq -d | prints nothing |
| publish dry build (exe_sources.rsp changed) | `verify/luaerr_20261202/publish_dry_build.py 61d2a4c86`: clean git archive, build.bat rc 0, mashed_re.exe present (log D:/MashedWT/RACE-TICK-SRC-SLOT0038-6_data/pubdry.log) |
| G-CTRL / B / 12x4 | not run (race-path bind row) |

The earlier VS2022 build of the 3e4b04e25 stack failed in 0x00454a20 / 0x00476880 (the stack worker's files); fixed by it in
e6b1724cf, reported to L0, not touched here.

## 6. Not done (listed, not implied)
- trap-1 arm on the object build of this stack: not run by this row (L0's scored arm after drain 5 shows whether a +0x38
  target is reached and whether the named stop 0x004b5750 fires).
- 0x004b5750 (C2, no source) stays a named stop.
- Promotions to C4 of the five matched RVAs: applied by the merge train from `re/promotions/RACE-TICK-SRC-SLOT0038-6.tsv`.
