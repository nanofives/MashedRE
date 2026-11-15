#!/usr/bin/env py -3.12
"""PORT-TOP-BODY-43DFD0: generate the exe-only wrappers of the callees of the provisional 0x0043dfd0 that had no exe body.
Writes mashedmod/src/mashed_re/Match/PortTopB43_<rva>.cpp and prints the exe_sources.rsp lines. Each wrapper includes the
callee's re/match source as C++ with MATCH_PORT and binds the source's own callees by name to exe bodies (table below).
Re-run after a source or binding change; the output is deterministic.
    py -3.12 verify/porttopbody43dfd0_20261114/gen_callee_tus.py [--write]"""
import pathlib, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
OUT = ROOT / "mashedmod/src/mashed_re/Match"
# rva: (source, exe name, status, {callee rva: (exe symbol, where)})
SPEC = {
    "0040acd0": ("re/match/s02/0040acd0.c", "Orig_0040acd0", "100%", {
        "00409ad0": ("PortTopB43_StandIn_00409ad0", "stand-in, no source"),
        "00409b00": ("PortTopB43_StandIn_00409b00", "stand-in, no source"),
        "00409e90": ("PortTopB43_StandIn_00409e90", "stand-in, no source"),
        "0040a130": ("PortTopB43_StandIn_0040a130", "stand-in, no source"),
        "0040a3a0": ("PortTopB43_StandIn_0040a3a0", "stand-in, no source"),
        "0040a650": ("PortTopB43_StandIn_0040a650", "stand-in, no source")}),
    "0040e170": ("re/match/s02/0040e170.c", "Orig_0040e170", "100%", {}),
    "0040e360": ("re/match/s02/0040e360.c", "Orig_0040e360", "100%", {}),
    "0042aa00": ("re/match/s06/0042aa00.c", "Orig_0042aa00", "76.8%, ADMITTED (EQUIV)", {}),
    "004322c0": ("re/match/s08/004322c0.c", "Orig_004322c0", "100%", {
        "0042aa00": ("Orig_0042aa00", "Match/PortTopB43_0042aa00.cpp"),
        "0042f6b0": ("PortTopB43_004322c0_0042f6b0", "local copy in the source (100%, 0x0042f6b0)"),
        "00430830": ("PortTopB43_004322c0_00430830", "local copy in the source (100%, 0x00430830)"),
        "00430910": ("PortTopB43_004322c0_00430910", "local copy in the source (100% byte-identical since this row, 0x00430910); 0x0043dfd0 binds it too")}),
    "0042c1f0": ("re/match/s07/0042c1f0.c", "Orig_0042c1f0", "100%", {
        "00496900": ("SlotActiveThunk", "Match/MatchGFFU_00497450.cpp")}),
    "00432450": ("re/match/s08/00432450.c", "Orig_00432450", "100%", {
        "0042bfb0": ("MenuStateParamStore", "Match/MatchS07_0042bfb0.cpp"),
        "0042c1a0": ("StateAdvance2to3", "Match/MatchS07_0042c1a0.cpp (exe since PORT-TOP-BODY-43DFD0)")}),
    "004324a0": ("re/match/s08/004324a0.c", "Orig_004324a0", "100%", {
        "0042b930": ("MenuAlphaGet", "Match/MatchS07_0042b930.cpp"),
        "0042bf30": ("Post0042bf30", "Match/MatchS07_0042bf30.cpp"),
        "0042c1d0": ("RaceStateArrayZero", "Match/MatchS07_0042c1d0.cpp"),
        "0042c1f0": ("Orig_0042c1f0", "Match/PortTopB43_0042c1f0.cpp"),
        "0042c220": ("FUN_0042c220", "Match/MatchS07_0042c220.cpp"),
        "0042c280": ("Init42c280", "Match/MatchS07_0042c280.cpp"),
        "00432450": ("Orig_00432450", "Match/PortTopB43_00432450.cpp")}),
    "00432800": ("re/match/s08/00432800.c", "Orig_00432800", "100%", {
        "0040e480": ("CarSlotStateSet", "Match/MatchS02_0040e480.cpp"),
        "0042f500": ("GetDat0067ea64", "Match/MatchS07_0042f500.cpp"),
        "00430830": ("SplitScreenTrackAssignment", "Match/MatchS07_00430830.cpp"),
        "00430b60": ("MenuSlotCount", "Match/MatchS07_00430b60.cpp"),
        "00492d10": ("PortTop_Bound_00492d10", "Match/PortTop_00492d10.cpp (PORT-TOP-AUDIOTICK-STOPS, on the base since run 48)"),
        "00496900": ("SlotActiveThunk", "Match/MatchGFFU_00497450.cpp"),
        "00497450": ("Pred497450", "Match/MatchGFFU_00497450.cpp")}),
    "0042f400": ("re/match/s07/0042f400.c", "Orig_0042f400", "100%", {
        "00427780": ("FontText_StringTableLookup", "Match/MatchS06_00427780.cpp"),
        "004a2b60": ("PortTop_Sprintf04J_004a2b60", "Match/PortTop_00401000.cpp, CRT sprintf")}),
    "004307a0": ("re/match/s07/004307a0.c", "Prov_004307a0", "97.1%, PROVISIONAL (equiv NOT-PROVEN x87-region)", {
        "00429a70": ("LapFracGetBySlot", "Match/MatchS06_00429a70.cpp"),
        "00429a80": ("LapLapsGetBySlot", "Match/MatchS06_00429a80.cpp"),
        "00429a90": ("LapSecsGetBySlot", "Match/MatchS06_00429a90.cpp")}),
    "00495080": ("re/match/s16/00495080.c", "Prov_00495080", "100%, byte-identical with its statics 0x00494f40 / 0x00494fd0", {
        "004a2d30": ("RwCoreCrt_pow", "RwCore/RwCore_Crt.cpp, CRT pow")}),
    "0043d2a0": ("re/match/s08/0043d2a0.c", "Prov_0043d2a0", "54.3%, PROVISIONAL (equiv NOT-PROVEN call-regargs)", {
        "0040ad20": ("FrontendGlobalGet", "Match/MatchS02_0040ad20.cpp"),
        "0040b810": ("TimerGlobalsReset", "Match/MatchS02_0040b810.cpp"),
        # the source's six file-static register-convention callees (MATCH lines); ddkobj promotes MATCH statics to
        # externals, and FUN_0042ac50 (re/match/s08/004332a0.c) and FUN_0042ad10 (Match/MatchS06_0042ad10.cpp) already
        # exist under those names in the object build (LNK2005, run 47), so each local copy takes a unit-private name
        "0042ac00": ("PortTopB43_0043d2a0_0042ac00", "local copy in the source (static, 0x0042ac00)"),
        "0042ac50": ("PortTopB43_0043d2a0_0042ac50", "local copy in the source (static, 0x0042ac50)"),
        "0042ad10": ("PortTopB43_0043d2a0_0042ad10", "local copy in the source (static, 0x0042ad10)"),
        "0042ad90": ("PortTopB43_0043d2a0_0042ad90", "local copy in the source (static, 0x0042ad90)"),
        "0042add0": ("PortTopB43_0043d2a0_0042add0", "local copy in the source (static, 0x0042add0)"),
        "00432b30": ("PortTopB43_0043d2a0_00432b30", "local copy in the source (static, 0x00432b30)"),
        "00414120": ("CopyTable005f2a70To0089a384", "Frontend/SmallLeaves_t1.cpp (re/match/s03/h1_00414120.c, byte-identical)"),
        "00422b30": ("TimerArrayClear", "Match/MatchS05_00422b30.cpp"),
        "0042a9c0": ("ModeCodeLookup", "Match/MatchS06_0042a9c0.cpp"),
        "0042b920": ("ConstantGetter22", "Match/MatchS07_0042b920.cpp"),
        "0042d3e0": ("MenuEntryArrayInit", "Match/MatchS07_0042d3e0.cpp"),
        "00431d90": ("FrontendPanelFlagAdvance", "Match/MatchS07_00431d90.cpp"),
        "00431f30": ("FrontendPageIdDispatch", "Match/MatchS07_00431f30.cpp"),
        "00432800": ("Orig_00432800", "Match/PortTopB43_00432800.cpp"),
        "00472640": ("Set86ecc8", "Match/MatchS11_00472640.cpp")}),
}


def render(rva, spec):
    src, name, status, binds = spec
    L = ["// RVA-LINT: ORIGTOP-ONLY",
         "// PORT-TOP-BODY-43DFD0: exe-only port body of rva 0x%s = %s (%s), a callee on the path of the provisional" % (rva, src, status),
         "// 0x0043dfd0 (Match/ProvS08_0043dfd0.cpp). Reached only under MASHED_ORIG_TOP=1 MASHED_PROV_43DFD0=1. Never C4 by this",
         "// wrapper. Generated by verify/porttopbody43dfd0_20261114/gen_callee_tus.py.",
         "#ifdef MASHED_STANDALONE",
         "#define MATCH_PORT 1",
         "#define FUN_%s %s" % (rva, name)]
    for c, (sym, where) in sorted(binds.items()):
        L.append("#define FUN_%s %s   // %s" % (c, sym, where))
    L += ['extern "C" {', '#include "../../../../%s"' % src, "}", "#endif // MASHED_STANDALONE", ""]
    return "\n".join(L)


def main():
    write = "--write" in sys.argv
    for rva in sorted(SPEC):
        p = OUT / ("PortTopB43_%s.cpp" % rva)
        t = render(rva, SPEC[rva])
        if write:
            p.write_text(t, encoding="utf-8", newline="\n")
        print('"Match\\PortTopB43_%s.cpp"' % rva)


if __name__ == "__main__":
    main()
