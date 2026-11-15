# RESULT PORT-TOP-BODY-43DFD0 (run 47): HANDOFF

Worker cmwh4mwi92i82mz1b8wnso9w1 (replaced cmwh2aiab, blocked on a claude2 .sh write prompt). Moved to claude3 first.
PREREG: `PREREG_PORT-TOP-BODY-43DFD0.md` (a662ac7b2, committed alone). Knob `MASHED_PROV_43DFD0`, default OFF. No default
flipped. Top-down row: no G-CTRL, no B, no 12 x 4 captures.

## Verdict

**HANDOFF.** Both builds link and the object-build check holds, but the knob-ON boot faults
(`0xC0000005`) inside the first call of the provisional body on both builds. The self-test names the same fault. The fault site
was not reached before the run 47 wind-down. The replay arms (RO_ROIMG-b43off, RO_B43IMG-b43on) and the menu walk were not
run: an arm that faults at frame 0 has nothing to compare.

## What changed on the branch

| commit | change |
|---|---|
| 33fda9fff | the previous worker's WIP, committed as found: callee wrappers `Match/PortTopB43_*.cpp`, `PortTopB43_StandIns.cpp`, the `PortTop_StandIns05.cpp` knob, the regenerated `ProvS08_0043dfd0.cpp`, `gen_wrapper.py` binding table, `gen_callee_tus.py`, stack `B43IMG.txt` |
| 135f51915 | (1) the object build links: `gen_callee_tus.py` gives the six file-static callees of `re/match/s08/0043d2a0.c` unit-private names `PortTopB43_0043d2a0_<rva>` (the first object build failed LNK2005: `_FUN_0042ac50` also defined by the 0x004332a0 unit, `_FUN_0042ad10` by `MatchS06_0042ad10`). (2) `re/match/s08/004322c0.c`: its local copy of 0x00430910 is now the one-if-per-test body of `re/match/s07/00430910.c`, indexed `DAT_007f0a40[DAT_0067f17c * 12 + DAT_0067f184]`: 61.7% -> 100%, all four functions of the file BYTE-IDENTICAL, relocheck OK. Only this row's wrapper includes that source. (3) three PROVISIONAL.tsv rows (below). (4) `ProvS08_0043dfd0.cpp` regenerated from `gen_wrapper.py` (comment labels only: the committed file still said "EQUIV, ADMITTED" for callees that have no ADMITTED row and are byte-identical) |
| this commit | `b43_arms.sh` (arm driver), `catch_av.py` (Frida first-AV catcher for the exe), this RESULT |

## Builds and the object-build check

- VS2022: `cmd /c "set MASHED_NO_DEPLOY=1&& mashedmod\build.bat"` OK, `mashed_re.exe` sha256 `f1544d77bdb305ba5f8e30b3108919d7a54406016b2656851f152b01f222f4ec`.
- Object build: `set MASHED_DDKOBJ=1` OK after 135f51915, `mashed_re_ddk.exe` sha256 `f43eaa727a56b83b1ad453bdd353dfc3d0e32e9e41a49b25faa14ff6fd50ed1d`.
- `scripts/lint_rva_bodies.py`: OK, 0 NEW (264 known, ORIGTOP-ONLY 257).
- `ddkobj.py check`: IDENTICAL 1264/1301, DIFFERENT 22, not-in-map 15, units linked 1237/1517, refusals 9
  (externalized-static-register-convention 5, wrapper-redefines-globals 4). No not-in-map row is this row's.

### Newly DIFFERENT against the same-base baseline

Baseline: `MATCH-RWT-PORT-FOLLOWUPS` worktree, merge base 198109d50 (= orch/integration head), DIFFERENT 19
(0x00401690 0x004332a0 0x0043c5b0 0x0045a3a0 0x00475a00 0x004929d0 0x00493710 0x00493900 0x00498510 0x00498810 0x004c0c20
0x004c0f00 0x00552890 0x005530f0 0x005533d0 0x005538a0 0x00554200 0x00554940 0x005572c0; the same 19 in RWC-FRAME-CLUMP).
This branch adds:

| rva | unit (exe symbol) | match.py --bytes | equiv.py @ fea5b5483 | class |
|---|---|---|---|---|
| 0x0042aa00 | `Orig_0042aa00` (Match/PortTopB43_0042aa00.cpp) | 76.8%, 57 bytes from +0x6 | EQUIV (existing ADMITTED.tsv row, EQUIV-ADMIT-1) | admitted |
| 0x00432b30 | `__ddkreg_00432b30`, the file-static copy in re/match/s08/0043d2a0.c | 74.2%, 955 bytes from +0x21 | NOT-PROVEN switch-table (ours +0x6e / orig 0x00432b9c, no relocated entries at ours +0x4e8) | provisional (new row) |
| 0x0043d2a0 | `Prov_0043d2a0` (Match/PortTopB43_0043d2a0.cpp) | 54.3%, first byte +0xf1 | NOT-PROVEN call-regargs (ours +0x2bb / orig 0x0043d578 call 0x42ac00, ebx/edx) | provisional (new row) |

0x004307a0 (97.1%, 5 bytes from +0x5a, equiv NOT-PROVEN x87-region, instruction 11 `fcomp m4[esp+0x4] | fcomp m4[esp+0x8]`)
is DIFFERENT in the first two checks of this run and leaves the list once its PROVISIONAL row exists: its unit now takes
`skip:provisional` and the object build keeps its VS2022 body (L-126 6a). x87 order: never admitted. 0x00430910 was
newly DIFFERENT in check 1 (the 61.7% local copy) and is IDENTICAL after the source fix.

### Callees bound to exe bodies: byte evidence

Every callee the provisional body binds whose source is below 100% by the match.py instruction score is whole-symbol
BYTE-IDENTICAL under `match.py --bytes` (the score counts against Ghidra's shorter function size), IDENTICAL in
BYTECHECK.tsv, and relocheck OK:
0x00414120 (72.7%), 0x0042aeb0 (91.1%), 0x0042b960 (90.9%), 0x0042b9e0 (96.3%), 0x0042bb60 (95.9%), 0x00431b80 (96.7%)
with 0x00431d00, 0x00494f40 (85.0%) with 0x00494fd0 / 0x00495080, and 0x0042ac00 (76.2%, equiv EQUIV [VALUE-FLOW]).
No ADMITTED row is needed for a byte-identical body. relocheck OK also on the 100% wrappers 0x0040acd0, 0x0040e170,
0x0040e360, 0x0042c1f0, 0x00432450, 0x004324a0, 0x00432800, 0x0042f400 and on 004322c0.c (four functions).
relocheck `unchecked` > 0 on 0x00494f40 (1), 0x00494fd0 (3) and 0x0042f400 (2): OK with unchecked relocations, recorded
as the tool printed it.

Named stand-ins left (counting stubs, reason in `gen_wrapper.py` WHY): 0x00402f40, 0x004098b0, 0x00409900, 0x00409930
(raw sources), 0x0042f020 (register arguments, source calls it with none), 0x00431b80 (arity: one argument vs three),
0x004323c0 (its file carries second copies of 0x0042f6b0 / 0x00430830 / 0x00430910), 0x00494f30 and thunk 0x00494480
(asi-only, movie-up branch), 0x004a2c48 (`__ftol`, the source makes no call). Plus the six 0x0040acd0 callees
(0x00409ad0, 0x00409b00, 0x00409e90, 0x0040a130, 0x0040a3a0, 0x0040a650: no source, no exe body). Their call counts were
not logged: no knob-ON run got past the first body call.

## Arms (VS = mashed_re.exe, DDK = mashed_re_ddk.exe; root D:/MashedWT/PORT-TOP-BODY-43DFD0_root)

All under `test-slot bash -c` with `mashed_lock.py run --label PORT-TOP-BODY-43DFD0` inside (`b43_arms.sh knob ...`).
The slot queue waited **736 s** (600 s memory wait, then all 8 slots busy), under 30 min.

| arm | env | result |
|---|---|---|
| vs_off | `MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600` | rc 0 after 21.0 s, `WinMain 0x00492370 returned 0 after 600 frames`, `MASHED_PROV_43DFD0 off` |
| ddk_off | same, object build | rc 0 after 21.3 s, same lines |
| vs_on | + `MASHED_PROV_43DFD0=1` | **rc 0xC0000005 after 3.1 s**. Last lines: `frame 0 before 0x004929d0: DAT_00771968 -1 -> 1 (DAT_0067ecb0=33 DAT_0067eca4=1 ...)`, then `MASHED_PROV_43DFD0 on`. No `[prov-43dfd0] call 1` line, no stand-in first-call line |
| ddk_on | same, object build | **rc 0xC0000005 after 4.3 s**, same last lines |
| selftest_on | `MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0_SELFTEST=1` | rc 0 after 600 frames. **Self-test: `[prov-43dfd0] self-test FAULT code=c0000005 stub calls=0 distinct stubs=0 of 10`** |
| vs_frameN | `MASHED_ORIG_TOP=1 MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1 MASHED_RWC_FRAME_N=120` | **rc 0xC0000005 after 2.0 s** after RW-core present call 1. The log (242 lines) has no `first frame` line: the fault is in the RW-core boot, before the run loop, so before 0x0043dfd0 is reached |
| vs_b43N | + `MASHED_PROV_43DFD0=1` | rc 0xC0000005 after 1.6 s, same point |
| ddk_frameN / ddk_b43N | object build | rc 0xC0000005 after 1.9 s / 2.1 s, same point |

Not run: RO_ROIMG-b43off and RO_B43IMG-b43on (the PREREG replay pair against og1), the knob-ON walk. Reason: the knob-ON
arm faults before its first body call returns.

## Fault site

Not found in this session. `catch_av.py` (Frida, first fatal exception with EIP, registers and exe-range stack values
resolved against the .map) was started on vs_on and sat in the test-slot queue at the wind-down. Next session: run it
(command under "Next"). Facts so far:
- The fault is inside `ProvBody_0043dfd0` or a callee it reaches before any stand-in: 0 stub calls in the self-test, and
  `PortTop_RunProv43dfd0` writes `call 1` only after the body returns.
- `PortTop_HandFrameInputGlobals` runs before the body on the knob path and runs on the off path too (vs_off passes), so
  it is not the fault by itself [UNCERTAIN: the order is input-globals then body on both paths; the catch settles it].

## [UNCERTAIN] items and proposed rows

1. Knob-ON fault site in the provisional 0x0043dfd0 path. Test: `catch_av.py` on vs_on and ddk_on (row: continue
   PORT-TOP-BODY-43DFD0).
2. The frame-route AV (`MASHED_RWC_FRAME_N=120`, knob off, after present 1) is not caused by this row: the fault comes
   before the run loop, and this row only changes code reached from 0x0043dfd0. Whether it reproduces on the orch/integration
   head build is not measured. Test: the same `vs_frameN` arm on an integration-head build (proposed row RWC-FRAME-BOOT-AV).
   The PREREG's frame-route pass leg (DAT_0067eca4 driven to 3) cannot run until it is fixed. The RWC-FRAME-CLUMP
   phase-ladder stand-in this row was to replace is on orch/RWC-FRAME-CLUMP (9f48df42f), not on orch/integration.
3. 0x00432b30 runs only as a static copy inside 0x0043d2a0's source, at 74.2%. Its own source `re/match/s08/00432b30.c`
   also scores 74.2%. Proposed match row: lift 0x00432b30 (switch-table NOT-PROVEN).

## Next

1. `test-slot bash -c "py -3.12 <orch-wt>/re/orchestrator/mashed_lock.py run --label PORT-TOP-BODY-43DFD0 -- py -3.12 verify/porttopbody43dfd0_20261114/catch_av.py <wt>/mashedmod/build/mashed_re.exe mashedmod/build/mashed_re.map D:\MashedWT\PORT-TOP-BODY-43DFD0_root D:/MashedWT/PORT-TOP-BODY-43DFD0_data/av_vs_on.json MASHED_WIN_POS=primary-bl MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0=1"`
   from the worktree, read `eip_sym` and `stack_sym`, fix the binding at fault, rebuild both, rerun vs_on / ddk_on.
2. Then the PREREG replay pair: `A4_RO_CKPT=0,1,17,18,299,301,600 bash verify/porttopbody43dfd0_20261114/b43_arms.sh ro ddk RO_ROIMG-b43off RO_B43IMG-b43on`,
   scored with `re/frida/detorig_firstdiv.py D:/MashedWT/RO-ORACLE-GATE_data/og1 D:/MashedWT/PORT-TOP-BODY-43DFD0_data/<arm> --exe-map mashedmod/build/ddkobj/mashed_re_ddk.map`.
3. Then the knob walk (OFF / OFF / ON / ON).

## Raw files (D:/MashedWT/PORT-TOP-BODY-43DFD0_data)

| file | sha256 |
|---|---|
| vs_off.log | f21bd7c578f01a108c6ac0b04cf920ac9b3c49e99085f2ec575746fe1a48b761 |
| ddk_off.log | 593cd2d022daeb7f28e2a7ae1d82b11258a1f16fe1547321e04e92488611d329 |
| vs_on.log | a4773b80befa0fdd4eaca4701e9a0b1e74a82995ed661c0e46e7d002c4d6ff98 |
| ddk_on.log | 884f492b45b6806a91c7f64d6245784bf7af718d69dde6a9bba37ae262417a1d |
| selftest_on.log | a1c1aad51dec7b5b47dc820f74af48d2abca1bd3b468ca581ad22269de03fecd |
| vs_frameN.log | a43d1c773c3b276b7d5ecc5fef8cff979e409a224bc24bd99964046e675c91eb |
| vs_b43N.log | 04743eb7c66a478fe235f42c87c5b29f8bf80ebcddc3444fa79b7da887f36bde |
| ddk_frameN.log | 1e24729dfae31ea0208440ca1ac8c62b21d427867e0cfdc55cb3b909b3ccd339 |
| ddk_b43N.log | 9024a8fe2b9d52d57639b3b4ad76c37f86ea3d3e384689fe4f9b30b7bc700fa3 |
| arms_knob.txt | 24cbabcd4702aee48f1eb947ef3acd5184dbbee23d33210a52f7208535e01019 |
| ddkcheck3.txt | 5082870b7dbc821e4e19f1dddc9a2f490df1ac06e456f4cbb2440f37116e94e3 |
| relocheck_callees.txt | 3e1d1ef9084536c0b4e63bdd7eaf82e1689c6f8310b97ccfc183ef18073c1544 |
| equiv/004307a0_0x004307a0.txt | 85c6391cabc05e7ff7a301f56741b329d9bdee02ecde25ead2e1e10283d143b7 |
| equiv/0043d2a0_0x0043d2a0.txt | ecf74fc0bff2a9b5308fed0a579682d40387cb598a67e545133dda339bb95db3 |
| equiv/0043d2a0_0x00432b30.txt | 2090618c46406f92c9fd8cd32728a8e4d81e9dc989bdaf75a703c9512c1eacf0 |
| equiv/0043d2a0_0x0042ac00.txt | 1ddd40002b09be08b873784ab5f7a539d5e46836bcca3f62c156e2220c3f2d8f |
