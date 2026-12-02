not met: bound in the RACE-BIND-61 stack, no build or arm on this branch (sources 3 of 3 BYTE-IDENTICAL + relocheck OK; bind data generated; builds, ddkobj check and the trap-1 arm run on the RACE-BIND-61 stack, orch/RACE-TICK-SRC-00538D60)

# RESULT RACE-TICK-SRC-SMALL3-61 (run 61, G2, race-path row)

Branch `orch/RACE-TICK-SRC-SMALL3-61` from orch/integration 5d850fb38 (head unchanged while this row ran), worktree
D:\MashedWT\RACE-TICK-SRC-SMALL3-61. C: had no free worktree slot (4 of 4); L0 decision via lead G2: no build on this branch, the
data side only; the RACE-TICK-SRC-00538D60 worker (branch orch/RACE-TICK-SRC-00538D60 = this run's rule-32 stack orch/RACE-BIND-61)
merges this branch, regenerates and runs the builds, ddkobj check, selftest and the trap-1 arm. `orch/RACE-BIND-61` did not exist as
a branch name when checked (twice). Worker claude-opus-5-5 high (moved claude2 -> claude3 at step 0 for Ghidra MCP).
`git diff 5d850fb38 HEAD -- re/tools/bind/porttop_bind.py` is empty (RULE 1). G-CTRL / B / 12x4: not run (row kind).

## 0. Verdict

| item | result |
|---|---|
| Decision B number | none measured on this branch: no build, no arm (L0). RVAs sourced 3 of 3, bound in the plans 3 of 3 (+ callee 0x0048a430) |
| stop | not measured here (the arm runs on the stack) |
| race ticks completed | not measured here |

## 1. Sources (RE axis; match.py --bytes + relocheck.py, MASHED_MATCH_MAIN = main checkout, read-only, L0-authorized)

| rva | size | source | flags | match.py --bytes | relocheck | census n1 class (aa1257f50) |
|---|---|---|---|---|---|---|
| 0x005a8680 | 19 B | re/match/racepath/005a8680.c (new) | /O2 /Ob1 /G5 | BYTE-IDENTICAL 7/7 ins | OK 0/0 | A (4 window calls) |
| 0x00451460 | 140 B | re/match/racepath/00451460.c (new) | /O2 /GS /Ob1 | BYTE-IDENTICAL 46/46 ins | OK 7/0 | A (1) |
| 0x004514f0 | 36 B | re/match/racepath/004514f0.c (new) | /O2 /GS /Ob1 | BYTE-IDENTICAL 12/12 ins | OK 3/0 | A (1) |

Output: verify/raceload_20261202/small3/match_relocheck.txt @ f2df65841.

- Match counts apart (RULE 9): **3 match**, **0 replay-C4**. The exe now also includes re/match/s14/0048a430.c (newly bound callee of
  0x004514f0): already C4 c4=match in hooks.csv; match.py --bytes / relocheck on it is left to the stack worker's build pass
  (listed in section 4).
- 0x00451460 and 0x004514f0 have no Ghidra function (pool slot Mashed_pool11, `decomp_function` "no function found at 00451460");
  read with `re/tools/decomp_pc.py --create --xrefs --port --callees` (transient function, read-only clone Mashed_pool12; xrefs none)
  and capstone over original\MASHED.exe.unpatched. Extents from re/console/pc_funcs.csv (0x00451460..0x004514ec 140 B,
  0x004514f0..0x00451514 36 B). Both are TRAINING hook-record slots of table 0x005f33f8: 0x005f3414 (index 2) and 0x005f3434
  (index 10), re/tools/image/CODEPTR_IMAGE.tsv.
- 0x005a8680: Ghidra function present, one DATA xref 0x005a82b6 in 0x005a8060, which stores it at [p+0x3c]. Flags of the
  neighbouring RW-audio units in re/match/s25 (005a8060.c, 005a8560.c, 005a86a0.c: /O2 /Ob1 /G5).
- None is inline asm or naked. No replay run: rule 33 admits a bind on a byte-identical source with relocheck OK.
- Trackers: C1 rows by `re/tools/c1_add.py` (0x005a8680 audio, 0x00451460 render, 0x004514f0 render). Promotions
  `re/promotions/RACE-TICK-SRC-SMALL3-61.tsv`, 3 rows route match; `c4_reclass.py batch --tsv` dry run **3 PASS**
  (verify/raceload_20261202/small3/c4_reclass_dry.txt @ 26670ede6). No hooks.csv C4 edit on the branch.
- PROVISIONAL.tsv / ADMITTED.tsv: not touched (`git diff 5d850fb38 HEAD -- re/match/PROVISIONAL.tsv` empty).
- Rule 16 grep: re/orchestrator/UNCERTAIN_REGISTER.md and verify/provinsitu_ref1_20261121/VERDICTS.tsv, 0 hits for 0x005a8680,
  0x00451460, 0x004514f0, 0x0048a430.

## 2. Bind data (generated with the tool only, commit be3cb2b69)

| step | result |
|---|---|
| raceload roots.txt | + 00451460, + 004514f0 (the only state-file edit; profile raceload) |
| `plan --profile raceload` | head 384 bind / 187 reuse / 80 stop -> **387 / 187 / 80** (bind +3: 0x00451460, 0x004514f0, callee 0x0048a430 from re/match/s14/0048a430.c; 0x004e6680 reuse PortTop_Bound_004e6680). Listing verify/raceload_20261202/small3/raceload_plan.txt |
| `plan --profile audio` | 0x005a8680 stop -> bind re/match/racepath/005a8680.c (match), from the pending promotion; no state-file edit. Listing verify/raceload_20261202/small3/audio_plan.txt (469 / 93 / 68) |
| `write` raceload | 4 files changed: PortTop_00451460.cpp, PortTop_004514f0.cpp, PortTop_0048a430.cpp (new), PortTop_BulkRefs.cpp (+2 keep lines) |
| `write` audio | 3 files changed: PortTop_005a8680.cpp (new), PortTop_005a8060.cpp (`#define FUN_005a8680 PortTop_Bound_005a8680`), PortTop_AudioStops.cpp (stop removed) |
| `samesrc --profile raceload` | 13 pairs, none of them this row's RVAs (existing pairs) |
| `externs` raceload / audio | 0 / 0 unguarded |
| `sync` raceload / audio | rsp +3 / +1, allowlist +0 / +0 |
| `bindings --rva 00451460 004514f0 0048a430 005a8680` (RULE 14) | raceload added 3, audio updated 1 (0x005a8680 missing -> matched); no other BINDINGS.tsv row changed |
| `codeptr_image.py --write` | CP_IMG_FIX 133 -> **135**: 0x005f3414 -> PortTop_Bound_00451460, 0x005f3434 -> PortTop_Bound_004514f0 (bind trap -> bound) |
| binder `selftest --applied` | **PASS** (1 pending file, 3 rows changed on the copy, overlay IDENTICAL; raceload plan IDENTICAL 387/187/80, audio 469/93/68, raceframe, renderframe, bulk, gates IDENTICAL; BINDINGS.tsv IDENTICAL). verify/raceload_20261202/small3/binder_selftest_applied.txt |
| mashed_lock status before the selftest | HELD by RACE-TICK-SRC-00539EC0 (no PRIORITY-HOLD, no SOLO) |

[UNCERTAIN] link of 0x005a8680: re/match/s25/005a8060.c declares `void FUN_005a8680(void)` and the new source defines
`undefined4 FUN_005a8680(undefined4, undefined4 *)`; both are `extern "C"` in separate TUs (Match/PortTop_005a8060.cpp,
Match/PortTop_005a8680.cpp), so the C-linkage symbol `PortTop_Bound_005a8680` resolves at link with no signature check, and
0x005a8060 only stores the address at [p+0x3c]. Test: the stack worker's VS2022 and object builds link, and the trap-1 arm reaches
the 4 window calls with no stop line (one line in re/orchestrator/UNCERTAIN_REGISTER.md).

## 3. Checks run on this branch

| check | result |
|---|---|
| match.py --bytes x3 | BYTE-IDENTICAL x3 |
| relocheck.py x3 | OK x3 |
| c4_reclass batch dry run | 3 PASS |
| binder selftest --applied | PASS |
| VS2022 build, object build, ddkobj check, knob boot, self-test, trap-1 arm, ref1 compare | **not run** (L0: no C: slot; the stack worker runs them) |
| frida-<hash> folders | no harness run on this branch, none listed or deleted |
| PROVISIONAL uniq -d | file not touched; `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` prints nothing |

## 4. Left undone (unfinished scope, for the RACE-BIND-61 stack worker)

1. Merge this branch, regenerate the generated files with the tool on the stack (`write` raceload + audio, `refs`, `sync`,
   `bindings --rva ...`, `codeptr_image.py --write`), never by hand.
2. VS2022 build (cpp-unclean check of the 4 new TUs), object build + `ddkobj.py check` (the 4 units IDENTICAL; classify any newly
   DIFFERENT unit against IDENTICAL 2540/2667, DIFFERENT 89; list pairs listed unit -> 100% neighbour that fell back to VS2022).
3. match.py --bytes + relocheck on re/match/s14/0048a430.c (newly included by the exe through this bind).
4. Binder selftest --applied on the merged stack.
5. Trap-1 arm (MASHED_CODE_TRAP=1, ROAUDINIT knobs): 0x005a8680 4 calls, 0x00451460 / 0x004514f0 1 call each in the ref1 window.
