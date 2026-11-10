# RESULT HUDINIT-A (2026-11-10): GREEN, the Rt2d open 0x00552b60 runs on exe bodies under MASHED_ORIG_TOP with RWMOD; two near-match callees on stand-ins pending an L-115 ruling

L2 worker `cmwb4f8nh18ymsc1bf03upqca` for lead `cmw7xu1960f37p41557tefpnd`, L-111 step 1, chain 1 of the PORT-OT-HUDINIT
split (A = Rt2d open, B = brushes + the 0x00427ca0 swap, C = font read).

Branch `orch/HUDINIT-A`: cut from orch/integration `05ea6cb1e`, then **rebased onto orch/integration `3f1efb22b`**
(POWERUPINIT-B, PORT-OT-TRIPOOL and REFILE-4B3FC0 merged in between). The rebase had two conflicts:
`re/analysis/CHANGELOG.md` took both entry blocks, newest first, and BINDINGS.tsv was regenerated on TRIPOOL's chain.

Lead decisions for this row:
- the whole 0x00427ca0 body runs only with `MASHED_ORIG_TOP_RWMOD=1`, behind a selector;
- the Rt2d dictionary binds to `rw::TexDictionary`.

L0 ruling (2026-11-10, after the first pass): no hand body written from disassembly or decompiled text runs on the knob
path. A near-match source runs only with an L-115 proof of a class L0 has accepted, and the only accepted class is SIB
base/index order. The first pass ran port bodies for 0x00555360 and 0x005c4ad0, so this pass replaces them:
- byte match tried, not reached;
- L-115 proofs written below, both in new classes;
- logging stand-ins run until L0 rules.

0x004cc820 stays a **binding** per the same ruling.

Every result below is from the final tree (data `D:/MashedWT/HUDINIT-A_data3`, exe `5a6a7be7`). The two earlier passes
gave the same capture and gate verdicts and are not cited: `_data` (pre-rebase, port bodies) and `_data2` (rebased, port
bodies).

## Verdict

With `MASHED_ORIG_TOP=1 MASHED_ORIG_TOP_RWMOD=1` the Rt2d open 0x00552b60 runs at 0x00427ca0's call point in the matched
0x00402750 (`00402750.c:137`) and completes:
- 0x00557250, 0x005540d0, 0x00556d20, 0x005571e0 and 0x00552c10 return 1.
- The 0x00555360 stand-in returns 0.
- 0x00552a60 returns 0, the result for camera 0, which is what 0x00427ca0 passes.

The rest of 0x00427ca0 stays the stand-in until HUDINIT-B. Without RWMOD nothing changes: the stand-in alone.

`knob_on_rwmod.log`:
- :245 `rva 0x00427ca0: RWMOD on: its first call, the Rt2d open 0x00552b60(0), runs`
- :246-248, :250, :252 five `RwFreeListCreate` headers (below)
- :249 `rva 0x005c4ad0: stand-in, not run`
- :251 `rva 0x00555360: stand-in, not run`
- :253 `Rt2d open(camera 0x00000000) ran: 0x00557250=1 0x005540d0=1 0x00556d20=1 0x00555360=0 0x005571e0=1 0x00552c10=1 0x00552a60=0`
- :254 freelists `0x00912a00=007DC7E8 0x00912a24=007DC77C 0x00912a2c=007DC81C 0x00912a34=007DC864 0x00912a38=007DC840`, buffers `0x00912a04` / `0x00912a28` non-zero. `0x00912a08 = 0x00912a14 = 0`: the 0x00555360 stand-in.
- :255 path / dictionary / reader 0: the 0x00555360 stand-in.
- :256 matrix stack `0x00912a84[0]` non-zero, depth 0, `0x00912a44` flags `00020003`, `0x00912c0c = 0`. The index table `0x00912700` stays 0 (0x00555360).
- :1056 `WinMain 0x00492370 returned 0 after 3000 frames`

The freelist headers match the original's arguments and the RW header rule. Entry size is rounded to the alignment:
0x78 at alignment 0x10 gives 0x80. Entries per block come from the seeded `.data` words: 0x20 / 0x20 / 0x20 / 8 / 0x20.

### What the two stand-ins cut

- **0x00555360:** the font freelists (0x00912a08 for 0x144-byte entries, 0x00912a14 for 0xc-byte entries), the path
  buffer 0x00912a0c / cap 0x00912a10 ("fonts\\"), the index table 0x00912700, 0x00912a18, the dictionary 0x00912a1c /
  0x00912a20 (so 0x004c5890 is not reached), 0x0091325c / 0x00913260, and the font-file reader pointer 0x00913100.
  - Nothing else in chain A reads those.
  - Chain B (0x00556cc0 overwrites 0x00912a20) and chain C (the font read allocates from 0x00912a08 and uses the path
    and the reader) need them.
  - With 0x00912a20 = 0, AppDestroy's matched 0x00427620 skips its RwTexDictionaryDestroy.
- **0x005c4ad0:** the canvas node's list. The matched 0x00553f40 takes its `return 0` branch on both calls from
  0x005540d0 and leaves the node at {+0x0 = 0, +0x4 = 0}. A matched 0x005c4ad0 would give +0x0 = a list and +0x4 = -1.
  0x005540d0 still returns 1.

## L-115 proofs (both are new classes: run the stand-in until L0 rules)

Instructions are from `original/MASHED.exe.unpatched` (capstone) and `match.py --show` on the recorded DDK
(13.00.9176 / 13.00.9178, `/O2 /Ob1 /G5`).

### 0x005c4ad0 (re/match/s28/005c4ad0.c, 96.7%, ops 100%, 61/61 instructions, 12 differing bytes)

Only one region differs, the second error report, `FUN_004d7ff0(0x80000013, count * size)`:

| original | DDK 9176 |
|---|---|
| 0x005c4b57 `8b 56 08` mov edx, dword ptr [esi + 8] | mov dword ptr [esp + 4], 1 |
| 0x005c4b5a `c7 44 24 04 01 00 00 00` mov dword ptr [esp + 4], 1 | mov edx, dword ptr [esi + 0xc] |
| 0x005c4b62 `0f af 56 0c` imul edx, dword ptr [esi + 0xc] | imul edx, dword ptr [esi + 8] |

The rest is byte-identical, relocations masked. Why they compute the same:
- Both read the same two dwords of the 0x10-byte header the function itself allocated and filled (+0x8 = 0x14, +0xc =
  param_1). Neither read can fault, alias or have a side effect.
- Two-operand `imul r32, m32` keeps the low 32 bits of the product, and that is commutative. edx ends the same.
- The flags `imul` sets (CF / OF) are not read before the next flag-setting instruction: the next three instructions
  are `push edx`, `push 0x80000013`, `call 0x004d7ff0`.
- The `[esp + 4] = 1` store moves across the load and touches neither esi's header nor edx.

So both write the same memory and reach the call with the same registers and the same stack. This runs only when the
second malloc fails.

Byte match tried in this step, none reached it:
- the swapped source order;
- casts on either operand;
- a struct view of the header;
- a comma rvalue;
- a hoisted product (82.0%).

The source header records 148 permuter compiles that did not move it either. Class: **commutative operand order of
one integer multiply**.

### 0x00555360 (re/match/s24/00555360.c, 94.4%, 89/90 instructions)

Two differing regions:

1. **The three failed-check returns.**
   - Original: 0x0055538d `75 01` jne 0x555390 / 0x0055538f `c3` ret, after `test eax, eax` on the 0x004cc9e0 result
     stored to 0x00912a08; 0x005553ba `75 01` / 0x005553bc `c3` after the 0x00912a14 store; 0x005553da `75 01` /
     0x005553dc `c3` after the malloc stored to 0x00912a0c.
   - DDK 9176: the first two are `je <shared>`, and the third falls into one shared `xor eax, eax / ret`.
   - On each of those paths eax = 0. The original returns the tested zero in eax, ours zeroes eax: the same value.
     esp, esi (not pushed yet at those points) and every store (the global is written before the test in both) are
     the same, and nothing else runs between the test and the `ret`.
2. **One store pair in the index loop.**
   - Original: 0x00555467 `66 89 70 fe` mov word ptr [eax - 2], si before 0x0055546b `66 89 08` mov word ptr [eax], cx.
   - DDK 9176: the [eax] store first, then the [eax - 2] store.
   - The two stores write the 2-byte slots eax - 2 and eax, which do not overlap. The loop holds no read of memory
     between them. si and cx are not changed between them. So the memory after the pair is the same.

The source header records the byte-match attempts already made: return-the-tested-global, a result variable,
else-chains, a pointer return type, game flags, a 60-order store sweep and 260 permuter compiles. Classes:
**return-block layout with an equal eax** and **order of two stores to non-overlapping addresses**.

## What changed

### Exe bodies (all exe-only, `#ifdef MASHED_STANDALONE`, reached only from the RWMOD selector)

| rva | name | exe body | source / kind | evidence |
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
| 0x004cc820 | RwFreeListCreate | `PortTop_RwFreeListCreate_004cc820` | **binding** onto the exe freelist (L0 ruling) | source 74.5%, does not run |
| 0x00555360 | FUN_00555360 | `PortTop_StandInHIA_00555360` | stand-in | 94.4% source, L-115 proof above |
| 0x005c4ad0 | FUN_005c4ad0 | `PortTop_StandInHIA_005c4ad0` | stand-in | 96.7% source, L-115 proof above |
| 0x005c4c60 | FUN_005c4c60 | `PortTop_StandInHIA_005c4c60` | stand-in, not reached | 93.0%. 0x00553f40 calls it only for a non-zero count |
| 0x0055deb0 | FUN_0055deb0 | `PortTop_StandInHIA_0055deb0` | stand-in, not reached | no source. 0x00553f40 reads it only for +0x4 == -1, inside a test that needs +0x4 != -1 |

`match.py --bytes` on this tree for every matched source above. No re/match source was edited, so no `#ifndef MATCH_PORT`
guard was needed. The one new source is 0x00552b50. 0x005c4d30 (matched, PORT-OT-HUD-2) sits on 0x00553f40's dead
branch. `MashedRw_TexDictionaryCreate_004c5890` (LibRw/RwApiBind.cpp, `rw::TexDictionary::create`) is kept for
0x00555360 and is not reached while that is a stand-in.

**0x004cc820, the binding.** It binds onto the exe freelist, the one RwGlobals +0x118 / +0x11c implement under RWMOD
(one allocation per entry, entry size at header +0x0, alignment at +0xc). It fills the header fields that allocator
reads, in the layout of re/match/rwl01/004cc820.c:
- +0x0 rounded entry size, +0x4 entries per block, +0x8 bitmap bytes, +0xc alignment, +0x10 empty block list;
- +0x18 = 3 for a caller's header (2 for its own).

Two declared deviations, neither with a reader on this path:
- no block preallocation;
- no link into the global freelist list DAT_007d45cc. 0x007d45cc is BSS (past `.data`'s 0x4d000 raw bytes from
  0x005ea000) and no exe code writes it. The original links through `*(head + 4)`, which would be a null read here.

### The tail-call argument

0x00552b60 ends `jmp 0x00552a60` at 0x00552b88 (capstone), so 0x00552a60 receives 0x00552b60's own argument. The matched
source declares neither argument. The entry `PortTop_FontSysInit_00552b60(camera)` keeps the camera, and the 0x00552a60
forwarder passes it on. 0x00427ca0 passes 0 (`re/match/s06/00427ca0.c`).

### RwGlobals: the record's own slots from the first install

0x00427ca0 runs before piece 4 (`00402750.c:137` against `:159`), and RWMOD used to register its slots only after piece
4. LibRw/RwApiBind.cpp now has `RegisterRwEarlySlots()`. It registers the string slots (+0xc4..+0xfc) and the freelist
alloc / free (+0x118 / +0x11c) at every install under RWMOD, the first one included. These are fields of the record,
not module offsets. The module offsets and headers (`RegisterRwModules`) still wait for the B15 device.

### Seed: nine `.data` words the chain's sources read

The exe's pad is zero-filled. The first RWMOD boot read 0 at 0x00623e8c / 0x00623f60 and copied `""` as the path. Nine
inventory rows were added to `verify/portstate_20261108/SEED_CANDIDATES.tsv`, all `exe=origtop`:
- 0x00623e8c / 0x00623e90 (0x005540d0)
- 0x00623e94..0x00623ea0 and the string at 0x00623ea4 (7 B, 0x00555360, read once that row runs)
- 0x00623f60 / 0x00623f64 (0x00556d20)

`Compat/PortStateSeed.inc` was regenerated with `re/tools/gen_portstate_seed.py`: 268 entries, 3,182 B, FNV-1a
0x4178cb99. `--check`: OK, binary checked.

### Call site

In the matched 0x00402750 (Match/PortTop_00402750.cpp), `FUN_00427ca0` binds to `PortTop_00402750_Call00427ca0`
(Match/PortTop_00552b60.cpp):
- RWMOD on: `PortTop_FontSysInit_00552b60(0)`, then `PortTop_StandIn04E_00427ca0`.
- RWMOD off: the stand-in only.
- Both paths log. HUDINIT-B replaces the selector with the 0x00427ca0 body behind the same knob.

### Owner of the shared state

This chain is the only writer, in the exe, of the Rt2d globals 0x00912500..0x0091320c and of the freelist headers
0x007dc77c..0x007dc887. With 0x00555360 a stand-in it writes the subset listed in the Verdict. The hand code only reads
them:
- Frontend/BatchAA_s1.cpp 0x00552840 reads the stack at 0x00912a84 / depth 0x00912b04. It writes 0x00912bd8 / 0x00912bec
  the way 0x00552750 does.
- Frontend/BatchAA_s6.cpp 0x00556cd0 reads 0x00912a20.

The one other writer, `SetDat00912a20` (0x00556cc0), is a 0x00427ca0 callee, so it belongs to chain B. In the exe, the
hand menu measure (`MatchS06_004282a0`) uses its own cells (`g_menuBa_FontCell` / `g_menuBa_DivCell`, `exe_main.cpp:3575`),
not 0x0067d830 / 0x0067d838.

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
  `D:/MashedWT/PORT-TOP-04J_rootK/original`. `A4_OUT` = `D:/MashedWT/HUDINIT-A_data3/arms`, created beforehand.

| check | result |
|---|---|
| syntax | `cl /Zs /EHa /W3 /O2 /std:c++17 /DMASHED_STANDALONE` on the 13 new and 1 edited Match TU (PortTop_00402750.cpp): no error |
| build (`MASHED_NO_DEPLOY=1`, final tree) | `=== Build OK ===`, `.asi NOT deployed`. mashed_re.exe sha256 `5a6a7be7848b99dc798f7446b1375ecb62dcfcf0e9f9446b6f0901e92d6e4112` |
| knob-ON boot, RWMOD off (`knob_boot.py knob_on_1 <root> 300 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=3000`) | `exited rc=0 (0x00000000) after 53.2 s`. :245 `rva 0x00427ca0: RWMOD off: stand-in only`, :246 the 04E stand-in line, no other HUDINIT-A line |
| knob-ON boot, RWMOD on (same + `MASHED_ORIG_TOP_RWMOD=1`) | `exited rc=0 (0x00000000) after 52.1 s`, lines in the Verdict |
| 12 captures, RWMOD off (`CAPFLAKE_DATA=<data> CAPFLAKE_ROOT=<root> capflake_runs.py nav1 OFF@dflt ON@dflt OFF@dflt ON@dflt`) | 4/4 `rc=0 pinned pos=55 hash=28538c74 class=E eqE=12`. ON logs: `RWMOD off: stand-in only` |
| 12 captures, RWMOD on (arm `nav_rwmod`, `MASHED_ORIG_TOP_RWMOD=1` in every run's env) | 4/4 `rc=0 pinned pos=55 hash=28538c74 class=E eqE=12`. Both ON logs carry the `Rt2d open ... ran` line above and `WinMain 0x00492370 returned 0 after 578 frames` |
| walk_04 | `ba34030d1b7e2fe4` in all 8 runs. No other capture moved (eqE=12 in every run) |
| G-CTRL (H_DEF) | `8284be46 / 67931834 / 31fe043e` = merge_train.json `gctrl.ref` |
| B (K0 / K1 / K26) | `1d5bf4f9` x3 = `b.ref` |
| rva-lint | `OK -- no NEW duplicate bodies (37 known)`, ORIGTOP-ONLY 35 (orch/integration 3f1efb22b: 32) |
| seed | `gen_portstate_seed.py --check`: OK, 268 entries |

The default path is untouched: every new TU is reached only from the RWMOD selector on the MASHED_ORIG_TOP path, and
`RegisterRwEarlySlots` runs only under RWMOD in an installer that runs only on that path. The seed's nine new entries are
written on every exe run, and G-CTRL / B above are unchanged with them.

## BINDINGS and the port column

`verify/portorigtop_20261109/update_bindings_hudinit_a.py`:
- Base chain: `update_bindings_tripool.py`, the tip on orch/integration `3f1efb22b`. It runs
  `update_bindings_powerupinit_a.py`, then the RENDER-2 FIXED rows (`update_bindings_otrender2.py`), then the TRIPOOL rows.
- `--check-base`, run with orch/integration's Match/PortTop_00402750.cpp in place: `base chain reproduces BINDINGS.tsv
  byte for byte: True`. top04e re-reads that file's `#define`s, and this step renames the 0x00427ca0 one, so its FIXED
  rows set 0x00427ca0 back to `stand-in` with the selector named.
- Run from orch/integration's BINDINGS.tsv: 17 FIXED rows and 2 APPEND notes. 497 rows (481, +16), matched 224 -> 235,
  stand-in 70 -> 74 (0x00555360, 0x005c4ad0, 0x005c4c60, 0x0055deb0; 0x00427ca0 stays a stand-in), bound 43 -> 44
  (0x004cc820).
- No row is `near-match`: neither proof is in an accepted class yet. When L0 accepts a class, the switch is one
  `#define` per row (0x00555360 in Match/PortTop_00552b60.cpp, 0x005c4ad0 in Match/PortTop_00553f40.cpp) onto a TU
  that includes the source unedited, plus the row going to `near-match`.

`backfill_exe_file.py` (old value changed: 0) and `backfill_port.py` on the final build: `none=5105 body=552
called=511`. orch/integration has `none=5105 called=500 body=552` plus 10 rows with an empty port column.
- 10 rows none -> called: 0x00552b60, 0x00557250, 0x005540d0, 0x00553f40, 0x00556d20, 0x005571e0, 0x00552c10,
  0x00552750, 0x00552a60, 0x004cc9e0.
- The new row 0x00552b50 is called (static reachability through 0x00552a60. It runs only for a non-zero camera).
- The 10 empty rows are POWERUPINIT-B's, added without the column: 0x00452f70, 0x00454e40, 0x00454e70, 0x00455400,
  0x004576f0, 0x004583a0, 0x0045a6b0, 0x0045b810, 0x0045b830, 0x004b5560. The regeneration gives them `none`.
- PortTop_00553f40.cpp has its self-`#define` on a line of its own. The scan's regex (`backfill_port.py:232`) rejects a
  trailing comment, and an earlier pass read the body as `FUN_00553f40` (`body`, unresolved).

## Left for HUDINIT-B / -C

- L0: the three classes above. If accepted, 0x00555360 and 0x005c4ad0 switch to their sources as `near-match` rows.
- B: the brushes 0x00556d70 / 0x00557110 / 0x00556e90 and the 0x00427ca0 body behind the same selector.
  - The brush list DAT_00912a00 (header 0x007dc7e8, entry 0x80) exists.
  - B's 0x00556cc0 needs nothing from 0x00555360.
  - Once 0x00555360 runs, 0x00556cc0 overwrites 0x00912a20, and the Rt2d's own dictionary 0x00912a1c is then destroyed
    only by the Rt2d close 0x00552b90, which is still a stand-in. That is a leak at exit, not a double destroy.
- C: the font read 0x00427880 -> 0x00554390 (33.5%), the reader 0x00555910 and 0x00553e80. It needs 0x00555360's font
  freelist and path. Ghidra on claude3.

## Raw files (D:/MashedWT/HUDINIT-A_data3, not committed)

| file | sha256 |
|---|---|
| build.log | b60d524bb8e00e3d9fb241728e3875c773ab5e5429994db01b70ba1cfc246423 |
| knob_on_1.log | ec7e4ef4bc7b97daaa9ca1ca64605503751aa3666ff5e06990c5c94460991962 |
| knob_on_rwmod.log | b21a78d2d379c33df0423d4fe756c49e109ccfb0bb4b5aecd20d087d081ed6ab |
| runs.tsv (both capture arms) | f560646e9825f27b38517ec0c4d851cd17931fc8944763b7fbaa1d1204796438 |
| cap_nav1.out | 9dde57fdfad74ecc148398d1c38e9c230e22ef24a30d4701b400f7c98d0ba3b2 |
| cap_rwmod.out | ff7db489f5332a6438c99bb38a7b6c5f40fd26229dc10ebf4dd2205841d262e4 |
| nav1/r01_OFF_pindflt.log | ee9dc75d4547c81f15f406366170d1124d300e62c9380d069ab7285f5b274dff |
| nav1/r02_ON_pindflt.log | 296de3622e66a77f700beeb0fb0d120d8a29d0ed8c8f748a756b2f244145675b |
| nav1/r03_OFF_pindflt.log | 3137889208fb40d846bd044c41f6e21daf9dbef1887473b979b742b7cbf19524 |
| nav1/r04_ON_pindflt.log | 23f099d7f75111290e6247f41d3755a5e9b19c3e8ae4e104d6dd21612c63709a |
| nav_rwmod/r01_OFF_pindflt.log | 5b87a89dc8506e8ab34c324b350f1017fb41c38d002ba42012be54f27459eaf1 |
| nav_rwmod/r02_ON_pindflt.log | 5551877e2f72b96c0f2fead44c9f5dd3a08fb9f1779358a6d6befee97e3a0126 |
| nav_rwmod/r03_OFF_pindflt.log | 18952601df262be5c6403722909df236c8a8aa1ab2f42efa672029cd37523e90 |
| nav_rwmod/r04_ON_pindflt.log | 14bf8fdb9e13224e908239341a21dbddfcd32c3295227a81ae864c3f7923d00d |
| nav1/r0{1..4}_*/walk_04_colourselect.bmp, nav_rwmod/r0{1..4}_*/walk_04_colourselect.bmp | ba34030d1b7e2fe4... (all eight equal) |
| gates_run.log | 7df84f006600f68367212c68aa6dfd5e2d2832102d5fb9ee70ac35bf2f4317b8 |
| arms/H_DEF.step.csv | 8284be46b3c692f3ba129f252367b5f5097eef9e39bc49a1be6514e4d33b6198 |
| arms/H_DEF.gates.csv | 6793183492e0c0822570ad71254f9fdf27568b77c81a25c56347f1616863d58c |
| arms/H_DEF.ptrace.log | 31fe043e261d2df943fa3dd5688b74da4e8329eb00ea87f090539bb7e854c5e3 |
| arms/B_DEF_K0.step.csv, B_DEF_K1.step.csv, B_DEF_K26.step.csv | 1d5bf4f980bf7eb48ac98211f4fb50ff58a04d1ad408d18695d79ddd8fcf8457 (all three) |
