# RESULT PORT-TOP-TEARDOWN-TABLE-5F99B0 (VOID)

Verdict: VOID. The stop at 0x004540C0 (slot 0x005F99F0, teardown table 0x005f99b0 entry 1, called from `_Orig_0045b930` in AppDestroy)
recorded in `RESULT_PORT-TOP-AUDIOTICK-IMGTRAP-4568A0.md` ("Knob boots") does not occur on orch/integration 38a6f3ae5.
No source change, no tracker change. Top-down row: no G-CTRL, no B, no captures, no menu walk.

## Setup
- Branch `orch/PORT-TOP-TEARDOWN-TABLE-5F99B0` from `orch/integration` 38a6f3ae56e088cf446f3a83d2437144945d9d37.
- Private root `D:/MashedWT/PORT-TOP-TEARDOWN-TABLE-5F99B0_root` (copy of the IMGTRAP-4568A0 root, `original\mashed_image.bin` replaced
  by this build's, sha256 prefix 81cc77758ffe93ac, 434400 bytes).
- Builds with `MASHED_NO_DEPLOY=1`: VS2022 Build OK (exit 0), object build `MASHED_DDKOBJ=1` Build OK (exit 0).
- `ddkobj.py check`: IDENTICAL 1547/1590, DIFFERENT 28, not-in-map 15, units linked 1533/1741, 9 refusals
  (`externalized-static-register-convention`=5, `wrapper-redefines-globals`=4). No substitution of this row's.
- mashed_lock status before the run: free, no PRIORITY-HOLD or SOLO.

## Arms
Command: `ARMS_STEP=PORT-TOP-TEARDOWN-TABLE-5F99B0 ARMS_ROOT=D:/MashedWT/PORT-TOP-TEARDOWN-TABLE-5F99B0_root
ARMS_EXTRA="MASHED_PORTSTATE_IMAGE=1 MASHED_CODE_TRAP=1 MASHED_OT_CODEPTR=1"` under
`test-slot py -3.12 <orch-wt>\re\orchestrator\mashed_lock.py run --label PORT-TOP-TEARDOWN-TABLE-5F99B0 -- py -3.12
verify/portorigtop_20261113/audiotick_stops_arms.py vs_audio ddk_audio`. Console: `verify/portorigtop_20261113/imgtrap_5f99b0_arms.out`.

| arm | build | rc | "004540C0" / "execute original" / "CODEPTR] STOP" lines | AppDestroy 0x00402a40 | WinMain 0x00492370 | [OT_TIMER] |
|---|---|---|---|---|---|---|
| vs_audio | VS2022 | 0 | 0 | enter, returned | returned 0 after 600 frames | PASS, 0 of 8413 checks failed |
| ddk_audio | object | 0 | 0 | enter, returned | returned 0 after 600 frames | PASS, 0 of 8413 checks failed |

Both logs show `[portstate-image] loaded ... mashed_image.bin: 3 ranges, 434252 bytes`, so the image path was active.
The IMGTRAP-4568A0 arms ended at 0x004540C0 after 15.4 s / 16.5 s. These end through teardown.
[UNCERTAIN] which commit between IMGTRAP-4568A0 and 38a6f3ae5 removed the stop: not bisected (one attempt only).

## Raw files (not committed)
- `D:/MashedWT/PORT-TOP-TEARDOWN-TABLE-5F99B0_data/vs_audio.log` sha256 468c55cce7887b2ce2606f564891b549514908a6519bf3a62e2ae1b373575958
- `D:/MashedWT/PORT-TOP-TEARDOWN-TABLE-5F99B0_data/ddk_audio.log` sha256 8e459965f6d717b7a2585898a88c229360a9ff7acd2fbd886ae9f4580fea5cf7
- Build logs `D:/MashedWT/PORT-TOP-TEARDOWN-TABLE-5F99B0_build_vs.log` (dd2826ff4902...), `_build_ddk.log` (18d5371e6f71...), `_ddkcheck.log` (cdf3eeb93885...).
