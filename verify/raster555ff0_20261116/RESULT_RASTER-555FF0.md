# RESULT RASTER-555FF0 (run 51, top-down row): BLOCKED, the frame route does not reach 0x00555ff0

Branch `orch/RASTER-555FF0` from `orch/integration` 6e84c6dea. Opus 5.5 medium, one attempt, claude2. No code change,
so no build, no ddkobj check and no game run on this branch. The runtime evidence is the HUDINIT-D frame-route logs
(same knob set, VS2022 and object builds). HUDINIT-D (a02f2f0de) was not cherry-picked: the generator change is not needed.

## 1. Verdict
On the frame route (`MASHED_ORIG_TOP=1 MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1`) nothing reaches 0x00555ff0. There is no
consumer to bring up, so no RwCore_ TU was added, no equiv.py verdict was run, and no body was called matched.
Self-test: not run (no exe change on this branch). Under the task's stop rule ("if the boot never reaches 0x00555ff0, say
so with the evidence and stop there") the row stops here.

## 2. Evidence: the only static path to 0x00555ff0
- `re/tools/xref.py 0x00555ff0`: callers = `0x00555910` only.
- `re/tools/xref.py 0x00555910`: callers = none. It is not called directly. 0x00555360 stores its address:
  `0x005554b0 mov dword ptr [0x913100], 0x555910` (re/match/s24/00555360.c:112).
- Byte scan of the anchored `MASHED.exe.unpatched` image for the dword 0x00913100: one hit, 0x005554b2 (the operand of
  that store). The dword 0x00555910: one hit, 0x005554b6 (the immediate of the same store). No other instruction or data
  word in the image holds either value. A scan of every dword 0x00912a24..0x0091320c finds no indexed table whose
  reference lands on 0x00913100 except the store itself.
- `re/tools/xref.py --string 0x00913100`: referenced only by 0x00555360.
- [UNCERTAIN] So the original reaches 0x00555910 only through a base+displacement read of 0x00913100 that the scan cannot
  see, or not at all. That claim rests on a static scan. Register line RASTER-555FF0-ORIG-REACH holds the test (Frida
  Interceptor count on 0x00555910 / 0x00555ff0 in the original through boot, menus, one race).

## 3. Evidence: what the frame route runs instead
- The game font load is 0x00427ca0 -> 0x00427880 (re/match/s06/00427ca0.c:61-69): `FUN_004cc230(2, 1, name)` opens a
  stream, `FUN_004cc5e0(stream, 0x199, 0, 0)` finds the chunk, `FUN_00554390(stream)` reads the font. That is the binary
  stream reader, not the text METRICS reader 0x00555910 (strings `METRICS1/2/3` at 0x00623ec4 / 0x00623eb8 / 0x00623eac).
- On the exe, 0x00555360 (Match/PortTop_00555360.cpp) stores the stand-in `PortTop_StandInNM_00555910` at 0x00913100.
  The stand-in writes `[ORIG_TOP] rva 0x00555910: stand-in, not run` the first time it is called.
- HUDINIT-D frame-route boots, 600 frames each, rc 0: `vs_frameT.log` and `ddk_frameT.log` show
  `0x00552b60 Rt2d open ... 0x00555360=1`, `reader 0x00913100=001C0CE0` (vs) / `001E6730` (ddk), and
  `0x00427ca0 ran: font 0x0067d838=...`, so the slot is filled and the font loads. The string `0x00555910` occurs
  0 times in both logs: the stand-in is never called.
- No source the exe compiles reads 0x00913100: `grep 00913100` over mashedmod/src and re/match finds only the store
  (re/match/s24/00555360.c:56,112) and the HiaLog print of the slot value (Match/PortTop_00552b60.cpp:102-103).

## 4. What stays open
- 0x00555ff0 itself: C2, match 81.9% (re/analysis/match_ledger.tsv:3316, REFUSED, 341 differing bytes). Not touched.
- 0x004cdd60: C2 79.2%. Not touched (it has no live caller on this path either).
- U-9803 (non-32-bit depth): not re-measured. Register line RASTER-555FF0-U9803.
- Recommendation: park the row until a screen or mode is found that loads a text-metrics font (the Frida count in
  RASTER-555FF0-ORIG-REACH settles whether one exists in the original). It does not block T1 on present evidence: the
  menu fonts load through 0x00554390.

## 5. Raw data (not committed), sha256
```
d59be9686394be82a1598fbe84c85152f47be84f3a253da7d51b6276516a3af1 D:/MashedWT/RASTER-555FF0_data/xref.txt
dfd3c9c90f0715f0bb511ac896a022e5d3a738f9abeb974fd99db7e37abe3f72 D:/MashedWT/RASTER-555FF0_data/bytescan.txt
29fdf38e34d2cee8f49828f2c5c05b95da83f13e67f6fa102a788ec3f5d2e60c D:/MashedWT/RASTER-555FF0_data/src_readers.txt
e26f4645ac0a73c5a554a89e7a30189ab0785d33f8dab772137d5c0a37a707d7 D:/MashedWT/HUDINIT-D_data/vs_frameT.log
146e4ad75666cc055bf836a407fdf47c89c14f1f10deb1dfea39603b899d9321 D:/MashedWT/HUDINIT-D_data/ddk_frameT.log
```
