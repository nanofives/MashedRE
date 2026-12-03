"""PLACEHOLDERS-RFWA-62: PLACEHOLDERS_RFWA.tsv, the placeholder inventory of the RFWA arm stack (rule 46).
    py -3.12 verify/raceload_20261203/placeholders/build_table.py <RFWA census json> <ROLOAD census json> <ref1 census dirs, comma list> <out.tsv> <mashed_re_ddk.map>
Rows = every placeholder, count-only stand-in, hand stand-in and named stop the RFWA stack (verify/savelink_20261023/stacks/
RFWA.txt -> ROLOADRWCA -> ROLOADRWC -> ROLOAD -> ROIMG) entered on the clean object build of 5808ab292 between boot and the
end of the census arm (exe census json: entry counters per exe symbol, census_exe.py). The classification of each symbol is
the ROWS table below (read from the source, file:line cited); the exe call counts and the at-anchor / race-frame snapshots
come from the census json; the real-body state from hooks.csv / re/match / PROVISIONAL.tsv / match_ledger.tsv / the exe
sources; the ref1 class from the ref1 census (ref1_census.py, classify rule of tickmap/classify.py) and, for an rva it lacks,
tickmap/classes_w2_w1.tsv."""
import csv, glob, json, os, re, sys
from pathlib import Path

W = Path(__file__).resolve().parents[3]
cen = json.loads(Path(sys.argv[1]).read_text())
cen2 = json.loads(Path(sys.argv[2]).read_text())
r1dir = Path(sys.argv[3])
outp = sys.argv[4]
calls = {r["target"]: r for r in cen["rows"]}
calls2 = {r["target"]: r for r in cen2["rows"]}

# kind: placeholder (returns without the original's work), count (counts and returns), hand (hand-written code in place of the
# original body), nothing (returns at once), stop (named stop), harness (no original counterpart: dev / determinism harness)
# fields: symbol(s), rva, kind, caller, knob, evidence, note
ROWS = [
    # ---- boot: WinMain 0x00492370 / AppInitialiseOnBootup 0x00402750 / SubsystemInit 0x00492270
    (["PortTop_HandPrelude", "HandTop_Prelude"], "-", "harness", "0x00492370 (PortTop_WinMain)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:573", "dev harness prelude before the matched WinMain; no original counterpart"),
    (["PortTop_HandPlaceWindow"], "-", "harness", "0x00492270 (PortTop_Bound_00492270)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:154", "dev-harness window placement after CreateWindow; no original counterpart"),
    (["PortTop_StandIn_004951f0"], "0x004951f0", "placeholder", "0x00493710", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00493710.cpp:81", "HardwareSetVideoMode: returns 1, the exe InitD3D9 picks the mode"),
    (["PortTop_Piece_00496e40", "PortTop_HandInit_DataInput", "HandTop_InitDataInput"], "0x00496e40", "hand", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:100", "PCVS_Init: piece 1 HandTop_InitDataInput (data wedge, boot chain, DirectInput)"),
    (["PortTop_Piece_00495350", "PortTop_HandInit_Movies"], "0x00495350", "hand", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:106", "HardwareShowIntroVideo: piece 2 HandTop_InitMovies"),
    (["PortTop_Piece_00403640", "PortTop_HandInit_Rasters", "HandTop_InitRasters"], "0x00403640", "hand", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:121", "BackBuffRasterOpen: piece 4 HandTop_InitRasters"),
    (["PortTop_Piece_00428390", "PortTop_HandInit_FrontendAssets", "HandTop_InitFrontendAssets"], "0x00428390", "hand", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:132", "FrontendStateSet: matched Orig_00428390 runs, then hand piece 5 HandTop_InitFrontendAssets (an addition)"),
    (["PortTop_PizFs_Init_004b6540"], "0x004b6540", "hand", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:142", "piz file system setup on the exe piz reader (Piz/PizReader.h); on the RW core route also PortTop_Bound_004b6640"),
    (["PortTop_PizFs_SetIdle_004b6560"], "0x004b6560", "placeholder", "0x00402750", "MASHED_OT_PIZCB (=1 calls the bound callback path)",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:161", "records the idle callback (0x00429290) and never calls it"),
    (["PortTop_PizFs_Mount_00495280", "PortTop_PizFs_Find"], "0x00495280", "hand", "0x00402750 and the loaders", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:175", "piz mount on the exe piz reader"),
    (["PortTop_PizFs_Unmount_004952f0"], "0x004952f0", "hand", "0x00402750 and the loaders", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:200", "piz unmount; on the RW core route PortTop_Bound_004b67a0 first, then the exe reader"),
    (["PortTop_PizFs_EntryLength_004b68f0"], "0x004b68f0", "hand", "piz readers", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:244", "entry length from the exe piz reader"),
    (["PortTop_StandIn04E_004caea0"], "0x004caea0", "placeholder", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:272", "returns a fake device whose SetRenderState records only"),
    (["PortTop_StandIn04E_00494c80"], "0x00494c80", "placeholder", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:306", "small.mpg graph setup, not run (SI)"),
    (["PortTop_StandIn04E_004113b0"], "0x004113b0", "placeholder", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:309", "0x24a3c block alloc, not run (SI)"),
    (["PortTop_StandIn04E_00558240"], "0x00558240", "placeholder", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:310", "RW raster create, not run (SI)"),
    (["PortTop_StandIn04E_004841d0"], "0x004841d0", "placeholder", "0x00402750", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:311", "0x006ce840 table init, not run (SI); DAT_007f0a30 stays 0"),
    (["PortTop_AInit_00429290"], "0x00429290", "placeholder", "0x004669b0 (matched, MASHED_OT_AUDIOINIT)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_004669b0.cpp:85", "string-arg calls inside the audio init, not run"),
    (["PortTop_Knob_005aef30"], "0x005aef30", "placeholder", "audio init closure", "MASHED_OT_AUDIOTHREAD_STANDIN (set by ROLOADRWCA; unset = named stop)",
     "mashedmod/src/mashed_re/Match/PortTop_Knob_005aef30.cpp:37", "returns param_1, starts no thread"),
    (["PortTop_StandInHIA_005c4ad0"], "0x005c4ad0", "placeholder", "HUDINIT-A closure (0x00427ca0)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_StandInsHIA.cpp:24", "96.7% source, residual outside L-115, not run"),
    (["PortTop_StandIn04G_004775b0"], "0x004775b0", "placeholder", "0x0040bbb0 (sfx.piz dictionaries)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_0040bbb0.cpp:101", "atomic / clump builder, not run (PORT-TOP-04G)"),
    (["PortTop_StandIn04G_0048ae00"], "0x0048ae00", "placeholder", "0x0040bbb0", "none",
     "mashedmod/src/mashed_re/Match/PortTop_0040bbb0.cpp:109", "clump builder, not run (PORT-TOP-04G)"),
    (["PortTop_StandIn04H_00402240"], "0x00402240", "placeholder", "0x004025f0 (perm clumps)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_004025f0.cpp:33", "1-triangle clump, returns 0"),
    (["PortTop_StandIn04H_00402590"], "0x00402590", "placeholder", "0x004025f0", "none",
     "mashedmod/src/mashed_re/Match/PortTop_004025f0.cpp:39", "2-triangle clump, returns 0"),
    (["PortTop_PWI_StandIn_004b5580"], "0x004b5580", "placeholder", "0x00411f30 (powerup init)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00411f30.cpp:35", "clump colour set, not run (callback 0x004b5560 has no matched source)"),
    (["RunTrackPowerupsScript"], "0x0047b9b0", "hand", "0x0045bae0 (PortTop_PWI_Call0045bae0)", "none (deviation L-114)",
     "mashedmod/src/mashed_re/Match/PortTop_0045bae0.cpp:78", "hand Lua runner Save::RunTrackPowerupsScript on the span 0x007f0a40"),
    (["PortTop_StandIn_004924f0", "DataZeroFill"], "0x004924f0", "hand", "0x00492370 (WinMain)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:135", "DataZeroFill (hand) under MASHED_OT_RACELOAD"),
    (["PortTop_StandIn_004960e0", "PortTop_HandSetOutputActive"], "0x004960e0", "hand", "0x00499820", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00499820.cpp:17", "PortTop_HandSetOutputActive + focus flag 0x0077391c"),
    # ---- RW core hand bodies (RwCore/RwCore_Hand.cpp, "HAND <rva>")
    (["RwCoreHand_005cb2a0"], "0x005cb2a0", "hand", "RW core matrix slot (case 0x11 via 0x004c40b0)", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:197", "hand naked asm of the matrix multiply"),
    (["RwCoreHand_004cca80"], "0x004cca80", "hand", "RW core freelist", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:122", "hand C of the freelist alloc"),
    (["RwCoreHand_004ccef0"], "0x004ccef0", "hand", "RwGlobals +0x108", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:36", "malloc thunk (std::malloc for CRT malloc 0x004a45fb)"),
    (["RwCoreHand_004ccf00"], "0x004ccf00", "hand", "RwGlobals +0x114", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:40", "calloc thunk (std::calloc for CRT calloc 0x004a467e)"),
    (["RwCoreHand_004cfdd0"], "0x004cfdd0", "hand", "RW core", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:59", "*(DAT_00911ae4 + a0 + 0x1c) = 0"),
    (["RwCoreHand_004dcf90"], "0x004dcf90", "hand", "RW core CPU probe", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:94", "CPUID probe"),
    (["RwCoreHand_004dcff0"], "0x004dcff0", "hand", "RW core CPU probe", "none", "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:98", "CPUID probe"),
    (["RwCoreHand_004dd050"], "0x004dd050", "hand", "RW core CPU probe", "none", "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:102", "CPUID probe"),
    (["RwCoreHand_004dd0b0"], "0x004dd0b0", "hand", "RW core CPU probe", "none", "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:107", "CPUID probe"),
    (["RwCoreHand_005cb404"], "0x005cb404", "hand", "0x004c7a70 case 0x11", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:167", "hand naked asm of the FPU control word set"),
    (["RwCoreHand_Direct3DCreate9"], "0x004dd140", "hand", "0x004c7a70 (RwCore_004c7a70.cpp:33)", "none",
     "mashedmod/src/mashed_re/RwCore/RwCore_Hand.cpp:25", "Direct3DCreate9 import thunk"),
    # ---- per frame: the frame machine wrapper PortTop_Bound_00492d30 (Match/PortTop_00492370.cpp:285)
    (["HandTop_FrameHarness", "PortTop_HandFrameBegin", "PortTop_HandFrameSwitch"], "-", "harness", "0x00492d30 wrapper (PortTop_Bound_00492d30)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:285", "deterministic frame cap and dev-harness steps; no original counterpart"),
    (["PortTop_StandIn05_0043dfd0", "PortTop_HandFrameMenu"], "0x0043dfd0", "hand", "0x00492d30 (matched)", "none (L-168: raise the match first)",
     "mashedmod/src/mashed_re/Match/PortTop_StandIns05.cpp:154", "frontend machine = hand menu navigation + input globals (HandTop_FrameMenu); on the RW core route also the phase ladder"),
    (["PortTop_HandFrameInputGlobals"], "0x00496530", "hand", "0x00492d30 wrapper (in the original: 0x00492d20 -> 0x004967e0 -> 0x00496530)",
     "none (selector MatchS15_00492d20.cpp:12 binds 0x004967e0 to PortTop_StandIn_004967e0)",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:294",
     "hand input globals 0x007f1044 / 0x007f1504 (exe_main.cpp:11139-11148); the original writes them in 0x00496530 (input cook, pcs "
     "0x00496552 / 0x00496568, every tick; ref1-recipe watch pi1, PLACEHOLDERS_followup.md). Corrected from '0x0043dfd0 (input-globals part)'"),
    (["PortTop_HandFrameGameFlow"], "-", "hand", "0x00492d30 wrapper", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:295", "the hand session (GameFlow_Update, the hand race) after every frame machine call, also in the race frame"),
    (["PortTop_StandIn_004967e0"], "0x004967e0", "nothing", "0x00492d20 (matched)", "none (MASHED_REPLAY makes it return)",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:276", "input poll: returns at once under the replay (no device); else the hand keyboard poll"),
    # ---- race load 0x0040d270 (matched, MASHED_OT_RACELOAD)
    (["PortTop_StandInRL_004074a0"], "0x004074a0", "count", "0x0040d270", "none (PortTop_0040d270.cpp:53 binds the stand-in; exe body Match/PortTop_004074a0.cpp exists)",
     "mashedmod/src/mashed_re/Match/PortTop_0040d270.cpp:53", "count-only"),
    (["PortTop_RL_0040d110", "PortTop_StandInRL_0040d110"], "0x0040d110", "count", "0x0040d270", "MASHED_OT_RL_D110=1 (its callees 0x0040cea0 / 0x0041a8d0 / 0x00420420 are named stops then)",
     "mashedmod/src/mashed_re/Match/PortTop_StandInsRL.cpp:197", "count-only: none of 0x00420420 / 0x0041a8d0 / 0x004220d0 runs (REPLAY-SIMRETURN-COMPARE-62 group A)"),
    (["PortTop_StandInRL_00411d90"], "0x00411d90", "count", "0x0040d270", "none (PortTop_0040d270.cpp:57)",
     "mashedmod/src/mashed_re/Match/PortTop_0040d270.cpp:57", "count-only"),
    # ---- render frame 0x00492e90 (RwCore_00492e90 on the RW core route)
    (["PortTop_RRStop_00487de0"], "0x00487de0", "stop", "0x0040bde0", "MASHED_OT_RR_STOPS=count (logs, returns 0)",
     "mashedmod/src/mashed_re/Match/PortTop_RenderFrameStops.cpp:78", "named stop in the first render frame after the race frame; the arm exits here"),
    # ---- RW callbacks 0x00493710 hands to 0x004cbc80 / 0x004cbc60: the RW core calls them on the frame route
    (["PortTop_Missing_004936f0"], "0x004936f0", "placeholder", "RW core (callback stored by 0x004cbc80)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00493710.cpp:91", "empty body that logs 'missing body'; the comment at :88-90 says it is never called, the census counts 1 call"),
    (["PortTop_Missing_00493700"], "0x00493700", "placeholder", "RW core (callback stored by 0x004cbc60)", "none",
     "mashedmod/src/mashed_re/Match/PortTop_00493710.cpp:92", "empty body that logs 'missing body'; called once on the RW core route (census)"),
    (["PortTop_Missing_00428450"], "0x00428450", "placeholder", "0x00493710 / boot loading disc", "MASHED_RWC_FRAME=1 (RwCore_00428450, matched)",
     "mashedmod/src/mashed_re/Match/PortTop_00493710.cpp:140", "loading-disc draw: not drawn off the RW core route"),
    (["PortTop_Missing_00495780"], "0x00495780", "placeholder", "0x00493710 (through 0x004951e0)", "MASHED_RWC_CORE=1 + MASHED_RWC_FRAME=1 (RACE-VFS-COURSELUA route)",
     "mashedmod/src/mashed_re/Match/PortTop_00493710.cpp:43", "HardwareInstallFileSystem: no-op off the RW core route"),
]

# ---- ROLOAD only (MASHED_RWC_CORE / RWC_FRAME / OT_AUDIOINIT off: the librw knob path)
ROWS += [
    ([f"PortTop_Sel04E_{r}"], f"0x{r}", "placeholder", "0x00402750", "MASHED_RWC_CORE=1 + MASHED_RWC_FRAME=1 (the RW core frame route runs the matched body)",
     f"mashedmod/src/mashed_re/Match/PortTop_00402750_Pieces.cpp:{ln}", "stand-in off the RW core frame route (SEL macro, :319)")
    for r, ln in (("0041b450", 325), ("00418980", 326), ("0041bec0", 327), ("0041cb10", 328), ("0041d6e0", 329), ("0041def0", 330),
                  ("0041c100", 331), ("0041db90", 332), ("0041a1e0", 333), ("0041eaa0", 334))
] + [
    (["PortTop_StandIn04E_004275d0"], "0x004275d0", "placeholder", "0x00402750 (PortTop_00402750_Call004275d0)", "MASHED_RWC_FRAME=1 (RW core body RwCore_004275d0)",
     "mashedmod/src/mashed_re/Match/PortTop_00552b60.cpp:140", "fonts family stand-in off the RW core route"),
    (["PortTop_StandIn04E_00427ca0"], "0x00427ca0", "placeholder", "0x00402750 (PortTop_00402750_Call00427ca0)", "MASHED_ORIG_TOP_RWMOD=1 or the RW core frame route",
     "mashedmod/src/mashed_re/Match/PortTop_00552b60.cpp:123", "fonts family stand-in, RWMOD off"),
    (["PortTop_Piece_004669b0", "PortTop_HandInit_Audio"], "0x004669b0", "hand", "0x00402750 (PortTop_AudioInit_004669b0)", "MASHED_OT_AUDIOINIT=1 (matched body)",
     "mashedmod/src/mashed_re/Match/PortTop_004669b0.cpp:95", "piece 3: exe audio, permdict.rws, menu music"),
    (["PortTop_HandCreateDevice"], "0x004c2fb0", "hand", "0x00493710 (MashedRw_EngineStart_004c2fb0)", "MASHED_RWC_CORE=1 (RwCore_EngineStart)",
     "mashedmod/src/mashed_re/LibRw/RwApiBind.cpp:169", "RwEngineStart on librw: the exe InitD3D9 device"),
    (["PortTop_HandRenderFrame"], "0x00492e90", "hand", "0x00492290 main loop (PortTop_StandIn_00492e90)", "MASHED_RWC_FRAME=1 (RwCore_00492e90, matched)",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:322", "the hand RenderFrame"),
    (["PortTop_HandPollKeyboard"], "0x004967e0", "hand", "0x00492d20 (PortTop_StandIn_004967e0)", "MASHED_REPLAY (returns at once)",
     "mashedmod/src/mashed_re/Match/PortTop_00492370.cpp:278", "hand keyboard poll (reached when the replay raw poll reports a device)"),
]
# ---- CRT hand stand-ins (RACE-TICK-STACK-63, L0 2026-12-03): exe bodies that do other work than the original's CRT function.
# Target rows from verify/racetick_20261203/stack63/targets_crt.py (all MashedCrt_* / PortTop_Crt_* symbols of the map).
ROWS += [
    (["PortTop_Crt_004a2cbd"], "0x004a2cbd", "hand", "0x00408a70, 0x00410860, 0x004111c0, 0x00411d90, 0x0045d460, 0x00462950, 0x00479330 and 0x00493710",
     "none (no exe route runs the original printf)", "mashedmod/src/mashed_re/Match/PortTop_00493710.cpp:95",
     "printf: vsnprintf into a 0x200-byte stack buffer and PortTop93_Log to mashed_re.log; the original writes through the stdout "
     "FILE (0x004a5f4a / 0x004a5fbf / 0x004a6047 / 0x004a2d18 under it, verify/racetick_20261203/stack63/tick1_bodies_1bd70d44b.tsv)"),
    (["MashedCrt_acos_004a3384"], "0x004a3384", "hand", "0x004093b0, 0x004252c0, 0x0046c7d0, 0x0046d570, 0x00481a30, 0x00487280 and 0x004783f0",
     "none", "mashedmod/src/mashed_re/Match/PortTop_CrtMath.cpp:21",
     "acos: hand x87 body for |x| < 1 (fsqrt / fpatan under cw 0x027f), std::acos otherwise; does not run the original's "
     "0x004a713b -> 0x004a7047 -> 0x004ae17b (__87except) -> 0x004a842d (_set_errno) path, which ref1 tick 1 enters 24 of 24 calls "
     "(verify/census_tick1_20261203/tick1_ordered.tsv); [UNCERTAIN] its effect, re/orchestrator/UNCERTAIN_REGISTER.md:122 (CRT-MATH-FINAL-FORM)"),
]
# ---- VS2022-compiled library bodies (parent ruling, run 63, on LIB-ROUTE-166): a binder `lib` rule of qhull-2002.1 links the
# VS2022 /Ox /fp:precise build of the vendored library in both builds, not the original's code (L-125). Class vs2022-lib, one row
# per rule, from the tree's re/tools/bind/state/*/rules.tsv (targets: verify/racetick_20261203/stack63/targets_crt.py).
for _rf in sorted((W / "re/tools/bind/state").glob("*/rules.tsv")):
    for _i, _ln in enumerate(_rf.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
        _f = _ln.split("\t")
        if len(_f) >= 4 and _f[0] == "lib" and _f[2] == "qhull-2002.1" and re.match(r"^[0-9a-f]{8}$", _f[1]):
            ROWS.append(([_f[3]], "0x" + _f[1], "vs2022-lib", "bound callers (lib route)", "none (HB-DDK-QHULL-LIB)",
                         f"{_rf.relative_to(W).as_posix()}:{_i}",
                         f"{_f[3]}: qhull-2002.1 compiled by VS2022 (/Ox /fp:precise, LIB-ROUTE-166 RESULT section 3), not the original's code"))
# librw routes: MashedRw_<name>_<rva> runs librw when neither RwCore_FrameRoute nor RwCore_Enabled holds (ROLOAD); on RFWA every
# entered route goes to the RW core (census RO_RFWA-c2; LibRw/RwApiBind.cpp, RwCore_FrameRoute / RwCore_Enabled first statement)
_seen = {x for r in ROWS for x in r[0]}
for _t, _r in sorted(calls2.items()):
    _m = re.match(r"MashedRw_\w+_([0-9a-f]{8})$", _t)
    if _m and _r["calls"] and _t not in _seen and ("0x" + _m.group(1)) not in {r[1] for r in ROWS}:
        ROWS.append(([_t], "0x" + _m.group(1), "hand (librw)", "RW API call sites", "MASHED_RWC_CORE=1 + MASHED_RWC_FRAME=1 (RW core route)",
                     "mashedmod/src/mashed_re/LibRw/RwApiBind.cpp", "librw route of the RW API function"))


def load_states():
    hooks = {}
    with open(W / "hooks.csv", encoding="utf-8", errors="replace") as f:
        rd = csv.reader(f); hdr = next(rd)
        for r in rd:
            if r and re.match(r"^(0x)?[0-9a-fA-F]{8}$", r[0]):
                hooks[int(r[0], 16)] = dict(zip(hdr, r))
    led = {}
    for l in open(W / "re/analysis/match_ledger.tsv", encoding="utf-8", errors="replace"):
        p = l.rstrip("\n").split("\t")
        if p and p[0].startswith("0x"):
            led[int(p[0], 16)] = p
    prov = {}
    for l in open(W / "re/match/PROVISIONAL.tsv", encoding="utf-8", errors="replace"):
        p = l.rstrip("\n").split("\t")
        if p and re.match(r"^(0x)?[0-9a-fA-F]{8}$", p[0]):
            prov[int(p[0], 16)] = p
    srcs = {}
    for fp in glob.glob(str(W / "re/match/**/*.c"), recursive=True):
        m = re.search(r"([0-9a-f]{8})\.c$", os.path.basename(fp))
        if m:
            srcs.setdefault(int(m.group(1), 16), []).append(os.path.relpath(fp, W).replace("\\", "/"))
    exe = "\n".join(p.read_text(encoding="utf-8", errors="replace") for p in (W / "mashedmod/src/mashed_re").rglob("*.cpp"))
    return hooks, led, prov, srcs, exe


hooks, led, prov, srcs, exe = load_states()


MAPSYM = set()
_mrx = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+[0-9a-fA-F]{8}\s")
for _l in open(sys.argv[5], encoding="latin-1"):
    _m = _mrx.match(_l)
    if _m:
        _n = _m.group(1)
        MAPSYM.add(_n[1:].split("@")[0] if _n.startswith("?") else _n.lstrip("_").split("@")[0])


def linked(rva):
    h = rva[2:]
    pats = ("PortTop_Bound_" + h, "Orig_" + h, "RwCore_" + h, "FUN_" + h, "RwCoreLift_" + h)
    return sorted(x for x in MAPSYM if x in pats or (x.startswith("PortTop_Local_") and x.endswith("_" + h)))


def state(rva):
    if not rva.startswith("0x") or " " in rva:
        return "-", ""
    a = int(rva, 16)
    h = hooks.get(a)
    c4 = bool(h) and h.get("confidence", "").strip().upper() == "C4"
    note = (h or {}).get("notes", "") if h else ""
    route = re.search(r"c4=([a-z-]+)", note or "")
    lk = linked(rva)
    port = (h or {}).get("port", "") if h else ""
    pv = prov.get(a)
    pvn = ""
    if pv and pv[5].startswith("n/a (hand)"):
        pvn = "; the hand body is listed in PROVISIONAL.tsv"
    if c4:
        return ("bound" if lk else "c4_unbound") + (f" (c4={route.group(1)})" if route else " (C4)"), f"linked: {','.join(lk) or 'none'}; port {port or '-'}{pvn}"
    if pv and not pvn:
        return f"PROVISIONAL {pv[4]}%", f"PROVISIONAL.tsv; linked: {','.join(lk) or 'none'}; port {port or '-'}"
    if a in srcs:
        pct = led[a][3] if a in led and len(led[a]) > 3 else "-"
        return f"source_not_c4 {pct}%", ";".join(srcs[a][:2]) + f"; linked: {','.join(lk) or 'none'}{pvn}"
    if h:
        return "no_source", f"hooks.csv {h.get('confidence', '')}{pvn}"
    return "no_row", pvn.lstrip('; ')


# ref1 census classes (tickmap/classify.py rule): A window, L load, M before the warp only, B later, C never
def ref1_classes():
    out = {}
    tm = W / "verify/raceload_20261203/tickmap/classes_w2_w1.tsv"
    for l in tm.read_text().splitlines()[1:]:
        p = l.split("\t"); out[int(p[0], 16)] = (p[-1], "tickmap/classes_w2_w1.tsv", [int(x) for x in p[2:8]])
    for r1d in [Path(x) for x in str(sys.argv[3]).split(",") if x]:
        pj = r1d / "prov.json"
        if not pj.exists():
            continue
        pf = json.loads(pj.read_text())
        snaps = pf.get("snaps") or {}
        end = None
        for k, v in snaps.items():
            if "004111c0" in k and ("#2" in k or "enter#2" in k):
                end = v
        anc = None
        for i, r in enumerate(pf["rows"]):
            a = int(r["rva"], 16)
            we = end["counts"][i] if end and "counts" in end else None
            an = r["calls_to_anchor"]
            w = (we - an) if we is not None else None
            if w and w > 0: c = "A"
            elif r["calls_to_anchor"] > (r["calls_before_warp"] or 0): c = "L"
            elif r["calls_total"] > r["calls_to_anchor"]: c = "B"
            elif r["calls_total"] == 0: c = "C"
            else: c = "M"
            out[a] = (c, "placeholders ref1 census " + r1d.name, [r["calls_before_warp"], r["calls_to_anchor"], r["calls_total"], an, we, w])
    return out


r1 = ref1_classes()
three = {"A": "A in window", "L": "A in window (load)", "M": "A in window (boot/menu)", "B": "B later", "C": "C never"}
hdr = ["rva", "caller", "what_runs_instead", "knob_for_real_body", "real_body", "ref1_class_window", "evidence", "stacks", "exe_symbols",
       "rfwa_calls", "rfwa_calls_to_anchor", "rfwa_calls_to_racefram_return", "roload_calls", "ref1_rule26_letter",
       "ref1_calls_before_warp/to_anchor/total/window_end", "note"]
out = ["	".join(hdr)]
for syms, rva, kind, caller, knob, ev, note in ROWS:
    h1 = [calls.get(s) for s in syms if calls.get(s) and calls[s]["calls"]]
    h2 = [calls2.get(s) for s in syms if calls2.get(s) and calls2[s]["calls"]]
    if kind == "hand (librw)" or any(x.startswith("PortTop_Sel04E_") or x == "PortTop_Missing_00428450" for x in syms):
        h1 = []   # RFWA: the RW core route (librw routes) / the matched body (Sel04E) runs, not a placeholder
    if not h1 and not h2:
        continue
    t1 = max((x["calls"] for x in h1), default=0)
    a1 = max(((x.get("at_anchor") or 0) for x in h1), default=0)
    f1 = max(((x.get("at_rf_leave") or 0) for x in h1), default=0)
    t2 = max((x["calls"] for x in h2), default=0)
    stacks = "+".join(n for n, h in (("RFWA", h1), ("ROLOAD", h2)) if h)
    st, stn = state(rva)
    cls, letter, r1c = "-", "-", ""
    if rva.startswith("0x") and " " not in rva and int(rva, 16) in r1:
        letter, srcn, vals = r1[int(rva, 16)]
        bw, ta, tt, an, we, w = (vals + [None] * 6)[:6]
        upto = we if we is not None else ta
        cls = "A in window" if (upto or 0) > 0 else ("B later" if (tt or 0) > 0 else "C never")
        r1c = f"{bw}/{ta}/{tt}/{we} ({srcn})"
    elif kind == "harness":
        cls = "n/a (no original counterpart)"
    elif rva == "-":
        cls = "n/a (no original rva)"
    else:
        cls = "not in a ref1 census"
    out.append("	".join([rva, caller, kind, knob, st + (f" [{stn}]" if stn else ""), cls, ev, stacks, ",".join(syms), str(t1), str(a1),
                          str(f1), str(t2), letter, r1c, note]))
Path(outp).write_text(chr(10).join(out) + chr(10), encoding="utf-8")
print(f"{len(out) - 1} rows")
