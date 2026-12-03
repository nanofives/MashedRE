Partial (mapping row, not evidence): class-A table done, class B/C not done (dropped by L0)

# RESULT RACE-TICK-MAP-62 (run 62, MAPPING row)

Worker claude-opus-5-5 on claude3 (medium for the table, high for the diagnosis). Branch `orch/RACE-TICK-MAP-62` from orch/integration
50a1fec43 (code = 5696ba4e7). Worktree `.worktrees\RACE-TICK-MAP-62` (C:). Root `D:\MashedWT\RACE-TICK-MAP-62_root` (original\ + original\mashed_image.bin
81CC7775..., MASHED.exe b9977dab = ref1). Raw data `D:\MashedWT\RACE-TICK-MAP-62_data`. Rules 29 / 44: no number here is a score, and
none is evidence for a bind. No source work, no binds, no tracker or bind-state changes.

## 1. Class-A table (rule 26)

`classA_tickmap.tsv` (builder `classA.py`, notes `NOTES_classA.md`, commit 9eb2efbf2). Window on ref1 = race anchor (tick 300, N 3633,
dn_warp 108) -> 0x004111c0 enter#2 (N 3644, tick 301), i.e. the end of the first race tick and the first render frame. The census arms
are w2 (window, 320 ticks), w1 (600 ticks) and w3 (first-call order snaps), all from `frame_census.py`. The counter list `census_list.py`
has 429 walls + markers, 350 instrumented, 0 install failures, 79 not instrumented (71 RW-core missing, 5 race-frame stops, 3 audio
stops: no pc_funcs entry). Classes: A 32, L 26, B 87, C 196, M 6, markers 3.

States on head 50a1fec43, class A (32 walls, 9,102 B):

| state | n | bytes |
|---|---|---|
| c4-bound | 15 | 1,750 |
| c4_unbound | 5 | 1,244 (0x004721e0 335 window calls, 0x004a842d 24, 0x0045ba10 4, 0x00404320 1, 0x004075a0 1) |
| PROVISIONAL | 4 | 1,140 (0x00563090, 0x0055cbf0, 0x004c3d90, 0x005a75b0) |
| source_not_c4 | 6 | 4,533 (0x00463640 94.3%, 0x005af8f0 90.8%, 0x0045efe0 89.8%, 0x004b42c0 89.0%, 0x004228f0 79.2%, 0x005c7330 29.3%) |
| no_row | 2 | 435 (0x005b7750, 0x005b7a90) |
| no_source | 0 | 0 |

Owner: 0x0045ba10 (class A) and 0x004b5750 (class C, 0 calls in 600 ticks on ref1) belong to orch/RACE-BIND-62.
[UNCERTAIN] 9 of the 15 c4-bound walls are stops in no plan (bound in renderframe, listed only in RwCore_Missing.cpp). Whether they
stop on the RFWA path is not known: UNCERTAIN_REGISTER.md line added.

## 2. Correction to NOTES_classA.md

The exe that deliverable 1 called "ddk_m62.exe, clean object build, 7bd07cba" was the clean VS2022 exe (`mashedmod/build/mashed_re.exe`).
The object build of the same clean build is `mashedmod/build/ddkobj/mashed_re_ddk.exe`. The claim "the clean object build crashes in the
race load" is withdrawn. NOTES_classA.md carries the correction (commit 422fcb67e).

## 3. Clean-build stop report (rule 45), RO_RFWA-c1: STOP REPORT, not a score

| item | value |
|---|---|
| record | commit 50a1fec43, exe ddkobj_clean_50a1fec43.exe sha256 f01993d481d220fe6cf25f039b2bf3c31d6c74f081c17d029bb1e02b077b46c6, **clean build** (fresh worktree) |
| object build | IDENTICAL 2597 / DIFFERENT 93 / not-in-map 54 / units linked 2591 (`ddkobj_summary_clean_50a1fec43.json`) |
| stack | RFWA (ROLOADRWCA with the ROAUDINIT knobs, MASHED_CODE_TRAP=1, + RACEFRAME + RENDERFRAME), non-MAP |
| code trap | mode 1, armed 0x0042F000..0x005CBFFF (413 pages) |
| race load | passes; race anchor at tick 300 (warp + 0), dn_warp 3 |
| stop | race-load stop **0x0045ba10** (caller 0x0045be90) inside the first call of the bound race frame 0x004111c0 (log lines 612-613) |
| race ticks completed | **0** |
| own-image data pages executable | no |

Not measured here: full-run and anchor-aligned compares, _rand count. Raw sha256: `RAW_SHA256_diag.txt`.

## 4. Diagnosis of the VS2022-exe AV (DIAG_clean_build_crash.md, items a-d)

(a) Writer: Rwl_StreamFindChunk+0xf5 `mov [ebp], edx` (vs2022 exe 0x00141695) = D3d9Render/RwWorldStream.cpp:112 `*lenOut = size`, the
port of 0x004cc5e0. lenOut = 0x001F53E8 = the return address of `call PortTop_Bound_0042a6b0` at 0x001F53E3 inside PortTop_Bound_00479330.
re/match/s06/0042a6b0.c calls `FUN_004b3d80(&DAT_0067e1a8)` with one argument. Match/PortTop_0042a6b0.cpp maps that name to the
three-argument Orig_004b3d80, whose 2nd and 3rd stack slots become lenOut and verOut. The original tail-jumps
(`mov [esp+4], 0x0067e1a8; jmp 0x004b3d80` at 0x0042a70c / 0x0042a714), so 0x004b3d80 reads the caller's 2nd and 3rd arguments.
All 11 original callers push three, and 9 of them push (x, 0, 0), 0x00479372 among them. In the object build, 0x0042a6b0 and 0x004b3d80
are DDK objects IDENTICAL to the original, so the zeros pass through.

(b) The target is the exe's own .text (PE RX, from 0x00011000), outside the B16 MapRange window and below nothing B17. The store hits a
return address at every call, so it faults on every VS2022 build. It is never silent.

(c) The race load reaches Rwl_StreamFindChunk through PORT-TOP-04F's binding of 0x004cc5e0 (Match/PortTop_RwStream04F.cpp:159-161).
That function parses chunks and is not a librw call, so L-124 does not route it. Path: PortTop_Bound_00426e10 -> 0x00479330 ->
0x0042a6b0 -> 0x004b3d80 -> binding 0x004cc5e0.

(d) This is a call-ABI mismatch, not a fixed-RVA write, so UNCERTAIN_REGISTER.md:142 / :159 do not apply.

Fix (to the stack worker, orch/RACE-BIND-62): a raceload binder rule giving the VS2022 compile of 0x0042a6b0 the forwarder
MatchS06_0042a6b0.cpp already has (`Orig_004b3d80(p0, 0, 0)`). It affects the VS2022 exe only.

## 5. Mapping arms (MAPPING ARM: unsourced calls returned 0; never evidence)

- m1 / m3 (s63 exe 2b9e9320) and m5 (clean object build f01993d4): anchor at tick 300, count returns of 0x0045ba10 (caller 0x0045be90)
  and 0x00418990 (caller 0x004111c0), then AV exe+0x2BEF4 read 0x18 = PortTop_Bound_004b4130+0x4 with param_1 = 0, through
  0x004b4140 -> 0x004b5260 -> 0x0041b4d0 -> race frame 0x004111c0 (`reached_walls_m3.tsv`).
  [UNCERTAIN] which count-returned stop leaves that NULL: UNCERTAIN_REGISTER.md line added.
- m2 / m4: the VS2022 exe (section 4).

## 6. Checks run

census_list / frame_census w2, w1, w3 (rc 0, 0 install failures). classify, wall_states, classA. Object build (Build OK, ddkobj summary as
above). Arms RO_RFWCCCMAP-m1..m5 (mapping) and RO_RFWA-c1 (trap 1). mashed_lock status before each build and arm (free). C: free 158 GB
at start.

Not done: class B/C tables (dropped by L0). The 0x0042a6b0 forwarder fix goes to the stack worker.

Frida: 16 new frida-<hash> folders in %LOCALAPPDATA%\Temp since the start of the row. Not deleted: they kept appearing after this row's
last Frida run, so they cannot be attributed to it.
