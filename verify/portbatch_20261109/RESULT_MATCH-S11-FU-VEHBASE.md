# MATCH-S11-FU-VEHBASE: PARKED again (L-111 (a) adopted the ORIG_TOP route; swap committed, not built or gated)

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

## Where it stopped (second park, 2026-11-09)

Resumed after PORT-ORIGTOP-SIZE. Per-row review done, PREREG committed alone (`5fe6cb2e7`), swap committed
(`129251b58`). Not built, not gated: the build was waiting on a merge-train PRIORITY-HOLD / SOLO when the lead
parked the row for L-111 (a). It never started.

Per-row outcome of the review (detail in PREREG_MATCH-S11-FU-VEHBASE.md):
- **Plain swap, committed (7):** 0x0046c7b0, 0x0046cbb0, 0x0046dbe0, 0x0046d4a0, 0x0046c750, 0x0046c730, 0x0046baa0.
  - Each now compiles `Match/MatchS11_<rva>.cpp` in both targets under the hand name.
  - The hand bodies and the SubStateCallees record-routing helper are deleted.
  - The only difference left is the pre-first-race null-base window (the region reads 0 there). 0x0046d4a0 /
    0x0046baa0 return 1 there instead of 0.
- **Not plain (3):**
  - 0x0046d7f0: needs the control-block accel byte at 0x007f1a14 / 0x007f103c produced in the exe, in place of
    `g_launchAccelByte`.
  - 0x0046d780: needs the asi-only C3 FUN_00422b50 (counter at 0x008995bc) in the exe.
  - 0x00417cf0: has no exe body (AI mode 8 stubbed; its exe_file comes from a comment the scanner bound).

To resume:
1. Build this branch with `MASHED_NO_DEPLOY=1`.
2. Gate with `re/tools/port_batch_bisect.py --tag VEHBASE --heads <7 rvas> --exe-off D:/MashedWT/PORT-BATCH-FRONTEND_data/exe_batch/mashed_re.exe --exe-on <this build>`.
   The OFF exe `b5598a02` is this branch's code before the swap: `git diff cf43eab8f 684ea33b2 -- mashedmod` is empty.
3. Bisect by rebuilding with halves if anything moves.
4. Backfill the port column for the 7 rows.
