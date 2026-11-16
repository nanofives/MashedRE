# RESULT RWC-NULL-DESTROY-GUARD (run 52, 2026-11-16)

## Verdict: BLOCKED (the guard cannot be removed yet: the objects come from init/load stand-ins that do not run)

- **The original passes no 0 object to any of the ten guarded Destroy entries.** Four complete original-side runs (PIDs 22236 r1, 23600 r2noasi, 20568 c0_4e6e00, 16988 c0_4c5930b; run c0_4c5930, PID 19492, ended with rc 0xC0000005 and no message after `hooked`, inconclusive, re-run as c0_4c5930b), from
  the entry of AppDestroy 0x00402a40 on: 1036, 1204, 1786 and 930 calls to 0x004c5930, 0x004c5a60, 0x004e5700,
  0x004d41e0, 0x004c1cf0, 0x004c0c20, 0x004e6e00, 0x004c7650, 0x004e6920, 0x004e4d90, **0 with argument 0**. Before
  AppDestroy (boot to the main menu): 18 calls, 0 with argument 0.
- **The original's RpClumpDestroy 0x004e6e00 faults on 0:** a synthetic `RpClumpDestroy(0)` at the entry of 0x00402a40
  gives `access violation accessing 0x8` at 0x004e6e13 (`census_c0_4e6e00.txt`). Same read (0x00000008) as the port's
  core AV that started the guard (RESULT_RWC-FRAME-CLUMP.md 11.3: RwCore_004e6e00+0x15). The original's RwTexDictionaryDestroy 0x004c5930 faults on 0 the same way: `access violation accessing 0x8` at 0x004c5952 = 0x004c5930+0x22 (`census_c0_4c5930b.txt`), the address of the port's second core AV (RwCore_004c5930+0x22).
- **Every 0 the port passes comes from a stand-in that leaves the object 0.** So removing the guard (or a
  `MASHED_RWC_NULL_DESTROY_STRICT=1` knob) would AV on the frame route today. Per the brief, no knob, no PREREG, no build:
  the stand-ins are listed below and the row stops here.

## The 130 RpClumpDestroy(0) of IMG-5 = 0x004015a0 over records the stand-ins 0x00402240 / 0x00402590 left 0

Port log `D:/MashedWT/IMG-5-TEARDOWN-BODIES_data/run46/boots/def_on_img1_cp_trap1.log` (image ON, librw route), grouped
by the marker lines between destroys:

| port block (log lines) | zero / non-zero RpClumpDestroy | AppDestroy callee (re/match/s01/raw/00402a40.c) |
|---|---|---|
| 840..847 | 3 / 1, plus `0x004d41e0(0)` x2 | 0x00496ce0 (0x004d41e0 on DAT_00773094, DAT_00773088), 0x0041a3d0, 0x0041de70, 0x0041c2c0, 0x0041da80 |
| 849..857 | 8 / 0, plus `RwTexDictionaryDestroy(0)` x1 | 0x0041d890 (0x0041d6d0 over DAT_0063d298), 0x0041ccf0 (0x0041cb00 over DAT_0063ce20, then RwTexDictionaryDestroy(DAT_0063cdd0)), 0x0041c0e0 (0x0041beb0 over DAT_0063cab8) |
| 1702..1845 | **130 / 13** | 0x004015a0 |

0x004015a0 (re/match/s01/004015a0.c, the 13 records at 0x00636578, stride 0x68) calls RpClumpDestroy on a[0..3]
(+0x40) and b[0..5] (+0x50) of each record with no null check: 13 x 10 = 130 calls, plus the record clump (+0x00) only
when non-zero (13). The writer of a[] / b[] is 0x004025f0 (re/match/s01/00401690.c:104-105): `a[i] = FUN_00402240()`,
`b[i] = FUN_00402590()`. On the port both are stand-ins that return 0
(`mashedmod/src/mashed_re/Match/PortTop_004025f0.cpp:33,39`, log lines 714-715
`rva 0x00402240: stand-in, not run` / `rva 0x00402590: stand-in, not run` (PORT-TOP-04H)).

Original side, same function (`census_c0_4e6e00.txt`, PID 20568): at the entry of 0x00402a40 all 13 records have a
non-zero clump and **130 of 130 a[]/b[] slots non-zero**, and the teardown makes RpClumpDestroy calls with return
addresses 0x004015c8 x52 (a[]), 0x004015e0 x78 (b[]), 0x004015f7 x13 (clump), all non-zero.

## The other 15 port nulls and their sources

| port null | original value at 0x00402a40 entry (PID 20568) | port source of the 0 |
|---|---|---|
| 0x004d41e0(DAT_00773094), 0x004d41e0(DAT_00773088) in 0x00496ce0 | 0x0d656da0, 0x0d656dd4 | the writer 0x00496e40 (re/match/s16/00496e40.c:43,47) runs on the port as the hand piece `PortTop_Piece_00496e40` (HandTop_InitDataInput, Match/PortTop_00402750.cpp:31), not the matched body |
| RpClumpDestroy(DAT_0063c620) in 0x0041a3d0 | 0x0f0fb018 | writer 0x0041a1e0 (BTBPanel.dff load), port stand-in, log line 705 (PORT-TOP-04E Panel family) |
| RpClumpDestroy(DAT_0063d5e0) in 0x0041de70, (DAT_0063cdb4) in 0x0041c2c0, (DAT_0063d57c) in 0x0041da80 | 0x0f0fafe4, 0x0f0fafb0, 0x0f0faf7c | [UNCERTAIN] which Panel-family stand-in writes each (no writer in re/match for 0x0063d5e0 / 0x0063cdb4; 0x0063d57c is written by 0x0041d8b0, re/match/s04/0041d8b0.c:44). Port stand-ins in that family: 0x0041b450, 0x0041bec0, 0x0041cb10, 0x0041d6e0, 0x0041def0, 0x0041c100, 0x0041db90, 0x0041a1e0 (log lines 690-705) |
| 8 x RpClumpDestroy(0) from 0x0041d6d0 / 0x0041cb00 / 0x0041beb0 over DAT_0063d298 / DAT_0063ce20 / DAT_0063cab8 | the original's calls from these sites (return addresses 0x0041d6dc and others in `census_r2noasi.txt`) are all non-zero | [UNCERTAIN] the per-array init: the port's Panel-family stand-ins 0x0041d6e0, 0x0041cb10, 0x0041bec0 sit 0x10 past the three teardown loops; not traced |
| RwTexDictionaryDestroy(DAT_0063cdd0) in 0x0041ccf0 | 0x0f107d5c | writer 0x0041c320 (re/match/s04/0041c320.c:68, `endpointpanel.txd`); [UNCERTAIN] which port stand-in skips it |

The frame-route skip counts of run 45 (RESULT_RWC-FRAME-CLUMP.md 11.3: RpClumpDestroy 8, RwTextureDestroy 4, 0x004d41e0 2,
RwTexDictionaryDestroy 1) are first-8-per-RVA log caps on a 600-frame arm. The callers above are the same AppDestroy
callees on both RW routes. This row did not rerun the frame route (no code change).

## What removing the guard needs (not done here, scope)

1. 0x00402240 and 0x00402590 running (PORT-TOP-04H stand-ins: "RpGeometryCreate tree unbound"): clears 130 of 141 zero
   RpClumpDestroy calls.
2. The Panel family init (PORT-TOP-04E stand-ins, 0x0041a1e0 and the six listed) running: clears 11 RpClumpDestroy and the
   RwTexDictionaryDestroy(0).
3. 0x00496e40's matched body (or the two stores at re/match/s16/00496e40.c:43,47) on the ORIG_TOP path: clears the two
   0x004d41e0(0).
### Follow-up rows (suggested, for L0)

| suggested row | what it ports | nulls it clears |
|---|---|---|
| **PORT-TOP-04H-CLUMPBUILDERS** | the stand-ins 0x00402240 (1-triangle clump, 0x00401fe0) and 0x00402590 (2-triangle clump, 0x004022a0) behind 0x004025f0, so the 130 a[4]/b[6] slots (+0x40 / +0x50) of the 13 records at 0x00636578 hold real clumps (Match/PortTop_004025f0.cpp:33,39; blocker named there: "RpGeometryCreate tree unbound") | 130 RpClumpDestroy(0) in 0x004015a0 |
| **PORT-TOP-04E-PANELINIT** | the Panel-family init stand-ins 0x0041a1e0, 0x0041b450, 0x0041bec0, 0x0041c100, 0x0041cb10, 0x0041d6e0, 0x0041db90, 0x0041def0 (log lines 690-705, PORT-TOP-04E); the writers 0x0041d8b0 (DAT_0063d57c) and 0x0041c320 (DAT_0063cdd0) must run on that path | 11 RpClumpDestroy(0) in 0x0041a3d0 / 0x0041de70 / 0x0041c2c0 / 0x0041da80 / 0x0041d6d0 / 0x0041cb00 / 0x0041beb0, 1 RwTexDictionaryDestroy(0) in 0x0041ccf0 ([UNCERTAIN] per-global mapping, UNCERTAIN_REGISTER line RWC-NULL-DESTROY-GUARD) |
| **PORT-TOP-04E-PCVSINIT-STORES** | the matched 0x00496e40 (or its stores DAT_00773094 = 0x00496d60(), DAT_00773088 = 0x00496db0(), re/match/s16/00496e40.c:43,47) in place of the hand piece `PortTop_Piece_00496e40` | 2 x 0x004d41e0(0) in 0x00496ce0 |

Then RWC-NULL-DESTROY-GUARD re-opens: knob `MASHED_RWC_NULL_DESTROY_STRICT=1` (default OFF, PREREG first), with the
census above as its reference.

Once those run, the strict knob is the right shape (default OFF, PREREG first), and the census here is its reference: 0
zero-argument calls on the original.

## Original-side notes (not this row's scope)

- The original's own exit faults after teardown: rc 0xC0000005 in all five runs. With the exception handler (PID 20568)
  the fault is `MASHED.exe+0x1bbf59` = 0x005bbf59, read of 0x00000009, after the 0x004015a0 block. With the dev .asi
  loaded (run r1) the process ended earlier, in the 0x0047758c loop. Known class: `patch_mashed_clean_exit.py` /
  `skip_teardown` exist for dirty exits (re/analysis/patch_scripts_inventory_20260818.md:35,39). Not investigated.
- Run r1 loaded `mashed_re_dev.asi` and `mashed_qol.asi` from the private root (installed hooks; 5 RpClumpDestroy calls
  came from outside MASHED.exe, return addresses 0x5b3981xx). Runs r2noasi, c0_* had both files parked in
  `D:/MashedWT/RWC-NULL-DESTROY-GUARD_data/asi_parked/` (private root only; `original\` untouched), and both were moved back into the private root after the last run. The zero count is 0
  with and without them.
- The probe's synthetic call is made once, at the entry of 0x00402a40, through a Frida NativeFunction that catches the
  fault, so the run continues.

## Checks

| check | result |
|---|---|
| builds (VS2022, `MASHED_DDKOBJ=1`), `ddkobj.py check`, knob boot, self-test | not run: no code change in this row (BLOCKED before a knob) |
| G-CTRL / B / 12x4 captures | not run: top-down row, no code change |
| ledger | claimed for cmwjc4ttm3l5tp01583kahyhu (owner moved from cmwjbt3ma3jvjp015w20jm2gx) |

## Files

Committed: `orig_destroy_census.py` (probe), `run_census.sh` (driver: test-slot outside, mashed_lock inside), this RESULT.

Raw (not committed), `D:/MashedWT/RWC-NULL-DESTROY-GUARD_data/`, sha256:

- `census_c0_4c5930.console.txt` 6cdf7ebba9a93c7b4d1fc168045d71ad11f2c18a5feb23f5051c296b8eb2d0ea
- `census_c0_4c5930.txt` 7b5b14baad789a65b9fa37b8488e97ced29373260213bf7c45a145c7566e408c
- `census_c0_4c5930b.console.txt` d99dc53a8e336df226578b291c98df30d9291635ee44c814ed2ea0424cc27f22
- `census_c0_4c5930b.txt` 79b00834cdd8bd1df659d11e18b5960c56b7f7d0e8e3431cf83b0ab72fb5e972
- `census_c0_4e6e00.console.txt` a953cabe296f997460b114e749d6b4f01e7fbd8355f826ffc97866a98ee0f956
- `census_c0_4e6e00.txt` 92e6565aae8c8bb8cbe38158481b71aebb91b108cd6fdca7120c372d987b5731
- `census_r1.console.txt` 398026d6c73dace9f4312f2a3780f7267f294664404a1d130e8cca1607f62856
- `census_r1.txt` cced654bedd7087f3207e8d336abc9a91cc7ec1fd0e0ca14e1b6d0be3c537fc6
- `census_r2.console.txt` a0aee571037cb4b5eb252b8f46c3e9857c1fcd7bf4a573def3178b1f70fcc8b4
- `census_r2noasi.console.txt` 6b9c546412ee6e6171abcfe1022002af1b35b56287ec487c018fd97a04aa59d3
- `census_r2noasi.txt` d6dde7f4ef61d46c269adb929c73d874f2cf22c2a149bfd063d0341cf8df805a
- `asi_parked/mashed_qol.asi` 1567c95b4fdb38f27a1313f3857983f707867c0700b5ec99cc4988b57bf59df0
- `asi_parked/mashed_re_dev.asi` 906f8601201f69b4670bfef68b438b719e515e0e4e523f892d92c9f095b8a8ad
