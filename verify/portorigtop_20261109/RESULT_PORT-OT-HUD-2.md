# RESULT PORT-OT-HUD-2 (2026-11-10): GREEN, the effect pair 0x004210b0 / 0x004210f0 and the RWMOD-gated 0x00555830 / 0x00556e40 on matched bodies under MASHED_ORIG_TOP

L2 worker `cmwajfmms25dzle1ca6nsdgms` for lead `cmw7xu1960f37p41557tefpnd`, L-111 (a) step 1. Branch `orch/PORT-OT-HUD-2`
from orch/PORT-OT-HUD `26fefd262`, with orch/PORT-OT-RWG-MODULES `07a9a01c3` merged (`9c2c05070`, no conflict), code commit
`8565ea326`, then orch/integration `086427678` merged (`9bb08df4b`, no conflict). orch/integration had moved past `6144429be`
by then: it carries PORT-OT-HUD, PORT-OT-FRONTEND, PORT-OT-RWG-MODULES, PORT-OT-RWG-STRINGS and PORT-COLOURSEL-OPPCOL.

## Verdict

On the MASHED_ORIG_TOP path:

- **0x004210b0 (effect init) and 0x004210f0 (its teardown) run matched bodies together.** 0x004210b0 builds the 0x40-byte
  record at 0x0063e548 through `Orig_004770c0` (flags 0x817, capacity 0x80, texture "smoke"). 0x004210f0 now calls
  `Orig_004768c0` on it. The stand-in `PortTop_StandIn04C_004768c0` had one caller left (0x004210f0) and is removed, so
  0x004768c0's BINDINGS row is `matched`.
- **0x00555830 and 0x00556e40 have exe bodies and run only with `MASHED_ORIG_TOP_RWMOD=1`.** Their call sites in 0x00427620
  are selectors (below). On today's knob path 0x00555830's body runs with RWMOD on, on a zero handle (its `param_1 == 0`
  branch, returns 0). 0x00556e40's body does not run: its four handles are 0, because the init 0x00427ca0 that writes them
  is still a stand-in, and the body reads `*(handle + 0x74)` with no null check.

Rows that now have a matched exe body on this path: 0x004210b0, 0x00421080, 0x004b6480, 0x00555830, 0x00556e40,
0x005c4d30, 0x005c4d50 (7, port none -> called), plus 0x004768c0's second caller. One new stand-in: 0x00553e80 (no matched
source), reached only for a non-zero 0x00555830 argument.

## What changed

| rva | before | now | TU |
|---|---|---|---|
| 0x004210b0 | `PortTop_StandIn04G_004210b0` (in 0x0040bbb0) | `Orig_004210b0` | new Match/PortTop_004210b0.cpp |
| 0x00421080 | (not reached) | `Orig_00421080` | new Match/PortTop_00421080.cpp, **ORIGTOP-ONLY** CROSS-TARGET vs .asi-only Match/MatchS05_00421080.cpp |
| 0x004b6480 | (not reached) | `Orig_004b6480` | new Match/PortTop_004b6480.cpp, **ORIGTOP-ONLY** CROSS-TARGET vs .asi-only Input/DirectInput.cpp |
| 0x004210f0 | calls `PortTop_StandIn04C_004768c0` | calls `Orig_004768c0` | Match/PortTop_004210f0.cpp |
| 0x004768c0 | stand-in from 0x004210f0, matched from 0x00413bb0 | matched from both | stand-in deleted from Match/PortTop_StandIns04C.cpp |
| 0x00555830 | `PortTop_StandIn04C_00555830` | selector: `Orig_00555830` with RWMOD, else the stand-in | new Match/PortTop_00555830.cpp |
| 0x00556e40 | `PortTop_StandIn04C_00556e40` | selector: `Orig_00556e40` with RWMOD and a non-zero handle, else the stand-in | new Match/PortTop_00556e40.cpp |
| 0x005c4d30 | (not reached) | `Orig_005c4d30` | new Match/PortTop_005c4d30.cpp, **ORIGTOP-ONLY** CROSS-TARGET vs .asi-only Util/PromoLoop_sessionB.cpp |
| 0x005c4d50 | (not reached) | `Orig_005c4d50` | new Match/PortTop_005c4d50.cpp (no other body in either target) |
| 0x00553e80 | (not reached) | stand-in `PortTop_StandInOTH2_00553e80` (logs, returns 0) | in Match/PortTop_00555830.cpp |

Matched sources, all unedited by this step. `match.py --bytes` and `relocheck.py` on this tree:

| rva | source | bytes | relocheck |
|---|---|---|---|
| 0x004210b0 | re/match/s05/004210b0.c | 55 B BYTE-IDENTICAL | OK 7/7 |
| 0x00421080 | re/match/s05/00421080.c | 43 B BYTE-IDENTICAL | OK 3/3 |
| 0x004b6480 | re/match/s18/004b6480.c | 89 B BYTE-IDENTICAL | OK 0/0 |
| 0x005c4d30 | re/match/s28/005c4d30.c | 17 B BYTE-IDENTICAL | OK 0/0 |
| 0x005c4d50 | re/match/s28/005c4d50.c | 69 B BYTE-IDENTICAL | OK 2/2 |
| 0x00555830 | re/match/s24/00555830.c | 215 B BYTE-IDENTICAL | OK 7/7 |
| 0x00556e40 | re/match/s24/00556e40.c | 67 B BYTE-IDENTICAL | OK 3/3 |

No re/match source was edited, so no `#ifndef MATCH_PORT` guard was needed. The C++ conversions the raw text makes are
taken by forwarders in the PortTop TUs:
- 0x004210b0 passes a string literal to an `undefined4` parameter and `&DAT_0063e548` (undefined1*) to `uint*`. C++
  overloads `PortTop_Call0040bb30_004210b0(const char*)` and `PortTop_Call004770c0_004210b0(void*, ...)` take them (the
  Match/PortTop_00413b80.cpp pattern).
- 0x004210f0 passes `&DAT_0063e548` to `void*`. `PortTop_004210f0_Call004768c0(void*)` forwards to `Orig_004768c0(int)`.
- 0x00555830 declares `Entry20 *FUN_005c4d30(int)` and `int FUN_005c4d50(int)` against the s28 prototypes
  `undefined4 (undefined4*)` / `undefined4 (int*)`. Forwarders are defined after the source text so they can use its `Entry20`.
- 0x004210b0 declares `FUN_004b6480(byte*, uint)` against the s18 `(unsigned char*, int)`, and 0x00556e40 declares
  `void FUN_004c5a60(int)` against the exe `int MashedRw_TextureDestroy_004c5a60(int)`. One forwarder each.
- Every callee name is an object-like `#define FUN_x Name`.

### Callees, all bound by name (no raw original address)

- 0x004210b0: 0x0040bb30 `Search40bb30` (Match/MatchS02_0040bb30.cpp, both targets), 0x004770c0 `Orig_004770c0`
  (Match/PortTop_004770c0.cpp, PORT-OT-HUD), 0x00421080 `Orig_00421080`, 0x004b6480 `Orig_004b6480`.
  - Flags 0x817 = 0x800 | 0x10 | 4 | 2 | 1. In re/match/s12/004770c0.c this maps to PTank flags 0x10000001 | 4 | 2 | 0x20 |
    0x80000 = 0x10080027, allocates p[4] / p[5] / p[6] / p[8] through 0x00474db0, and calls one optional setter, 0x00476c10
    (`Batch476c10`, Render/RfxEmitter.cpp, which writes the plugin block +0xd8..+0xe4 from `s00613294` = (0, 0, 1, 1) in the
    exe and sets bit 0x80000 at +0x40).
- 0x004210f0: 0x004768c0 `Orig_004768c0`.
- 0x00555830: 0x005c4d30 `Orig_005c4d30`, 0x005c4d50 `Orig_005c4d50`, 0x004c5a60 `MashedRw_TextureDestroy_004c5a60`
  (LibRw/RwApiBind.cpp), 0x00553e80 the stand-in, RwGlobals +0x10c (librw free) and +0x11c (`RwGlobalsFreeListFree`,
  registered only with RWMOD).
- 0x00556e40: 0x004c5a60 `MashedRw_TextureDestroy_004c5a60`, RwGlobals +0x11c.
- 0x005c4d50: RwGlobals +0x10c. 0x00421080, 0x004b6480, 0x005c4d30: no callees.

### How "only with RWMOD" is enforced

- The matched bodies of 0x00555830 and 0x00556e40 have one caller in the exe: the matched 0x00427620
  (Match/PortTop_00427620.cpp, AppDestroy 0x00402a40, MASHED_ORIG_TOP only). Their `FUN_x` names there bind to two selectors
  in that TU, `PortTop_00427620_Call00555830` and `PortTop_00427620_Call00556e40`. Nothing else references
  `Orig_00555830` / `Orig_00556e40`.
- The selectors read `MashedRw_RwModKnob()`, a new extern "C" accessor in LibRw/RwApiBind.cpp. It returns the same
  `RwModKnob()` that decides whether `MashedRw_InstallRwGlobals` registers +0x118 / +0x11c, so the matched body runs exactly
  when +0x11c is bound.
- 0x00556e40's selector also needs a non-zero handle. The body's first read is `*(param_1 + 0x74)` (re/match/s24/00556e40.c),
  and the four handles DAT_0067d83c / 0067d840 / 0067d844 / 0067d848 are written only by 0x00427ca0
  (re/match/s06/00427ca0.c), which is `PortTop_StandIn04E_00427ca0` on this path. This is the same class as PORT-OT-HUD's
  0x004768c0 on a zero record. The matched body runs from the selector once 0x00427ca0 swaps in.
- 0x00555830 has its own `param_1 != 0` test, so its selector checks only the knob.
- Each selector logs its first call with the path it took. The log lines are below.

### Reachability (the ORIGTOP-ONLY rule)

Every new body is reached only through matched code entered from the matched WinMain 0x00492370 (MASHED_ORIG_TOP):
- 0x004210b0 / 0x00421080 / 0x004b6480: from the matched 0x0040bbb0 (from 0x00402750).
- 0x004210f0 -> 0x004768c0: from the thunk 0x00421590 in AppDestroy 0x00402a40.
- 0x00555830 / 0x00556e40 / 0x005c4d30 / 0x005c4d50 / 0x00553e80: from the matched 0x00427620 in AppDestroy 0x00402a40.

The three TUs whose RVA has a second, .asi-only body carry `// RVA-LINT: ORIGTOP-ONLY` and an `ORIGTOP-ONLY` allowlist
line (keys from `lint_rva_bodies.py --seed`): 0x00421080, 0x004b6480, 0x005c4d30.

## Acceptance

Machine rules:
- The first build (before the integration merge) ran with the lock free.
- The final build waited in a loop until `mashed_lock.py status` showed no PRIORITY-HOLD / SOLO (merge train
  `20261110_080106`).
- Every launch ran as `test-slot bash -c 'py -3.12 <orch-wt>/re/orchestrator/mashed_lock.py run --label PORT-OT-HUD-2 -- ...'`.
- Private roots, each with `original` = junction to `D:/MashedWT/PORT-TOP-04J_rootK/original` (the PORT-OT-HUD
  arrangement): `D:/MashedWT/PORT-OT-HUD-2_root` (boots, captures, with PORT-OT-HUD_root's `videocfg.bin` /
  `mashed_re_settings.bin`) and `D:/MashedWT/PORT-OT-HUD-2_rootA` (gates). `A4_OUT` = `D:/MashedWT/PORT-OT-HUD-2_data/arms`,
  created beforehand (HB-RUNARMS-AOUT-MKDIR).
- A first verification set was queued on the pre-merge build. It was stopped before any launch (both jobs were still in the
  test-slot memory wait) once orch/integration was found to have moved. Every result below is on the post-merge build.

| check | result |
|---|---|
| syntax check | `cl /Zs /EHa /W3 /O2 /std:c++17 /DMASHED_STANDALONE` on the 7 new and 5 edited Match TUs: no error |
| build (`MASHED_NO_DEPLOY=1`, tree `9bb08df4b`) | `=== Build OK ===`, `[skip] MASHED_NO_DEPLOY set: mashed_re_dev.asi NOT deployed to original\`. mashed_re.exe sha256 `5b2b11e8047a906e40f5f52fbc49e19388163e88053a2ba2f95d68e7849130b4` |
| knob-ON boot, RWMOD off (`knob_boot.py knob_on_1 <root> 300 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=3000`) | `knob_on_1: exited rc=0 (0x00000000) after 29.3 s`. :291 `RpPTankAtomicCreate(128, 0x10080027 -> 0x10080027, 0)` = the 0x004210b0 record (capacity 0x80, flags 0x817 mapped as above). :525 `rva 0x00555830(0x00000000): stand-in (RWMOD off)`, :527 `rva 0x00556e40(0x00000000): stand-in (RWMOD off)`. No stand-in line for 0x004210b0 or 0x004768c0. :692 `WinMain 0x00492370 returned 0 after 3000 frames` |
| knob-ON boot, RWMOD on (same + `MASHED_ORIG_TOP_RWMOD=1`) | `knob_on_rwmod: exited rc=0 (0x00000000) after 27.5 s`. :291 the same PTank create (record 0F409DC8). :315 `RwGlobals [MASHED_ORIG_TOP_RWMOD]: modules registered (...), freelist alloc / free at +0x118 / +0x11c, ...`. :485 `RpAtomicDestroy(PTank record 0F409DC8): material texture 0F5B9E60 released, record freed`, then `RwTextureDestroy(0x0F5B9E60)` and 4 `RwGlobals +0x10c free(...)` = p[4] / p[5] / p[6] / p[8] (the teardown 0x004210f0 -> 0x004768c0). :526 `rva 0x00555830(0x00000000): matched body (RWMOD on)`, :527 `rva 0x00556e40(0x00000000): stand-in (RWMOD on, handle 0: 0x00427ca0 init is a stand-in)`. :692 `WinMain 0x00492370 returned 0 after 3000 frames` |
| 12 captures, RWMOD off (`CAPFLAKE_DATA=<data> CAPFLAKE_ROOT=<root> capflake_runs.py nav1 OFF@dflt ON@dflt OFF@dflt ON@dflt`) | 4/4 `rc=0 pinned pos=55 hash=28538c74 class=E eqE=12`. The E list carries walk_04 `4d53d93f87f0332d` (HB-CAPFLAKE-WALK04-REF) |
| 12 captures, RWMOD on (`MASHED_ORIG_TOP_RWMOD=1` in every run's env, arm `nav_rwmod`) | 4/4 `rc=0 pinned pos=55 hash=28538c74 class=E eqE=12`. walk_04 = `4d53d93f87f0332d` in all 8 runs |
| G-CTRL (H_DEF) | `8284be46/67931834/31fe043e` = merge_train.json `gctrl.ref` |
| B (K0 / K1 / K26) | `1d5bf4f9` x3 = `b.ref` |
| rva-lint (`scripts/lint_rva_bodies.py`, after the integration merge) | `D4 burn-down=2  ORIGTOP-ONLY=11 (class deleted at the ORIG_TOP flip; 12 marked TU(s))`, `OK -- no NEW duplicate bodies (13 known)`. Before: ORIGTOP-ONLY 8 |

## BINDINGS and the port column

`verify/portorigtop_20261109/update_bindings_othud2.py` runs `update_bindings_othud.py` first (which chains FRONTEND, OT-BOOT
and 04J), then writes 9 rows: 437 rows (433 before, +4: 0x00421080, 0x004b6480,
0x005c4d30, 0x005c4d50), matched 161 -> 169, stand-in 93 -> 90 (0x004210b0, 0x004768c0, 0x00555830, 0x00556e40 leave it,
0x00553e80 joins it from kind `rw`).

`backfill_exe_file.py` then `backfill_port.py` on this build: `rows given an exe_file: 7`, `old value changed: 0`, then `none=5170 body=545 called=440`, 10 rows changed.

| rva | port |
|---|---|
| 0x004210b0, 0x00421080, 0x004b6480, 0x00555830, 0x00556e40, 0x005c4d30, 0x005c4d50 | none -> called (this step) |
| 0x004d86d0, 0x004d8700, 0x004d8750 | body -> called: drift from PORT-OT-RWG-STRINGS (string slots +0xf8 / +0xfc / +0xdc bound), which came in with the orch/integration merge. Not this step's |

0x004768c0 was `called` before (from 0x00413bb0) and stays `called`.

## Left for later

- 0x00427ca0 FontText_HudInit: its swap would give 0x00556e40 non-zero handles (and 0x00555830 a non-zero 0x0067d838). It is
  not in the base runnable set (PORT-OT-HUD's table). The exe copy forwards to raw Rt2d font addresses (stand-in reason in
  Match/PortTop_00402750_Pieces.cpp).
- 0x00553e80: no matched source. It runs only for a non-zero entry obj of a non-zero 0x00555830 argument, so it matters only
  after 0x00427ca0.

## Raw files (D:/MashedWT/PORT-OT-HUD-2_data, not committed)

| file | sha256 |
|---|---|
| build.log | 6ffee3daabbc10be56697db9759ce45c7ef9c5177b942cc6290685ab8c12bf7b |
| knob_on_1.log | 029f2086911933eb88208a5b2fd9083f72fb0f53cca6522ece9d91ad32d55c37 |
| knob_on_rwmod.log | 611b09abedd2b15d8eb2b474ea24986d11fc8e86683990449011dd703c0602e9 |
| runs.tsv (both capture arms) | c883f51612d2e7917d5c9ecbbcef4ac69878d699c27ef47dca922827c0a78f28 |
| cap_nav1.out | 5bf93a4a2ab559cc467cfab17565f14594e89c1443dd95bd93077e4ba1120669 |
| cap_rwmod.out | 29265e0632e3f3bdbc6acc269c7f6918b5003be66ea0002df644b37085c145da |
| nav1/r01_OFF_pindflt.log | 41cf6330a0514c5696abd3e56c2f6e0234a00ac8caf6590ab1d8b1b956dcc1a1 |
| nav1/r02_ON_pindflt.log | 7c0158143b712a62d5f574faaac14564729bdc8857a9b3d88018c6df670beba6 |
| nav1/r03_OFF_pindflt.log | 3f5e678b52f3d32a685e9ffaf90484438adcdf0d8ced755204f04b163b6a5b04 |
| nav1/r04_ON_pindflt.log | 05f53ff93c2f0c73dc856343eddec5a11affc498ba0116b557e9cea4981a8c75 |
| nav_rwmod/r01_OFF_pindflt.log | 81b91e1c89d17fd29c237359794703e6a50bc0f272d5fb782ecd0ebf2d16000a |
| nav_rwmod/r02_ON_pindflt.log | 7105859a0bd9c86a184d23086b68e28a1f23a5d88d742086aa5200f0069bfd47 |
| nav_rwmod/r03_OFF_pindflt.log | 6922b4a2681cf80def0cd2cea095fc2db6147cc1229a04f875d449f9bf0fa5cf |
| nav_rwmod/r04_ON_pindflt.log | d0395c03c0b926487ed585fc84763fb9df9787767050a438b5ddcb74c835c19f |
| nav1/r0{1..4}_*/walk_04_*.bmp, nav_rwmod/r0{1..4}_*/walk_04_*.bmp | 4d53d93f87f0332d... (all eight equal) |
| gates_run.log | 214a8f0179a135eb3e21b2ddc1644cb5c40078819f423c5d48a947604371f8c7 |
| arms/H_DEF.step.csv | 8284be46b3c692f3ba129f252367b5f5097eef9e39bc49a1be6514e4d33b6198 |
| arms/H_DEF.gates.csv | 6793183492e0c0822570ad71254f9fdf27568b77c81a25c56347f1616863d58c |
| arms/H_DEF.ptrace.log | 31fe043e261d2df943fa3dd5688b74da4e8329eb00ea87f090539bb7e854c5e3 |
| arms/B_DEF_K0.step.csv, B_DEF_K1.step.csv, B_DEF_K26.step.csv | 1d5bf4f980bf7eb48ac98211f4fb50ff58a04d1ad408d18695d79ddd8fcf8457 (all three) |

The pre-merge build's two knob boots (both rc 0, same log lines) are kept in `old/`. They are not cited above.

