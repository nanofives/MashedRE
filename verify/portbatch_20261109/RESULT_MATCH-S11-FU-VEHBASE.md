# MATCH-S11-FU-VEHBASE: PARKED (lead re-ordered: PORT-ORIGTOP-SIZE first)

Branch `orch/MATCH-S11-FU-VEHBASE` from `orch/PORT-BATCH-FRONTEND` `cf43eab8f`. No mashedmod change yet.

## Finding so far (read-only)

- The exe's record array already lives at the original address by default. `Vehicle/VehiclePhysicsRun.cpp:132`:
  `g_records = PortStateRecords_On() ? (unsigned char*)0x008815a0 : g_recordsStore`, and `PortStateRecords_On()`
  (`Vehicle/RecordBlockState.cpp:38`) is default ON since L-88 = a (2026-11-02); `MASHED_NO_PORTSTATE_RECORDS=1` is
  the opt-out. `VehiclePhysics_Init` (`VehiclePhysicsRun.cpp:325`) sets `g_vehicleArrayBase = g_records`.
- So on the default build `g_vehicleArrayBase == 0x008815a0` once a race is initialised, and the matched sources'
  absolute 0x008815a4 (= base + 4) reads the same memory as the exe arms. The MATCH-S11 NOT-SAFE table
  (verify/matchs11_20261102/RESULT_MATCH-S11.md:213-221) predates that flip.
- What is left to compare per row, before any swap:
  - null-base guards (0x0046c7b0, 0x0046cbb0, 0x0046c730, 0x0046c750): the exe arm returns 0 / writes 0 while
    `g_vehicleArrayBase` is null (before `VehiclePhysics_Init`); the matched body reads 0x008815a0+ regardless. Need:
    whether any default-path caller runs before init (pre-race frontend), and what 0x008815a0+ holds then.
  - 0x0046d4a0: two exe bodies (VehicleRecordPtr.cpp and PickupCollect_naked.inc PK_46d4a0).
  - 0x0046d780: exe skips both FUN_00422b50 calls (`#ifndef MASHED_STANDALONE`).
  - 0x0046d7f0: exe reads the port global `g_launchAccelByte`, the original reads its own address.
  - 0x00417cf0: its matched file also defines 0x00417730 (exe `VehicleRaceAngleGet`).

## Resume

Re-read the five read-only leaves' exe arms against the matched sources with the above, write the PREREG (knob
default OFF), then swap under the knob and gate.
