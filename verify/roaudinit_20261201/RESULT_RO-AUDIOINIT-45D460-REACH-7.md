# RESULT RO-AUDIOINIT-45D460-REACH-7 (run 58, G2): met, the knob-on audio-tick stop moved from 0x005C70D0 to 0x005C7700 (round 1, both builds); 0x005c7700 is now bound (byte match) and its knob-on run is not measured (the desktop locked at 08:30, every D3D9 device creation fails)

Branch `orch/RO-AUDIOINIT-45D460-REACH-7` on orch/integration 9151b7651. Worktree `.worktrees/RO-AUDIOINIT-45D460-REACH-7`.
Worker on claude3, Opus 5.5 high (moved from claude2 at pickup). Row kind: race-path / top-down (audio closure). It ran both
builds, the ddkobj check (in the object build), the binder selftest, the knob-on boots and the RO arm on the object build.
No G-CTRL, no B, no 12 captures.

## Verdict (decision B, measured number)

- **Stop moved: 0x005C70D0 -> 0x005C7700.** REACH-6's knob-on boots ended at `[OT_TIMER] STOP: ... called original 0x005C70D0`.
  On this branch's round-1 tree (0x005c70d0 and 0x005c6b60 bound), both knob-on boots run past it and end in an access
  violation in the code trap (`knob_a1_summary.txt`: vs_init_audio and ddk_init_audio, 0xC0000005 after 4.4 / 4.5 s, no STOP
  line). Under Frida (`trace_tab.py`, VS2022 exe, `trace_vs1.json`):
  - `PortTop_Bound_005c70d0` ran **28** times before the fault. `PortTop_Bound_005c6b60`, `PortTop_AStop_005c7330` and
    `PortTop_AStop_005a9280` ran 0 times.
  - The fault is in the first call of `PortTop_Bound_005a6d90` (param_2 = 1). The table entry it calls holds fn = **0x005c7700**,
    arg 1 (heap table 0x106b5854). EAX = 0x005c7700 at the fault; the AV is at 0x005cc2f4 (read of 0xffffffff), where the
    call ran through the trap pad into image data (`av_vs1.json`; return chain `_PortTop_Bound_005a6d90+0x21` <-
    `005a6e10+0x16` <- `005a6f30+0x1c` <- `0045d3f0+0x25` <- `AudioTickAndAvg+0x4a` <- `PortTop_Timer_004926c0+0x99`, from
    `map_sym.py` on mashed_re.map).
  - 0x005c7700 is stored in .data at **0x006350fc** and **0x00635eec** (file dwords, `find_dword.py`), records of the
    0x006350cc shape: `{0, 0, 0x005e658c / 0x005e654c, 1, fn, 0x005e63xx, 0, 0}`. Neither slot was in CODEPTR_IMAGE.tsv.
- Round 2 (same branch, committed): 0x005c7700 bound from a byte-identical source and the slots 0x006350fc / 0x00635eec
  (and the carried 0x0063600c) added to the image list. Both builds and the ddkobj check pass. **Its knob-on boots and RO arm
  did not run:** from 08:30 the workstation is locked (LogonUI running, the only display `WinDisc` 1536x864), and every
  launch fails `InitD3D9: CreateDevice ... hr=0x8876086C` within 1 s (`knob_a2a3_summary.txt`, two tries). Where the stop
  goes after 0x005C7700 is not measured.
- G2 holds on the round-1 tree: `[0x00604604]` at record 0 (tick 1) = 0x00000004 (signed 4) on ref1 and on the object-build RO
  arm (`dword_00604604_a1.txt`).
- Block compare vs ref1 (round-1 RO arm, no `--exe-map`): first divergent record 0, 103 counted blocks, 78 raw words; NEW-block
  verdict **IDENTICAL-FOR-N 17 of 600, first NEW block 0x00898c00 at record 17**, unchanged from REACH-6
  (`firstdiv_a1.md`). That target was not moved. 0x00898c00 lies in the 52-byte record table at 0x00898ac0..0x00899104
  (frontend menu / HUD draw records, `re/analysis` notes on DAT_00898ac0), not in this row's audio RVAs. Not worked.

## 1. 0x005c70d0 (the stop), provisional

- Listing 0x005c70d0..0x005c732b (Ghidra pool slot 2, read-only). 0x005c6cc0 stores it at param_1+0x2c
  (re/match/s28/005c6cc0.c:56). New source `re/match/s28/005c70d0.c`, every statement cited to the listing in its header.
  Notes from the listing:
  - The two divides at 0x005c713f / 0x005c7148 are 32-bit unsigned DIVs with EDX zeroed (Ghidra shows a 64-bit divide).
  - The block 0x005c715e..0x005c717b is unreachable: it is guarded by `SETZ AL; TEST AL,4` (0x005c7154 / 0x005c7157).
  - The first 0x005c6b60 call at 0x005c72ca passes EDX = param_1+0xa4 (set at 0x005c729e, pushed for 0x005c6b40 at
    0x005c72a9). 0x005c6b40 (0x005c6b40..0x005c6b54) writes only EAX and ECX, so EDX still holds it (Ghidra: extraout_EDX).
- match.py --bytes (DDK, /O2 /Ob1 /G5): **85.4%**, 177/178 ins. Ours is 5 bytes shorter: in the dead block the original
  re-reads +0xcc before `or al,4`, ours reuses ECX. relocheck BAD (layout shift of the targets). Four variants of the dead
  block tried, all 85.4%.
- equiv.py (tool commit 1ed7ceb1a): **NOT-PROVEN**, first difference `x87-region ... orig 0x005c715e` (the dead block).
  equiv_dyn.py: SAME 32/0/0 uniform, SAME 32/0/0 seeded.
- PROVISIONAL.tsv row (class P3), `prov_bind 005c70d0` in state/audio/rules.tsv, hooks.csv (none)->C1 by `c1_add.py`.

## 2. 0x005c6b60 (callee of 0x005c70d0), provisional

- Existing source re/match/s28/005c6b60.c (MATCH-S28 h1, 54.8%, hooks.csv C3). equiv.py: **EQUIV-IF-CALLERS-IGNORE(ECX)**, caller
  scan 2 of 4 ignore, **0x005c72d5 and 0x005c74e4 unknown** (both are followed by a return path of their function). equiv_dyn:
  32 + 32 runs differ only in ECX. A conditional verdict with unknown callers is a PROVISIONAL listing (class P3), no decision row.
  PROVISIONAL.tsv row, `prov_bind 005c6b60`.
- Not bound: 0x005c7330 (29.3%, NOT-PROVEN at x87 instruction 3) and 0x005a9280 (38.0%, NOT-PROVEN, call-args). Both stay
  named stops. Neither ran in the round-1 trace.

## 3. 0x005c7700 and the code-pointer slots (round 2)

- No Ghidra function at 0x005c7700. Capstone listing from the file bytes (`listing_005c7700.txt`, `dis_va.py`):
  0x005c7700..0x005c770d, 14 B: `mov eax,[esp+4]; mov edx,[esp+0xc]; mov ecx,[eax+0x3c]; mov [edx],ecx; ret`.
- pc_funcs.csv row `0x005c7700,0x005c770d,14,FUN_005c7700`. Source `re/match/s28/005c7700.c`.
  match.py --bytes **BYTE-IDENTICAL** (14 B), relocheck **OK** (0/0). hooks.csv (none)->C1 by `c1_add.py`.
  `re/promotions/RO-AUDIOINIT-45D460-REACH-7.tsv` (route match); `c4_reclass.py batch --tsv` dry run: 1 pass, 0 refused.
  roots.txt + `005c7700` (reached only through the slots).
- `re/tools/image/CODEPTR_EXTRA.tsv` + 3 rows: 0x006350fc -> 0x005c7700, 0x00635eec -> 0x005c7700, and the carried
  **0x0063600c -> 0x004d7ff0** (exe body `Orig_004d7ff0`, matched). `codeptr_image.py --write`: 117 -> **120** bound slots,
  the 3 new ones only (`git diff` of CODEPTR_IMAGE.tsv / PortTopCodePtrImage.inc).
- Carried code pointers not added: 0x006350b4 -> 0x005bb800, 0x006350e4 -> 0x005bb750, 0x0063603c -> 0x005c8050. None of the
  three targets is a pc_funcs.csv entry or has an exe body (codeptr_image.py requires both).
- Other .data slots that hold 0x004d7ff0 in records of the same shape (0x0063472c, 0x00635fdc, 0x0063606c, 0x006364a8,
  0x006364d8, 0x00636508) are not this row's and were not added.

## 4. Binder steps (`bind_steps.txt`)

- Round 1: plan bind 461 reuse 88 stop 73 (head: 459 / 87 / 73). 0x005c70d0 and 0x005c6b60 bind, 0x005c7500 reuse,
  0x005c7330 becomes a named stop. write 4 files changed. samesrc 4 (all pre-existing). externs 0 unguarded. sync rsp +2.
  `bindings --step RO-AUDIOINIT-45D460-REACH-7 --rva 005c70d0 005c6b60` + the 0x005c7330 stop row under the profile tag:
  `bindings --dry` 0/0 after.
- Round 2: plan bind 462 reuse 88 stop 73. write 1 file. sync rsp +1. `bindings --rva 005c7700` added 1.
- `refs --profile raceload`: Match/PortTop_BulkRefs.cpp drops `/include:_PortTop_Keep_005c7500` (0x005c7500 now has the
  bound caller 0x005c70d0). Caller-less bound bodies 125 -> 124.

## 5. Object build (ddkobj check)

- Round 1 (`buildr7a_ddk.log`): IDENTICAL 2473/2584, DIFFERENT 85, not-in-map 26.
- Round 2 (`buildr7c_ddk.log`): **IDENTICAL 2474/2585, DIFFERENT 85**, not-in-map 26. The +1 is 0x005c7700
  (`_PortTop_Bound_005c7700`, IDENTICAL in BYTECHECK.tsv).
- Against the head's train build (run 57 drain 6, `D:/MashedWT/mtrain_data/20261128_010606/build.log`, IDENTICAL 2473/2584,
  DIFFERENT 85, `log/orch/run57_drain6.log:30`; `cmp_head7.txt`): DIFFERENT new **none**, gone **none**. skip:provisional
  lines 10 and 10, new none, gone none: **no listed unit -> 100% neighbour newly fell back to its VS2022 body.**
  0x005c70d0 and 0x005c6b60 are provisional units and keep their VS2022 bodies.

## 6. Checks run

| check | result |
|---|---|
| `mashed_lock.py status` before each build and arm | free or a game-run HELD (no PRIORITY-HOLD / SOLO) |
| test-slot `--status` before the builds | slots free, 20.6 GB committed of 63.9 GB; C: 165 GB free |
| VS2022 build round 1 / round 2 | rc 0 / rc 0; rva-lint 672 findings, all allowlisted, **NEW=0** |
| object build round 1 / round 2 (MASHED_DDKOBJ=1) | rc 0 / rc 0, ddkobj as section 5 |
| binder selftest (RULE 7) | first run FAIL 1 (raceload refs: BulkRefs.cpp DIFFERENT, 124 vs head 125); after `refs --profile raceload` **PASS**, every profile (audio roots 85: bind 462 reuse 88 stop 73, BINDINGS.tsv from the audio and bulk plans IDENTICAL). Head 9151b7651 in a detached D: worktree: PASS (`bind_selftest_head.txt`), worktree removed with diag.py wt-remove |
| scripts/mashedwt_cleanup_test.py | **PASS** 15 checks (RESULT PASS 0) |
| equiv / equiv_dyn | 0x005c70d0 NOT-PROVEN, SAME 32+32; 0x005c6b60 EQUIV-IF-CALLERS-IGNORE(ECX), differs in ECX only |
| RULE 9 (`rule9_7.txt`) | sources included by TUs this branch changes: **match 2** (0x005c7700 new; 0x005c6cc0 already C4 match, only its `#define` target changed), **replay-C4 0**, admitted 0, **provisional 2** (0x005c70d0 85.4% relocheck BAD, 0x005c6b60 54.8% relocheck OK) |
| prov_drop.py (dry run) | PROVISIONAL.tsv rows 1003, DROP 0 (PROVISIONAL_RWC.tsv DROP 99, not this row's) |
| c4_reclass.py batch --tsv re/promotions/RO-AUDIOINIT-45D460-REACH-7.tsv (dry run) | 1 pass (0x005c7700 match), 0 refused |
| `git show HEAD:re/match/PROVISIONAL.tsv \| cut -f1 \| sort \| uniq -d` | prints nothing |
| knob-on boots round 1 (vs_init_audio / ddk_init_audio) | both 0xC0000005 at 4.4 / 4.5 s, no STOP line (section Verdict) |
| RO arm RO_ROAUDINIT-pr1, object build, round 1 | exit 0, 600 ticks, 7 s. **Self-tests:** portstate-image PASS 0/8, OT_CODEPTR PASS 0/377 (image 117 written, 0 refused), [REPLAY] init 66 checks 0 failed, OT_AUDIOINIT PASS 0/12, OT_TIMER PASS 0/5990, [TRACE] PASS 0/33294, [REPLAY] PASS 0/666 |
| detorig_firstdiv ref1 vs round-1 run | section Verdict |
| knob-on boots + RO arm, round 2 | **not run to a result**: D3D9 CreateDevice fails, desktop locked (two tries: `a2_d3dfail`, `a3`) |
| Frida (catch_av.py, trace_tab.py, VS2022 exe) | frida-<hash> folders in %LOCALAPPDATA%\Temp: 0 before, 0 after, deleted 0 |

## 7. Not done (unfinished scope, listed)

- Round 2's knob-on boots and RO arm (the stop after 0x005C7700 and the self-tests on the committed tree): blocked by the
  locked desktop. Re-run: `test-slot py -3.12 ../orch-integration/re/orchestrator/mashed_lock.py run --label
  RO-AUDIOINIT-45D460-REACH-7 -- py -3.12 verify/roaudinit_20261201/arms_driver7.py a4`, then
  `detorig_firstdiv.py D:/MashedWT/RO-REF-NAME_data/ref1 <a4>/ro/RO_ROAUDINIT-pr1` and `dword_at.py 0x00604604`.
- The first NEW block 0x00898c00 at record 17: not this row's RVAs (frontend / HUD record table), not worked.
- The 4 CRT internals under the reused malloc (0x004a4554, 0x004a45cf, 0x004a59bf, 0x004a5984): not bound, still not reached
  by a bound body (0x004a45fb is reused as `MashedCrt_malloc_004a45fb`).
- REACH-5's `--watch-write` leg on +0xc: not run.
- The code trap (B17 pad above 0x00401000): not changed. This row read its raw AV with `trace_tab.py` (EAX and the table entry).
- Carried code pointers 0x006350b4, 0x006350e4, 0x0063603c: no target body (section 3).
- 0x005c7330 and 0x005a9280: named stops, not bound.
- [UNCERTAIN] the P3 bodies 0x005c70d0 / 0x005c6b60 (reading, unknown ECX callers): one line in
  re/orchestrator/UNCERTAIN_REGISTER.md.

## 8. Tool change: mashedwt_cleanup.py prep stages mashed_image.bin (carried)

`prep_root()` now calls `stage_image()`: when `<root>\original\mashed_image.bin` is missing it runs
re/tools/image/extract_image.py on `<src>\MASHED.exe.unpatched` (anchor-checked, exclusive create, src only read). A src with
no MASHED.exe.unpatched prints a warning and still succeeds. A refused extract fails the prep. Self-test cases added
(`mashedwt_cleanup_test.txt`). This row's root `D:/MashedWT/RO-AUDIOINIT-45D460-REACH-7_root` was prepped with it:
mashed_image.bin sha256 81cc7775..., the same as REACH-5's root.

## 9. Files

Committed: this RESULT, `re/match/s28/005c70d0.c`, `re/match/s28/005c7700.c`, the pc_funcs.csv row, PROVISIONAL.tsv rows,
`re/promotions/RO-AUDIOINIT-45D460-REACH-7.tsv`, CODEPTR_EXTRA.tsv rows, the audio profile state and generated outputs,
`scripts/mashedwt_cleanup.py` + its test, and the helpers and small outputs in `verify/roaudinit_20261201/`.

Raw (`D:/MashedWT/RO-AUDIOINIT-45D460-REACH-7_data/`, full sha256 in `sha256.txt` there), first 16 hex:

| file | sha256 |
|---|---|
| buildr7a_vs.log / buildr7a_ddk.log | 4eaf5925206b5573 / 9106b530790051ab |
| buildr7c_vs.log / buildr7c_ddk.log | a10ceb7687266fc6 / 4ffb63b11ec1c816 |
| BYTECHECK.tsv (round 2) | 0fb76aff6a96ae26 |
| a1/arms_knob.out / a1/roarm.out | 89e829e7ef210b7f / 482e21abf154bad4 |
| a1/ro/RO_ROAUDINIT-pr1.log | f9fe7579031535a7 |
| a1/ro/RO_ROAUDINIT-pr1/meta.json / ticks.bin / ckpt00.data.bin | 3ab9a36c4a9f3cd5 / 0c968c8bbb0175b6 / cc5a65c9a50a5e15 |
| a1/fd_ref1_pr1.json | 88ca0aa88475e562 |
| a2_d3dfail/roarm.out / a2_d3dfail/arms_knob.out / a3/arms_knob.out | a6f591c8e66154b2 / ae225753ab86b23f / 9d93650903d875d8 |
| bind_selftest_head.txt | 877363a0b0ae6702 |
