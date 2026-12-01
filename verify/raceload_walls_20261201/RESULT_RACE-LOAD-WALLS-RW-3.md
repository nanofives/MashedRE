# RESULT RACE-LOAD-WALLS-RW-3 (run 58, 2026-12-01)

**Partly met: 1 of 2 replays reaches C4 by the replay route, and 0 of 4 walls reach C4 or an admission.**
- **0x0045de80:** every L-128 leg holds, so it is promoted as `c4=frida-replay`.
- **0x00489dc0:** now replays clean (the crash is gone), but its 2067 heap stores escape the write-set leg, so it is not C4.
- **Two walls moved without closing:** 0x0053dea0 from 76.6% to 88.8%, and 0x0053dba0 from 74.2% to 75.6%. Neither is 100%.
- **Two walls untouched:** 0x00420290 stays at 86.7% and 0x0053d2b0 at 55.0%.

Worker: claude3, Opus 5.5 high (moved from claude2 for Ghidra MCP; no Ghidra call was needed in the end). Branch
`orch/RACE-LOAD-WALLS-RW-3` from `orch/RACE-LOAD-WALLS-RW-2` @ 40aede458. Row kind: match / equiv with replay. Nothing is
bound: no exe TU, `exe_sources.rsp` or ddkobj list includes any changed source. RULE 12 base note at the end.

## Counts (Decision B: measured)

| item | before | after |
|---|---|---|
| replay-C4 (`c4=frida-replay`) | 0 | **1** (0x0045de80, `re/promotions/RACE-LOAD-WALLS-RW-3.tsv`) |
| match C4 (`c4=match` / `c4=libid`) | 0 | **0** |
| ADMITTED | 0 | 0 |
| walls of this row closed | 0 of 4 | **0 of 4** |
| 0x0053dea0 (calls_to_anchor 672) | 76.6% rw9044 | **88.8%** (regs 93.5%) |
| 0x0053dba0 (66) | 74.2% | **75.6%** |
| 0x00420290 (4) | 86.7% | 86.7%, untouched |
| 0x0053d2b0 (3) | 55.0% | 55.0%, untouched |

## (1) Replay of 0x0045de80 / 0x00489dc0

Harness: `verify/raceload_walls_20261201/replay_rw3/`, a copy of RW-2's `replay_rw2/` that changes only the data folder
(`D:/MashedWT/RACE-LOAD-WALLS-RW-3_data`) and the lock label. The ref1 recipe and argv are unchanged. The root
`D:\MashedWT\RACE-LOAD-WALLS-RW-2_root` is reused as-is: original\ plus `original\mashed_image.bin`, written 2026-12-01
08:30 (RULE 15). Its MASHED.exe is `b9977dab`, mashed_re_dev.asi `906f8601` and d3d9.dll `47901951`, each equal to
ref1's. The bodies were linked by `mkbodies.py` from `13f42d38e`. `SOURCES_SHA256.txt` gives
`ec0d4896...9f19a37` for `re/match/s10/0045de80.c` and `5476f29c...c59074d5` for `re/match/s14/00489dc0.c`. Both files
are unchanged between 13f42d38e and this branch (`git diff 13f42d38e HEAD` is empty), which satisfies RULE 13. The
desktop was unlocked (no LogonUI process) and every arm ran on the D3D9 device.

Arms (each under `test-slot`, with `mashed_lock.py run` inside and `mashed_lock.py status` logged in `lockstatus.log`):

| arm | body | rc / ticks | vs c0 / c1 (same boot class) | vs ref1 / ref2 |
|---|---|---|---|---|
| c0 | none | 0 / 600 | (reference) | DIVERGED at tick 0, blocks 0x773400, 0x911c00 |
| c1 | none | 0 / 600 | IDENTICAL-FOR-N 600 of 600 against c0 | not scored |
| census | both, counting | 0 / 600 | (counting only) | 2 bodies executed, install 2 sites, 0 failed |
| rw2_121209_001_1 | 0x0045de80 | 0 / 600 | **IDENTICAL-FOR-N 600 of 600** (menu 300, race 300); also 600 of 600 against c0 alone with 0 allowed blocks | DIVERGED 0 / 600 (prov_bisect, boot class) |
| rw2_121209_002_1 | 0x00489dc0 | 0 / 600 | **IDENTICAL-FOR-N 600 of 600**; also 600 of 600 against c0 alone with 0 allowed blocks | DIVERGED 0 / 600 (boot class) |
| ws_0045de80 | 0x0045de80, --prov-wlog 10 | 0 / 600 | IDENTICAL-FOR-N 600 of 600 | |
| ws_00489dc0 | 0x00489dc0, --prov-wlog 10 | 0 / 600 | IDENTICAL-FOR-N 600 of 600 | |

**Why c0 / c1 and not ref1:**
- Every run of this session, the control included, has boot class `{0x7f1030: 13419e9b, 0x773d60: 76bfe8c0}`.
  `0x00773d60` is the kernel32 pointer, which changes per machine boot.
- `re/frida/prov_compare.py:230-236` (BOOT-CLASS, RO-MENU-REPLAY / RO-BOOT-BLOCK-MASK) says a run whose class differs from
  its reference "is re-run or scored against a same-class reference". c0 / c1 is that pair: two fresh no-body runs of the
  same recipe on the same root.
- FIX-0055F800-CRASH (this run) scored the same way and recorded the same 0x911c00 / boot-class gap.
- `cmp_*_c0c1.json` record `boot_class_match: true` for every body run.

**Note on the RW-2 / VERDICTS lines:** the prov_bisect `verdict` step still writes DIVERGED 0 / 600 for both bodies
(`rw2_state.jsonl`), because it scores against ref1 / ref2. Those two lines are boot-class mismatches, not body evidence.
No VERDICTS.tsv line was changed.

### 0x0045de80: c4=frida-replay (L-128 legs)

```
install-check: ok (prov_install.json jmp_ok true at 0x0045de80, site e9 7b 21 d8 03, 224 B body, run rw2_121209_001_1; ws_0045de80 too)
body-executed: yes (census calls_total 1, calls_race 1; prov rows 1 executed 1 in rw2_121209_001_1 and ws_0045de80)
no STUB: no STUBS.md row names 0x0045de80 (grep: 0 hits); the source has no STUB marker
write-set: covered. ws_0045de80 (1 call stepped, 3057 steps, 1491 stores): frame 1, image 1446 (all in block 0x60cc00,
  image_masked 0, block not in the 10 allowed blocks), caller-stack 44 at entry esp +0x8 (the body's own second
  parameter slot), other 0, blob 0, undecoded 0 (WRITESET_rw2.tsv). The +0x8 stores count as frame under L-180 (b):
  caller scan PASS (CALLERSCAN_0045de80.json): 1 direct site, 0x00462d87 in FUN_00462950, slot released by
  `add esp, 8` at 0x00462d8c; 0 address references; no POPREAD. The stepped run itself replays IDENTICAL-FOR-N 600.
IDENTICAL-FOR-N: re/frida/prov_compare.py, run rw2_121209_001_1 against the same-boot-class pair c0 / c1 of the ref1
  recipe (verify/ro_20261116/REFERENCE_RO-REF-NAME.json argv), N = 600 of 600, body live, no stepping
  (cmp_rw2_121209_001_1_c0c1.json)
source: 13f42d38e:re/match/s10/0045de80.c, sha256 ec0d4896de0b1f0721a62fc7fa4d10fcef622aab62a382936fb7807ba9f19a37
```

Promotion: `re/promotions/RACE-LOAD-WALLS-RW-3.tsv`, one row, `0x0045de80 frida-replay`. `c4_reclass.py batch --tsv` dry run:
see "Checks". It is not byte-matched (43.0%, equiv NOT-PROVEN), and its PROVISIONAL row stays (L-128). The row was
replaced in place: `replay_after_fix` now holds the verdict above, and the evidence points to this RESULT.

### 0x00489dc0: replay clean, write-set leg not met

- The RW fix (one 8-byte `{pointer, stride}` struct for FUN_00535700) removes the crash. The old VERDICTS line was CRASH
  2 of 2, read 0x4 at eip 0x4. Install was ok (jmp_ok true, 576 B), and the body executed once in the race.
- The replay is IDENTICAL-FOR-N 600 of 600 against c0 / c1.
- Write-set (`ws_00489dc0`, 1 call, 6262 steps, 2583 stores):
  - frame 512;
  - image 4: 0x007067b8, 0x007067dc, 0x007067ec, 0x007067fc, block 0x706400;
  - **other (heap) 2067**, e.g. 0x1a3cba18.
- Under L-38 a heap writer needs a heap-tracked compare with more than 0 pages compared. The replay compare hashes only
  the image, so the leg is not met, and 0x00489dc0 is not promoted.
- Its PROVISIONAL row was replaced with this verdict. Its open STUBS rows S-4034..S-4038 (0x00489dc0 as caller) would
  also have to be resolved before C4.

## (2) Walls (UNCERTAIN_REGISTER and VERDICTS greps, L-189)

| rva | UNCERTAIN_REGISTER.md | VERDICTS.tsv (provinsitu_ref1) | PROVISIONAL / ADMITTED |
|---|---|---|---|
| 0x0053dea0 | no hit | no hit | none |
| 0x0053dba0 | no hit | `IDENTICAL-FOR-600` (66.2% raw source, b2_035802_027_3); write-set `escapes`, heap/other 3000 (WS_CUT / WS2_CLASSES "B escapes heap/other") | none |
| 0x00420290 | no hit | `IDENTICAL-FOR-600` (86.7%, b1_023950_002_6); write-set escapes, own slot +0x4 plus 10 image stores; WS-OWNSLOT-CALLERSCAN scanned it (it is in that row's BODIES list) and it stayed | none |
| 0x0053d2b0 | no hit | no hit | PROVISIONAL row (lifted, L-137 scaffolding) |

### 0x0053dea0: 76.6% -> 88.8% (re/match/rwl03/0053dea0.c)

The search loop keeps the best axis at frame +0x38 (`mov [esp+0x38], ebp` at 0x0053e1e7). The success branch copies it
to frame +0x10 before the classification loop (`mov edx, [esp+0x38]` at 0x0053e231, `mov [esp+0x10], edx` at 0x0053e23b).
The else branch writes 0 there (`mov dword ptr [esp+0x10], 0` at 0x0053e2d9). FUN_0053e760 and both child GETCOORD stores
read +0x10.

| step | score |
|---|---|
| rewritten as `axis = bestAxis;` / `axis = 0;` (reusing the loop variable; the loop, the 0x0053e430 call, the node and the child stores use axis) | 76.6 -> 88.6 |
| a separate splitAxis variable instead | 88.4 / 88.6 |
| the original compare order `bestScore < DAT_005ceac0` | 86.5 to 86.7 |
| match_permute.py (3270 compiles, seed 583) moved `axis = 0;` above the split2 stores | **88.8** |
| a second permuter run (seed 5831, walk 800, 8435 compiles) | no gain, 88.8 |

Tried without gain:

| variant | score |
|---|---|
| index types and pointer spellings of the two flag loops (including `i[p->verts]`, `(&v[i])->`, a byte-offset form) | 88.2 to 88.8 |
| 12 placements of `bestValue = 0` and `maxAxis = 0` among the size statements | 85.0 to 88.8 |
| size as a V3 struct | 88.8 |
| median-block orders | 60.0 to 88.6 |
| 12 flag sets (`/G6`, `/Ox`, `/Ob2`, `/Op`, `/GX`, `/O1`, `/Oy-`, `/GB`) | 27.8 to 88.8; `/O2 /Ob1 /G5` stays best |

Residual:
- The bestValue store `mov [esp+0x24], 0` is scheduled before the size[1] fld here. The original stores it at
  0x0053df9d, after `fld [ebx+0x18]` at 0x0053df97.
- The base/index operand order of two stores differs (0x0053df12 `[esi+ecx+4]`, 0x0053df2e `[edi+ecx]`).
- The median block chooses registers differently (0x0053e04a..0x0053e08a).

equiv.py (1ed7ceb1a): `NOT-PROVEN x87-motion: region ours +0xdc / orig 0x0053df7c: mov m4[esp+0x24],0x0 (ours) moved
across x87 instruction 3 fld m4[ebx+0x18]`. Not admitted.

### 0x0053dba0: 74.2% -> 75.6% (re/match/rwl03/0053dba0.c)

Three edits, each keeping the semantics:

| edit | score |
|---|---|
| (1) `stack[0].dst = (unsigned short *)&result`, see the first note below | 73.3 alone |
| (2) one early `return result` per failed allocation, see the second note below | 73.3 alone, **74.7** with (1) |
| (3) map copied to a local before the FUN_0053e7f0 call (the original loads map into ebp at 0x0053dce2, before the call at 0x0053dcea) | **75.1** |
| match_permute.py (2924 compiles, seed 584) moved `result = 0;` below the first RwMalloc | **75.6** |

1. **Why (1):** the original stores the root index through `lea ecx, [esp+0x10]` at 0x0053dd55. That is the slot
   result lives in: stored at 0x0053dbb6, returned at 0x0053dc45 and 0x0053de1f, and overwritten on every path at
   0x0053dd16, 0x0053dd4c and 0x0053de0c.
2. **Why (2):** the original has four exit tails: FUN_0053e790 calls at 0x0053dc40, 0x0053de1a and 0x0053de32, and a
   bare tail at 0x0053de3a.

Residual:
- The two early paths return result from ebx (`mov eax, ebx` at 0x0053de3c). c2 here propagates the constant instead.
- The loop is entered by a jmp into its body (0x0053dd67 -> 0x0053dd6d).

equiv.py (1ed7ceb1a): `NOT-PROVEN branch-condition: region ours +0x16f / orig 0x0053dd23`, the same first difference as
RW-2. Not admitted, and no PROVISIONAL row.

### 0x00420290: 86.7%, untouched

| variant | score |
|---|---|
| flags `/G6` / `/G7` / `/GB` | 86.7 |
| flags `/G5` / `/G4` / `/G3` | 50.0 |
| two locals for the lerp | 86.7 |
| `param_2 *` first | 86.7 |
| a separate clamp variable | 80.4 |
| strict compares | 80.4 |
| `(float *)0` as the second argument | 86.7 |

equiv.py (1ed7ceb1a): `NOT-PROVEN x87-region: region ours +0x0 / orig 0x00420290 x87 instruction 4 differs: fmul
m4[esp+0x18] | fmul m4[esp+0x14]`. That is the fmul scheduled after `push 0` here and before it in the original; the
textual fallback applies because the argument-area address escapes. Residuals as in RW-2: the f = 100 block is placed
after the ret, plus that fmul.

### 0x0053d2b0: 55.0%, untouched

| variant | score |
|---|---|
| `volatile int offset` | 52.7 (regs 66.1) |
| `volatile` with the 5-parameter plugin signature | 52.7 |
| the volatile form plus 6 declaration orders | all 52.7 |
| obj used directly | 53.2; with volatile 50.9 |
| commuted / indexed slot spellings | 55.0 |

- **What volatile does:** it reproduces the original's reload of offset at each use (0x0053d362, 0x0053d3b2) and drops
  the obj+offset CSE.
- **What it gets wrong:** stream ends up in ebp and obj in ebx, against ebx and ebp in the original. Obj is loaded per
  branch, not at entry (0x0053d2c9 in the original).
- **Permuter on the volatile form:** 64.3%, but only through a commute that reads address 4
  (`*(int *)4 + (o + 0x5c)`), which changes the semantics, so it is rejected. Its other edit (moving the `bb.sup.y` store)
  gives 55.0 / 52.7.

## Checks run

| check | result |
|---|---|
| `mashed_lock.py status` before each arm | logged per arm in `D:/MashedWT/RACE-LOAD-WALLS-RW-3_data/lockstatus.log`. Before the first arm: merge-train PRIORITY-HOLD / LINGER, which the lock waited out. Free at the later arms. |
| `test-slot --status` | printed before the first arm; C: 59 GB free, D: 574 GB free |
| replay arms c0, census, 2 verdict, c1, 2 ws | table above, all rc 0, 600 ticks, no piz-collision signature |
| prov_compare against c0 / c1 and against c0 alone | IDENTICAL-FOR-N 600 for c1 and every body run |
| prov_writeset (driver `ws`) | `WRITESET_rw2.tsv` |
| own-slot caller scan (copy of `verify/wsownslot_20261121/ownslot_callerscan.py`, BODIES = 0x0045de80 +0x8, on MASHED.exe.unpatched) | PASS |
| `c4_reclass.py batch --tsv re/promotions/RACE-LOAD-WALLS-RW-3.tsv` (dry run) | `[1/1] 0x0045de80 frida-replay PASS IDENTICAL-FOR-600`; 1 pass, 0 refused |
| match.py on every variant | scores above (variant JSONs and sources in the data folder) |
| match_permute.py | 0x0053dea0 seed 583: 3270 compiles; 0x0053dba0 seed 584: 2924; 0x0053d2b0 (volatile form) seed 585: 3453; 0x0053dea0 seed 5831: 8435, no gain |
| equiv.py (1ed7ceb1a) on the committed 0x0053dea0 / 0x0053dba0 | NOT-PROVEN (lines above; `equiv_final.txt`) |
| VS2022 C++ compile (`cl 19.44 /TP /O2`, `#define MATCH_PORT 1` + `extern "C" { #include }`) of both changed sources | rc 0, 0 errors |
| exe TU / `exe_sources.rsp` / ddkobj includes of the changed sources | none (grep of mashedmod/src, mashedmod/exe_sources.rsp, re/tools/ddkobj). So there is no build, ddkobj check, knob boot, selftest or `porttop_bind.py` (rules 1, 14). Head numbers stand (IDENTICAL 2473/2584, DIFFERENT 85), and no unit is newly DIFFERENT. |
| `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` | prints nothing |
| `prov_drop.py` | not applicable (no source became byte-identical) |
| `re/tools/bind/state` | not touched |
| frida-<hash> folders | 178 before the first arm, 7 new after the last (created 12:10:12 to 12:19:21, one per arm). The 7 were deleted, and only those. |
| G-CTRL / B | not run: match / replay row on the original exe, no exe change |

## Base (RULE 12)

- `orch/integration` (b764325c0 at the end of the row) contains neither 13f42d38e (RACE-LOAD-WALLS-RW) nor 40aede458
  (RW-2): `git merge-base --is-ancestor` exits 1 for both. So this branch is stacked on RW-2.
- RULE 12: the arms count only after a rebase onto the merged head. They ran on the anchored original MASHED.exe in the
  ref1 root, with bodies taken by SHA from 13f42d38e. No input of theirs depends on this branch's tree, so a rebase has
  nothing to re-run. The lead decides whether they count as they stand.
- Nothing here is bound, so there is no ddkobj, selftest or knob arm to repeat.

## Unfinished scope

1. 0x0053dea0 (88.8%): the bestValue store scheduling, the operand order of two stores, and the median-block registers.
2. 0x0053dba0 (75.6%): result returned from ebx on the early paths, and the loop entry jmp.
3. 0x00420290 (86.7%): the f = 100 block after the ret, and the fmul / push 0 order.
4. 0x0053d2b0 (55.0%): obj kept in ebp at entry while offset is reloaded at each use.
5. 0x00489dc0: needs a heap-tracked replay compare (a tool row) for the write-set leg, plus the S-4034..S-4038 stubs.
   The same gap blocks 0x0053dba0's replay route (heap/other 3000).

## Raw data (not committed), `D:\MashedWT\RACE-LOAD-WALLS-RW-3_data\`

SHA-256 of every cited file: `D:\MashedWT\RACE-LOAD-WALLS-RW-3_data\RAW_SHA256.txt`. These include bodies_rw2.json
(`c6621298...`), c0.log (`32c0643e...`), c1.log (`1d4afb81...`), census.log (`9444a501...`), rw2_121209_001_1.log
(`f34d2958...`), rw2_121209_002_1.log (`82694149...`), the four ticks.bin, both wlog.bin, ws_stores_rw2.tsv, rw2_state.jsonl,
lockstatus.log, the permuter logs, equiv_final.txt, and the three driver logs D:/MashedWT/rw3_replay{1,2,3}.log. Variant
sources are in `v\`. Committed summaries are in `verify/raceload_walls_20261201/replay_rw3/` (the `cmp_*_c0c1.json`
files, WRITESET_rw2.tsv, CALLERSCAN_0045de80.json, callerscan_stdout.txt, SOURCES_SHA256.txt).
