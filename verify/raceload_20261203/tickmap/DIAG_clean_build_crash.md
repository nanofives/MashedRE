# RACE-TICK-MAP-62: the "clean object build crashes in the race load" report was the clean VS2022 exe (my error)

Record (rule 45): commit 50a1fec43, clean build in .worktrees\RACE-TICK-MAP-62 (fresh worktree, `set MASHED_DDKOBJ=1&& set
MASHED_NO_DEPLOY=1&& mashedmod\build.bat`, log D:\MashedWT\RACE-TICK-MAP-62_data\build_ddk.log). One build writes two exes:
- `mashedmod/build/mashed_re.exe` = the VS2022 exe, sha256 7bd07cba... (kept as exes/vs2022_clean_50a1fec43.exe + .map).
  Deliverable 1 (NOTES_classA.md) called this file "ddk_m62.exe, the clean object build". That was wrong.
- `mashedmod/build/ddkobj/mashed_re_ddk.exe` = the object build, sha256 f01993d4... (exes/ddkobj_clean_50a1fec43.exe + .map),
  ddkobj IDENTICAL 2597 / DIFFERENT 93 / not-in-map 54 / units linked 2591 (mashedmod/build/ddkobj/ddkobj_summary.json) = the head numbers.

## 1. Clean object build, trap-1 arm RO_RFWA-c1 (non-MAP stack RFWA, ROAUDINIT knobs): STOP REPORT, not a score

| item | value |
|---|---|
| exe | ddkobj_clean_50a1fec43.exe f01993d481d220fe6cf25f039b2bf3c31d6c74f081c17d029bb1e02b077b46c6, clean build of 50a1fec43 |
| code trap | mode 1, armed 0x0042F000..0x005CBFFF (413 pages), exe-data self-test ok |
| race load | **passes**: textures.txd and the rest of the course load run, race anchor at tick 300 (warp + 0), dn_warp 3 |
| stop | race-load stop 0x0045ba10 (caller 0x0045be90) inside the first call of the bound race frame 0x004111c0 (log lines 612-613) |
| race ticks completed | 0 |
| stop/trap lines | 2 (the stop), no AV |
| own-image data pages executable | no (B16 MapRange line 292: 15 own-image pages below the B17 pad at their section protection, 0 disagree) |

Same stop and same anchor as s63 (incremental exe 2b9e9320). The two object-build exes differ in layout (4,518,912 vs 4,519,936 bytes,
527,537 differing bytes) and give the same race-load result. Content equivalence of the two was not checked unit by unit.
Raw sha256: RAW_SHA256_diag.txt.

## 2. Cause of the VS2022-exe AV (m2 = m4), cited

- Writer: Rwl_StreamFindChunk+0xf5 = `mov [ebp], edx` at 0x00141695 (vs2022 map: Rwl_StreamFindChunk 0x001415a0), source
  mashedmod/src/mashed_re/D3d9Render/RwWorldStream.cpp:112 `if (lenOut) *lenOut = size;`, the port of RwStreamFindChunk 0x004cc5e0.
  edx = 0x001813C0 = the chunk size of textures.txd. ebp = lenOut = 0x001F53E8.
- 0x001F53E8 is the return address of `call 0x1f4380` (PortTop_Bound_0042a6b0) at 0x001F53E3 inside PortTop_Bound_00479330
  (0x001F5380). It is a stack slot, not a pointer anyone stored.
- Chain: PortTop_Bound_00479330 (VS2022, PROVISIONAL 0x00479330, re/match/s12/00479330.c:205 `FUN_0042a6b0(nm->texdic, 0, 0)`)
  pushes name, 0, 0 and calls PortTop_Bound_0042a6b0. In the VS2022 exe that is the VS2022 compile of re/match/s06/0042a6b0.c,
  which declares `int FUN_004b3d80(char *p0)` and calls it with ONE argument (`push [0x4175cc]; call 0x18e1e0` at 0x001F43E3).
  mashedmod/src/mashed_re/Match/PortTop_0042a6b0.cpp maps FUN_004b3d80 straight to Orig_004b3d80, a three-argument body (re/match/s18/004b3d80.c:
  `FUN_004cc5e0(iVar1, 0x23, param_2, param_3)`). Its param_2 slot is PortTop_Bound_0042a6b0's return address (0x001F53E8), and
  its param_3 slot is 0x0042a6b0's own argument (the name pointer). Orig_004b3d80 passes them to RwStreamFindChunk as lenOut / verOut.
- Original: 0x0042a6b0 ends `pop edi; pop esi; mov [esp+4], 0x0067e1a8; jmp 0x004b3d80` (0x0042a70a..0x0042a714), a tail jump.
  0x004b3d80 therefore reads the 2nd and 3rd arguments of 0x0042a6b0's caller. All 11 original callers push three arguments.
  0x00479372 pushes (edi, 0, 0). 0x0040bbcd, 0x0040bbe5, 0x0040bbf8, 0x0040bc0b, 0x0041a0c3, 0x0041cb1c, 0x00427d36 and 0x0045bb2c push (x, 0, 0).
  0x0041b47e uses stack slots stored before the call, and 0x004204c0 pushes (ecx, esi, esi).
- Object build: 0x0042a6b0 and 0x004b3d80 link as DDK objects, IDENTICAL to the original (mashedmod/build/ddkobj/BYTECHECK.tsv).
  So the tail jump forwards 0x00479330's 0, 0, and the write is skipped. RO_RFWA-c1 passes this point.
- Not a fixed-RVA write: the target is the exe's own .text (0x00011000 and up, PE RX). The B16 MapRange window is 0x00420000+0x60000,
  and the B17 pad starts at 0x0042F000, so UNCERTAIN_REGISTER.md:142 / :159 are not involved. The store faults on every VS2022 layout
  where the 2nd slot holds a code address, which is the case at every call (it is always the return address). It is never silent.
  The verOut write, into the caller's name string, was never reached.
- Why a top-down race load calls Rwl_StreamFindChunk: it is the exe body bound for RwStreamFindChunk 0x004cc5e0 by PORT-TOP-04F
  (Match/PortTop_RwStream04F.cpp:159-161, `PortTop_RwStreamFindChunk_004cc5e0` -> `D3d9Render::Rwl_StreamFindChunk`). It is a port
  of 0x004cc5e0 that parses chunks only, not a librw call, so L-124 does not route it. Path: course load PortTop_Bound_00426e10 (RO_RFWCCCMAP-m2.log line 509)
  -> 0x00479330 -> 0x0042a6b0 -> 0x004b3d80 -> binding 0x004cc5e0 -> Rwl_StreamFindChunk.
- Fix (not made in this row): give the VS2022 compile of 0x0042a6b0 the forwarder MatchS06_0042a6b0.cpp already has
  (`Orig_004b3d80(p0, 0, 0)`, a declared deviation). That is exact for the 9 original callers that push (x, 0, 0), including 0x00479372.
  PortTop_0042a6b0.cpp is generated (re/tools/bind/state/raceload/newfiles.txt), so the change is a raceload binder rule. That is
  raceload bind state, owned by the stack worker (rule 39). It affects only the VS2022 exe, not the scored object build.

## 3. Mapping arm on the clean object build, MAPPING ARM (unsourced calls returned 0): RO_RFWCCCMAP-m5

Same as m1 / m3 on the s63 exe: the anchor at tick 300, count returns of 0x0045ba10 and 0x00418990, then AV exe+0x2BEF4 read 0x18
= PortTop_Bound_004b4130+0x4 (DDK object of 0x004b4130: `FUN_004b40c0(*(int *)(param_1 + 0x18), param_2)`, re/match/s18/004b4130.c)
with param_1 = 0. Stack (ddkobj map): 0x004b4140 +0xc, 0x004b5260 +0x21, 0x0041b4d0 +0x25 (PortTop_Bound_0041b4d0), 0x004111c0 closure
(FUN_0040feb0 +0x20f), 0x00492d30. [UNCERTAIN] which count-returned stop leaves the NULL that 0x004b5260 receives. This is a
mapping-arm artifact, not evidence.
