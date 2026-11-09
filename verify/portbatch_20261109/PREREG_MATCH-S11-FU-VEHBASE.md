# PREREG MATCH-S11-FU-VEHBASE: matched bodies for the plain vehicle-record leaves

Committed alone, before any build or arm of this step. Lead cmw7xu1960f37p41557tefpnd.

## Change

Seven vehicle-record leaves stop running their hand bodies and run their byte-matched sources (`re/match/s11/<rva>.c`).
Each is compiled in both targets by `Match/MatchS11_<rva>.cpp` under the hand body's exported name. The hand bodies are
deleted.

| rva | exported name | hand body (deleted) | what the hand body did beyond the matched source |
|---|---|---|---|
| 0x0046c7b0 | VehicleSlotGetter | Vehicle/VehicleState.cpp | record base via `g_vehicleArrayBase`; returns 0 while it is null |
| 0x0046cbb0 | VehicleCarStateRead | Vehicle/VehicleState.cpp | same base; writes 0 / 0 and returns 1 while it is null |
| 0x0046dbe0 | VehicleRacePositionGet | Vehicle/VehicleState.cpp | same base, no guard |
| 0x0046d4a0 | PtrCompute881ec8 | Vehicle/VehicleRecordPtr.cpp | same base; returns 0 (out untouched) while it is null |
| 0x0046c750 | EntityVelocityCounterGet | Race/SubStateCallees.cpp | same base (SSC_REC); returns 0 while it is null |
| 0x0046c730 | EntityDamageStateGet | Race/SubStateCallees.cpp | same |
| 0x0046baa0 | VehiclePhysicsStateReset | Race/SubStateCallees.cpp | same base; returns 0 without writing while it is null |

## Why this is expected to be behaviour-neutral on the default build

- Since L-88 (2026-11-02) `PortStateRecords_On()` is default ON (`Vehicle/RecordBlockState.cpp:38`).
  `g_records = 0x008815a0` (`Vehicle/VehiclePhysicsRun.cpp:132`), and `VehiclePhysics_Init` sets
  `g_vehicleArrayBase = g_records` (`:325`). So from the first race init on, the hand base equals the matched sources'
  absolute base.
- The only window where they differ is before the first `VehiclePhysics_Init`, when `g_vehicleArrayBase` is null.
  There the hand bodies return 0, and the matched bodies read the region at 0x008815a0. That region is .bss in the
  original, so the seed does not cover it. No exe code writes it before the init's memset.
  - Expected: zeros, so 0x0046c7b0 / 0x0046cbb0 / 0x0046c750 / 0x0046c730 return the same values.
  - The one visible delta is 0x0046d4a0 returning 1 with an out pointer, and 0x0046baa0 returning 1 after its
    writes. [UNCERTAIN] Whether any default-path caller runs before the first init: not established statically.
    The gates decide.
- Under the opt-out `MASHED_NO_PORTSTATE_RECORDS=1`, the swapped rows read the original address while the records sit
  in `g_recordsStore`. The already-matched 0x0046c770 / 0x0046d700 / 0x00468b40 and `AiStandalone` already do this.
  No gate runs the opt-out.

## Not swapped (reason)

- 0x0046d7f0 LaunchRevChargeTick: the exe reads `g_launchAccelByte[idx]` (TrackRenderer's countdown writes it). The
  matched source reads the control block `0x007f1a14[idx].slot` -> `0x007f1038 + slot*0x4c` byte +4, which the exe does
  not populate. It needs a producer first.
- 0x0046d780 LaunchRevRelease: the matched source calls FUN_00422b50, a C3 body that is asi-only
  (HUD/ScenarioWriters_sa2s2.cpp) and adds to the per-car counter at 0x008995bc + car*0x138. The exe skips both calls.
  It needs that callee in the exe first, which is a new write the gates may see.
- 0x00417cf0: no exe body. The AI mode-8 path is stubbed (`Ai/AiStandalone.cpp:86`, `:1516`). Its hooks.csv
  `exe_file` / `port` come from a comment the scanner bound. Its matched file also defines 0x00417730, which already
  has a matched exe body. There is nothing to swap.

## Mechanism and arms

There is no runtime knob. A switch would need the hand body and the matched body side by side in one target, and
`scripts/lint_rva_bodies.py` refuses that (DUP-IN-TARGET). So this uses the build-mode route (L-107 (a) shape):
- OFF = the base build of `684ea33b2` (this branch before the swap)
- ON = the swap build
- `re/tools/port_batch_bisect.py --exe-off/--exe-on`, order OFF, ON, OFF, ON

Each pass runs G-CTRL (H_DEF), B (K0/K1/K26) and the 12 nav captures (04E list). Both exes use the DEF stack.

## Acceptance

- Both targets build. rva-lint NEW=0.
- OFF = ON = the merge_train refs on every repeated pass:
  - G-CTRL `8284be46/67931834/31fe043e`
  - B `1d5bf4f9` x3
  - nav 12/12
- A side that does not repeat is UNSTABLE: re-run it.
- Any repeated move is bisected by rebuilding with halves. The responsible rows are dropped and listed with what they
  move. If the full set moves and cannot be split, the move goes to Mariano as a decision with the hashes.
