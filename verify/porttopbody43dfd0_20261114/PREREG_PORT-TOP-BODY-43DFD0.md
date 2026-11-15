# PREREG PORT-TOP-BODY-43DFD0: the provisional body of 0x0043dfd0 as the frontend machine on the ORIG_TOP path

Run 47, 2026-11-14. Committed alone, before any arm. Top-down row (WORKER_RULES "Row kinds"): both builds,
`ddkobj.py check`, knob boots, self-tests, the menu walk. No G-CTRL, no B, no 12 captures x 4 on the default path.

## Change

One new knob, `MASHED_PROV_43DFD0=1`, default OFF, read only under `MASHED_ORIG_TOP=1`:

1. `PortTop_StandIn05_0043dfd0` (Match/PortTop_StandIns05.cpp), the callee of the matched frame machine 0x00492d30,
   runs `PortTop_HandFrameInputGlobals` (the hand keyboard -> MASHED input globals write, the stand-in of the input
   poll's writes) and then `ProvBody_0043dfd0`, the provisional body re/match/s08/0043dfd0.c (PROVISIONAL.tsv, 19.2%,
   NOT-PROVEN, source unchanged since 01f650ae0 = the source RO-MENU-DIV-43DFD0 measured IDENTICAL-FOR-3324 in the
   original). The hand menu navigation (`PortTop_HandFrameMenu`) does not run under the knob. Off: unchanged.
   This applies on both ORIG_TOP routes: the replay oracle route (librw fallback renderer) and the RW core frame route
   (`MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1`), where it takes the place of the RWC-FRAME-CLUMP run 46 phase-ladder
   stand-in (orch/RWC-FRAME-CLUMP 9f48df42f, not on orch/integration).
2. The provisional wrapper Match/ProvS08_0043dfd0.cpp binds each callee that has an exe body of its own matched or
   admitted source to that body by name, instead of the counting stub. Callees with a 100% source and no exe body get
   new exe-only wrappers (`RVA-LINT: ORIGTOP-ONLY`). Callees whose source is below 100% run only with an `equiv.py`
   verdict: EQUIV rows go to ADMITTED.tsv, NOT-PROVEN rows to PROVISIONAL.tsv (knob path only). A callee that keeps a
   counting stub is a named stand-in with its reason and its call count logged at the end of the run.
   `re/tools/provbodies/gen_wrapper.py` gets the binding table so the wrapper regenerates byte-identical.
3. `MASHED_PROV_43DFD0_SELFTEST=1` keeps its meaning (one SEH-guarded call at WinMain), now with the bound callees.

Default path, knob-off ORIG_TOP path: no change (all new TUs are ORIGTOP-ONLY and reached only from the knob).

## Arms (each inside `test-slot` -> `mashed_lock.py run`, private root `D:/MashedWT/PORT-TOP-BODY-43DFD0_root`)

| arm | build | env | expected |
|---|---|---|---|
| vs_off / ddk_off | both | `MASHED_ORIG_TOP=1`, 600 frames | 0 after 600 frames, logs as on the integration head |
| RO_ROIMG-b43off | object | RO arm, stack ROIMG (image ON) | first NEW block `0x00898c00` at record 17 against og1 (RO-ORACLE-GATE run 46), self-test 0 fails |
| RO_B43IMG-b43on | object | RO arm, stack B43IMG = ROIMG + `MASHED_PROV_43DFD0=1` | see "Pass" |
| vs_b43N / ddk_b43N | both | frame route `MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1 MASHED_RWC_FRAME_N=120` + `MASHED_PROV_43DFD0=1` | `DAT_0067eca4` 1 -> 2 -> 3 driven by the body, exit 0x5257F001 after present 120, stand-in counts logged |
| vs_frameN / ddk_frameN | both | frame route, knob off | as RWC-FRAME-CLUMP run 44 (0x5257F001 after present 120) |
| selftest_on / off | VS | `MASHED_ORIG_TOP=1` +/- `MASHED_PROV_43DFD0_SELFTEST=1` | rc 0, the `[prov-43dfd0] self-test` line names its result |
| walk | VS | 12 nav-demo captures, knob path, `MASHED_PROV_43DFD0` OFF / OFF / ON / ON | OFF pair equal to each other; ON recorded as the knob's behaviour (the hand menu does not run under it, so no P1 claim) |

Reference: the original's replay race `D:/MashedWT/RO-ORACLE-GATE_data/og1` (RO-ORACLE-GATE run 46, `--clock tick
--boot --q0 0x40000000`, warp at tick 300, 600 records). Compare: `re/frida/detorig_ticks.py` (NEW-block verdict,
masks `re/frida/warp_normalize.tsv,re/frida/replay_masks.tsv`) and `re/frida/detorig_firstdiv.py` with the exe map.

## Pass for this row

- Both builds, `ddkobj.py check` with every substituted 100% unit IDENTICAL (refusals named), self-tests PASS by name.
- RO_B43IMG-b43on: no NEW block in the blocks the body writes (`0x0067ec00`, `0x0067e800`, `0x00898800`, `0x00898c00`,
  `0x007d6000`) at record 17 or earlier records than the off arm, and the first NEW block moves past record 17, or the
  first NEW block at or before 17 is named with its writer and the callee responsible. Any NEW block after it is
  reported with its first writer, not fixed here unless the fix is a binding of this row.
- Frame route: the body drives `DAT_0067eca4` to 3 on both builds with the calls the ladder stand-in skipped
  (0x0043d2a0, 0x004325c0) made by the body.
- Every remaining stand-in callee is named with its reason and its call count in the arms.
