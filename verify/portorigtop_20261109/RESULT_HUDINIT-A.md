# RESULT HUDINIT-A (2026-11-10): GREEN, the Rt2d open 0x00552b60 runs on exe bodies under MASHED_ORIG_TOP with RWMOD

L2 worker `cmwb4f8nh18ymsc1bf03upqca` for lead `cmw7xu1960f37p41557tefpnd`, L-111 step 1, chain 1 of the PORT-OT-HUDINIT
split (A = Rt2d open, B = brushes + the 0x00427ca0 swap, C = font read). Branch `orch/HUDINIT-A` from orch/integration
`05ea6cb1e`. Lead decisions for this row: the whole 0x00427ca0 body runs only with `MASHED_ORIG_TOP_RWMOD=1` (a selector
like 0x00555830's), and the Rt2d dictionary binds to `rw::TexDictionary` (no second RW 3.x-layout dictionary).

## Verdict

With `MASHED_ORIG_TOP=1 MASHED_ORIG_TOP_RWMOD=1` the Rt2d open 0x00552b60 runs at 0x00427ca0's call point in the matched
0x00402750 (`00402750.c:137`). All six init callees return 1, and 0x00552a60 returns 0, the result for camera 0, which is
what 0x00427ca0 passes. The rest of 0x00427ca0 stays the stand-in until HUDINIT-B. Without RWMOD nothing changes: the
stand-in alone.

`knob_on_rwmod.log`:
- :245 `rva 0x00427ca0: RWMOD on: its first call, the Rt2d open 0x00552b60(0), runs`
- :246-253 seven `RwFreeListCreate` headers (below) and `RwTexDictionaryCreate() -> rw::TexDictionary::create 090384C0`
- :254 `Rt2d open(camera 0x00000000) ran: 0x00557250=1 0x005540d0=1 0x00556d20=1 0x00555360=1 0x005571e0=1 0x00552c10=1 0x00552a60=0`
- :255 freelists `0x00912a00=007DC7E8 0x00912a08=007DC7A0 0x00912a14=007DC7C4 0x00912a24=007DC77C 0x00912a2c=007DC81C 0x00912a34=007DC864 0x00912a38=007DC840`, buffers `0x00912a04` / `0x00912a28` non-zero
- :256 path `0x00912a0c` = `"fonts\"` (cap 81), dictionary `0x00912a1c = 0x00912a20 = 090384C0`, reader `0x00913100` = the 0x00555910 stand-in
- :257 matrix stack `0x00912a84[0]` non-zero, depth 0, `0x00912a44` flags `00020003`, `0x00912c0c = 0`, index table `0x00912700[6..11] = 4 6 7 4 7 5`
- :830 at AppDestroy, the matched 0x00427620 destroys that dictionary: `RwTexDictionaryDestroy(0x090384C0) -> rw::TexDictionary::destroy`. It has one owner, librw, from create to destroy.
- :994 `WinMain 0x00492370 returned 0 after 3000 frames`

The freelist headers match the original's arguments and the RW header rule. Entry size is rounded to the alignment:
0x78 at alignment 0x10 gives 0x80. Entries per block come from the seeded `.data` words: 0x20 / 0x20 / 0x20 / 8 / 8 /
0x10 / 0x20.

## What changed

### Exe bodies (all exe-only, `#ifdef MASHED_STANDALONE`, reached only from the RWMOD selector)

| rva | name | exe body | source | evidence |
|---|---|---|---|---|
| 0x00552b60 | FontSys_InitSeq (Rt2d open) | `Orig_00552b60`, entry `PortTop_FontSysInit_00552b60(camera)` | re/match/s24/00552b60.c | 100%, 45 B BYTE-IDENTICAL |
| 0x00557250 | FontSys_InitDataPools | `Orig_00557250` | re/match/s24/00557250.c | 100%, 83 B BYTE-IDENTICAL |
| 0x005540d0 | FontCanvas_Init | `Orig_005540d0` | re/match/rwl04/005540d0.c | 100%, 122 B BYTE-IDENTICAL |
| 0x00553f40 | FontGlyph_UploadData | `Orig_00553f40` | re/match/rwl04/00553f40.c | 100%, 205 B BYTE-IDENTICAL |
| 0x00556d20 | FontSys_InitBuffers | `Orig_00556d20` | re/match/rwl05/00556d20.c | 100%, 73 B BYTE-IDENTICAL |
| 0x005571e0 | FontSys_InitFontPool | `Orig_005571e0` | re/match/s24/005571e0.c | 100%, 49 B BYTE-IDENTICAL |
| 0x00552c10 | FontSys_InitRenderState | `Orig_00552c10` | re/match/s24/00552c10.c | 100%, 254 B BYTE-IDENTICAL |
| 0x00552750 | FontCtx_ResetTransform | `Orig_00552750` | re/match/s24/00552750.c | 100%, 238 B BYTE-IDENTICAL |
| 0x00552a60 | FontSys_SetActiveCamera | `Orig_00552a60` | re/match/s24/00552a60.c | 100%, 236 B BYTE-IDENTICAL |
| 0x00552b50 | FUN_00552b50 | `Orig_00552b50` | **new** re/match/s24/00552b50.c | 100%, 6 B BYTE-IDENTICAL, relocheck OK 1/1 |
| 0x004cc9e0 | thunk_FUN_004cc820 | `Orig_004cc9e0` | re/match/rwl01/004cc9e0.c | 100%, 5 B BYTE-IDENTICAL |
| 0x004cc820 | RwFreeListCreate | `PortTop_RwFreeListCreate_004cc820` | port body | source is 74.5%, does not run |
| 0x00555360 | FUN_00555360 | `PortTop_Port_00555360` | port body | source is 94.4%, does not run |
| 0x005c4ad0 | FUN_005c4ad0 | `PortTop_Port_005c4ad0` | port body | source is 96.7%, does not run |
| 0x004c5890 | RwTexDictionaryCreate | `MashedRw_TexDictionaryCreate_004c5890` (LibRw/RwApiBind.cpp) | librw binding | `rw::TexDictionary::create` |

`match.py --bytes` on this tree for each source above. No re/match source was edited, so no `#ifndef MATCH_PORT` guard
was needed. The one new source is 0x00552b50.

Three named stand-ins, each logging its first call and returning 0 (Match/PortTop_StandInsHIA.cpp). None of them runs on
this path:
- 0x00555910, the font-file reader. 0x00555360 stores its address at 0x00913100 and does not call it. Its source is 100%,
  but its callees are chain C.
- 0x005c4c60 (93.0%). 0x00553f40 calls it only for a node with a non-zero count at +0x4, and the 0x005540d0 node has 0.
- 0x0055deb0 (no source). 0x00553f40 reads it only for +0x4 == -1, inside a test that needs +0x4 != -1.

0x004d7ff0 (matched, PORT-OT-RENDER) and the 0x004d8480 stand-in (PORT-TOP-04C) are reached only on a failed malloc in
0x005c4ad0. 0x005c4d30 (matched, PORT-OT-HUD-2) sits on the dead branch of 0x00553f40.

### Why three port bodies and not the near-match sources

L-115 allows a near-match body only when its residual is the SIB base/index order. None of these three is in that class:
- **0x004cc820**, 74.5%. The lead ruled it out by name. The port body binds onto the exe freelist, the one RwGlobals
  +0x118 / +0x11c implement under RWMOD: one allocation per entry, entry size at header +0x0 and alignment at +0xc. It
  writes the header the way the decompiled source does: +0x0 rounded entry size, +0x4 entries per block, +0x8 bitmap
  bytes, +0xc alignment, +0x10 empty block list, +0x18 = 3 for a caller's header (2 for its own). Two declared
  deviations, neither with a reader on this path:
  - no block preallocation;
  - no link into the global freelist list DAT_007d45cc. 0x007d45cc is BSS (past `.data`'s 0x4d000 raw bytes from
    0x005ea000) and no exe code writes it. The original links through `*(head + 4)`, which would be a null read here.
- **0x00555360**, 94.4%. The residual is the three failed-check returns: the original ends each with its own `jne` /
  `ret`. The port body is the decompiled text statement for statement.
- **0x005c4ad0**, 96.7%, ops 100%. The residual is 12 bytes of register choice. The port body is the decompiled text
  statement for statement.

### The tail-call argument

0x00552b60 ends `jmp 0x00552a60` at 0x00552b88 (capstone on `original/MASHED.exe.unpatched`), so 0x00552a60 receives
0x00552b60's own argument. The matched source declares neither argument. The entry `PortTop_FontSysInit_00552b60(camera)`
keeps the camera, and the 0x00552a60 forwarder passes it on. 0x00427ca0 passes 0 (`re/match/s06/00427ca0.c`).

### RwGlobals: the record's own slots from the first install

0x00427ca0 runs before piece 4 (`00402750.c:137` against `:159`), and RWMOD used to register its slots only after piece
4. LibRw/RwApiBind.cpp now has `RegisterRwEarlySlots()`. It registers the string slots (+0xc4..+0xfc) and the freelist
alloc / free (+0x118 / +0x11c) at every install under RWMOD, the first one included. These are fields of the record,
not module offsets. The module offsets and headers (`RegisterRwModules`) still wait for the B15 device, as before.

### Seed: nine `.data` words the chain reads

The exe's pad is zero-filled. Before this change the first RWMOD boot read 0 at 0x00623e8c / 0x00623f60 and copied `""`
as the path. Nine inventory rows were added to `verify/portstate_20261108/SEED_CANDIDATES.tsv`, all `exe=origtop`:
- 0x00623e8c / 0x00623e90 (read by 0x005540d0)
- 0x00623e94..0x00623ea0 and the string at 0x00623ea4 (7 B, read by 0x00555360)
- 0x00623f60 / 0x00623f64 (read by 0x00556d20)

0x00623f68..0x00623f7c were already seeded by PORT-OT-SEED-2. `Compat/PortStateSeed.inc` was regenerated with
`re/tools/gen_portstate_seed.py`: 268 entries, 3,182 B, FNV-1a 0x4178cb99. `--check`: OK, binary checked.

### Call site

In the matched 0x00402750 (Match/PortTop_00402750.cpp), `FUN_00427ca0` binds to `PortTop_00402750_Call00427ca0`
(Match/PortTop_00552b60.cpp):
- RWMOD on: `PortTop_FontSysInit_00552b60(0)`, then `PortTop_StandIn04E_00427ca0`.
- RWMOD off: the stand-in only.
- Both paths log. HUDINIT-B replaces the selector with the 0x00427ca0 body behind the same knob.

### Owner of the shared state

This chain is the only writer, in the exe, of the Rt2d globals 0x00912500..0x0091320c and of the freelist headers
0x007dc77c..0x007dc887. The hand code only reads them:
- Frontend/BatchAA_s1.cpp 0x00552840 reads the stack at 0x00912a84 / depth 0x00912b04. It writes 0x00912bd8 / 0x00912bec
  the way 0x00552750 does.
- Frontend/BatchAA_s6.cpp 0x00556cd0 reads 0x00912a20.

The one other writer, `SetDat00912a20` (0x00556cc0), is a 0x00427ca0 callee, so it belongs to chain B. In the exe, the
hand menu measure (`MatchS06_004282a0`) uses its own cells (`g_menuBa_FontCell` / `g_menuBa_DivCell`, `exe_main.cpp:3575`),
not 0x0067d830 / 0x0067d838. The dictionary is librw's, as stated above.

### Trackers

- 0x00552b50 had no hooks.csv row. A row was inserted at C1 by xref (re-classify):
  - 0x00552a60 compares camera +0x1c with this address and stores it there, keeping the old value at 0x00912c58;
  - subsystem `hud`, as 0x00552a60.
  - Then `c4_reclass.py batch --apply`: `[1/1] 0x00552b50 match PASS byte-identical 6 B, relocheck OK`, C1 -> C4, one
    CHANGELOG line.
- rva-lint: three new CROSS-TARGET pairs against the .asi-only hand bodies, each with `// RVA-LINT: ORIGTOP-ONLY` and a
  tagged allowlist line: 0x00552750 (HUD/TextCluster.cpp), 0x00552b60 and 0x00552c10 (HUD/FontCtx.cpp).

## Acceptance

Machine rules:
- Every build ran from a loop that waited until `mashed_lock.py status` showed no PRIORITY-HOLD / SOLO and no held
  priolinger lock with a live pid. The first build waited about 20 min behind merge-train `20261110_172333`.
- Every launch was `test-slot bash -c 'py -3.12 <orch-wt>/re/orchestrator/mashed_lock.py run --label HUDINIT-A[-gates] -- ...'`.
- Roots: `D:/MashedWT/HUDINIT-A_root` (boots, captures) and `_rootA` (gates), `original` = junction to
  `D:/MashedWT/PORT-TOP-04J_rootK/original`. `A4_OUT` = `D:/MashedWT/HUDINIT-A_data/arms`, created beforehand.

| check | result |
|---|---|
| syntax | `cl /Zs /EHa /W3 /O2 /std:c++17 /DMASHED_STANDALONE` on the 15 new and 1 edited Match TU: no error |
| build (`MASHED_NO_DEPLOY=1`) | `=== Build OK ===`, `.asi NOT deployed`. Tested exe sha256 `5c59199bb9a42922e91b61ba148e240d164764b10975c8d9b5ed953a9f6543c3`. The final build (one comment line moved in PortTop_00553f40.cpp so the port scan reads the self-`#define`) is `84bf41800f51cc92760fe45fa785150e435adf4ccb2dc634cbead1ecf96fac6b`: `.text`, `.data`, `.rsrc`, `.reloc` byte-identical to the tested exe, `.rdata` 2 bytes (0x0029b078..79, the link stamp) |
| knob-ON boot, RWMOD off (`knob_boot.py knob_on_1 <root> 300 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=3000`) | `exited rc=0 (0x00000000) after 52.2 s`. :245 `rva 0x00427ca0: RWMOD off: stand-in only`, :246 the 04E stand-in line, no other HUDINIT-A line |
| knob-ON boot, RWMOD on (same + `MASHED_ORIG_TOP_RWMOD=1`) | `exited rc=0 (0x00000000) after 52.4 s`, lines in the Verdict |
| 12 captures, RWMOD off (`CAPFLAKE_DATA=<data> CAPFLAKE_ROOT=<root> capflake_runs.py nav1 OFF@dflt ON@dflt OFF@dflt ON@dflt`) | 4/4 `rc=0 pinned pos=55 hash=28538c74 class=E eqE=12`. ON logs: `RWMOD off: stand-in only` |
| 12 captures, RWMOD on (arm `nav_rwmod`, `MASHED_ORIG_TOP_RWMOD=1` in every run's env) | 4/4 `rc=0 pinned pos=55 hash=28538c74 class=E eqE=12`. Both ON logs carry the full `Rt2d open ... ran` line and `WinMain 0x00492370 returned 0 after 578 frames` |
| walk_04 | `ba34030d1b7e2fe4` in all 8 runs. No other capture moved (eqE=12 in every run) |
| G-CTRL (H_DEF) | `8284be46 / 67931834 / 31fe043e` = merge_train.json `gctrl.ref` |
| B (K0 / K1 / K26) | `1d5bf4f9` x3 = `b.ref` |
| rva-lint | `OK -- no NEW duplicate bodies (37 known)`, ORIGTOP-ONLY 35 (orch/integration 05ea6cb1e: 32) |
| seed | `gen_portstate_seed.py --check`: OK, 268 entries |

The default path is untouched: every new TU is reached only from the RWMOD selector on the MASHED_ORIG_TOP path, and
`RegisterRwEarlySlots` runs only under RWMOD in an installer that runs only on that path. The seed's nine new entries are
written on every exe run, and G-CTRL / B above are unchanged with them.

## BINDINGS and the port column

`verify/portorigtop_20261109/update_bindings_hudinit_a.py`:
- Base chain: `update_bindings_powerupinit_a.py`, then the RENDER-2 FIXED rows (`update_bindings_otrender2.py`), which no
  other updater chains. powerupinit_a alone leaves the five RENDER-2 rows (0x00475a00, 0x00475d90, 0x00490000,
  0x0041a980, 0x0048ff20) at their pre-RENDER-2 values.
- `--check-base`, run with orch/integration's Match/PortTop_00402750.cpp in place: `base chain reproduces BINDINGS.tsv
  byte for byte: True`. top04e re-reads that file's `#define`s, and this step renames the 0x00427ca0 one, so its FIXED
  rows set 0x00427ca0 back to `stand-in` with the selector named.
- Then 19 FIXED rows and 4 APPEND notes: 495 rows (477 before, +18), matched 218 -> 229, port 45 -> 48, bound 43 -> 44,
  stand-in 73 -> 76 (0x005c4c60, 0x0055deb0, 0x00555910; 0x00427ca0 stays a stand-in).

`backfill_exe_file.py` (old value changed: 0) and `backfill_port.py` on the final build: `none=5099 body=552
called=505`. orch/integration has `none=5109 called=494 body=552`.
- 10 rows none -> called: 0x00552b60, 0x00557250, 0x005540d0, 0x00553f40, 0x00556d20, 0x005571e0, 0x00552c10,
  0x00552750, 0x00552a60, 0x004cc9e0.
- The new row 0x00552b50 is called (static reachability through 0x00552a60. It runs only for a non-zero camera).
- The three port bodies and the librw binding carry no `// 0x` body tag and stay `none`. This follows the earlier port
  and bound rows (0x004b3eb0, 0x0047b9b0, the RwApiBind bindings).

## Left for HUDINIT-B / -C

- B: the brushes 0x00556d70 / 0x00557110 / 0x00556e90 and the 0x00427ca0 body behind the same selector. The brush list
  DAT_00912a00 (header 0x007dc7e8, entry 0x80) now exists. 0x00556cc0 overwrites 0x00912a20 there, so the Rt2d's own
  dictionary 0x00912a1c is then destroyed only by the Rt2d close 0x00552b90, which is still a stand-in. That is a leak at
  exit, not a double destroy.
- C: the font read 0x00427880 -> 0x00554390 (33.5%) and the reader 0x00555910, then 0x00553e80. Ghidra on claude3.

## Raw files (D:/MashedWT/HUDINIT-A_data, not committed)

| file | sha256 |
|---|---|
| build.log (final build) | 77be077989580670074e23047a71865dc194f18a9aa1da35d8cb2596e380eaee |
| knob_on_1.log | b1ab37b5a6bb97fbcf48b3989b1f1db014b91a90c49e3166a8ae2160a405e35b |
| knob_on_rwmod.log | 196faa7cc754368e0b46a697ab13ea961e63f9abe05bc8d42a8cdb977fd581cb |
| runs.tsv (both capture arms) | f560646e9825f27b38517ec0c4d851cd17931fc8944763b7fbaa1d1204796438 |
| cap_nav1.out | bd6e4286ac2414f46bf8ccdfe5a0f0e4d8aef77d55ecbd34c31b70893b6c9669 |
| cap_rwmod.out | a7a4fae55f62ea027ad3e26c0b6bc2577d32b547b696bef203d82d36527cabef |
| nav1/r01_OFF_pindflt.log | c59ce9cad456d5d4caa52889bb3ffc7974078a02b8e69d0c4db888476873319b |
| nav1/r02_ON_pindflt.log | bbc29841c20d6977d813bd1b701757270353dd0c2c8528b23b8a968cef23e1d8 |
| nav1/r03_OFF_pindflt.log | 7c36e66baf57ea9c1688fad2344325cb81da5c7ce1e5f3abf5566072756ae884 |
| nav1/r04_ON_pindflt.log | 562f04292cbca11c4e5ac02bfc08ee248a07dfa826087301e29d9e40bcee58b0 |
| nav_rwmod/r01_OFF_pindflt.log | c4a70ac89d6c46010a5961bee0af4bff2d1942b345fd2a3a2b7c8fa0d856ef12 |
| nav_rwmod/r02_ON_pindflt.log | 864a3ac73aa99734091bcdb52aa11076764c193da085a36e2ad9478112de3694 |
| nav_rwmod/r03_OFF_pindflt.log | d9194b55cc584b574be993d2b1ab72f8acf1868ec1e19f1bfd619d0ec0e77a7e |
| nav_rwmod/r04_ON_pindflt.log | 9631a728902b6441ec602e64658cf2c4547ab178489caaf3bb7ade13900cfa00 |
| nav1/r0{1..4}_*/walk_04_colourselect.bmp, nav_rwmod/r0{1..4}_*/walk_04_colourselect.bmp | ba34030d1b7e2fe4... (all eight equal) |
| gates_run.log | 5668b000bea45f1388ec1c01cd18a5c06727ec9ab513ebf51c55e922c55e917d |
| arms/H_DEF.step.csv | 8284be46b3c692f3ba129f252367b5f5097eef9e39bc49a1be6514e4d33b6198 |
| arms/H_DEF.gates.csv | 6793183492e0c0822570ad71254f9fdf27568b77c81a25c56347f1616863d58c |
| arms/H_DEF.ptrace.log | 31fe043e261d2df943fa3dd5688b74da4e8329eb00ea87f090539bb7e854c5e3 |
| arms/B_DEF_K0.step.csv, B_DEF_K1.step.csv, B_DEF_K26.step.csv | 1d5bf4f980bf7eb48ac98211f4fb50ff58a04d1ad408d18695d79ddd8fcf8457 (all three) |
