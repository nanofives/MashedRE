#!/usr/bin/env py -3.12
"""Generate Match/ProvS08_0043dfd0.cpp: the L-126 provisional body of 0x0043dfd0 compiled in mashed_re.exe.
Every callee prototype in re/match/s08/0043dfd0.c (lines `FUN_x(...);` and `thunk_FUN_x(...);` before the body) is bound by
name to the exe body in BIND (PORT-TOP-08: 0x0043c000; PORT-TOP-BODY-43DFD0: the rest), or else renamed ProvStub_<name> and
given a counting stub body (returns 0, logs its first call). Output goes to stdout:
    py -3.12 re/tools/provbodies/gen_wrapper.py > mashedmod/src/mashed_re/Match/ProvS08_0043dfd0.cpp"""
import re, sys, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[3]
src = (ROOT / "re/match/s08/0043dfd0.c").read_text(encoding="utf-8", errors="replace").splitlines()
protos = []
for l in src[140:256]:
    m = re.match(r'^((?:undefined4|undefined|void|int|float|char|ulonglong)\s+(?:__fastcall\s+)?)((?:thunk_)?FUN_00[0-9a-f]{6})\((.*)\);\s*$', l)
    if m and m.group(2) != "FUN_0043dfd0":
        protos.append((m.group(1), m.group(2), m.group(3)))
# callee -> (exe symbol, where, status). Status names the evidence class of the body that runs (L-126).
BIND = {
    "FUN_0040acd0": ("Orig_0040acd0", "Match/PortTopB43_0040acd0.cpp", "100%; its 6 callees are stand-ins"),
    "FUN_0040ad20": ("FrontendGlobalGet", "Match/MatchS02_0040ad20.cpp", "100%"),
    "FUN_0040ad30": ("UtilSet8a95ac", "Match/MatchS02_0040ad30.cpp", "100%"),
    "FUN_0040b810": ("TimerGlobalsReset", "Match/MatchS02_0040b810.cpp", "100%"),
    "FUN_0040e170": ("Orig_0040e170", "Match/PortTopB43_0040e170.cpp", "100%"),
    "FUN_0040e360": ("Orig_0040e360", "Match/PortTopB43_0040e360.cpp", "100%"),
    "FUN_0040e470": ("CarSlotStateGet", "Match/MatchS02_0040e470.cpp", "100%"),
    "FUN_0040e480": ("CarSlotStateSet", "Match/MatchS02_0040e480.cpp", "100%"),
    "FUN_00413f90": ("TimerGetBasePtr", "Match/MatchS08FU_00413f90.cpp", "100%"),
    "FUN_00414120": ("CopyTable005f2a70To0089a384", "Frontend/SmallLeaves_t1.cpp", "byte-identical, relocheck OK (match_ledger PASS)"),
    "FUN_00422b30": ("TimerArrayClear", "Match/MatchS05_00422b30.cpp", "100%"),
    "FUN_004298c0": ("Clear67d99c_x4", "Match/MatchS06_004298c0.cpp", "100%"),
    "FUN_00429aa0": ("GameStateSlotsFill", "Match/MatchS06_00429aa0.cpp", "100%"),
    "FUN_0042aa00": ("Orig_0042aa00", "Match/PortTopB43_0042aa00.cpp", "76.8%, EQUIV, ADMITTED"),
    "FUN_0042ac90": ("MenuEntryGet", "Match/MatchS06_0042ac90.cpp", "100%"),
    "FUN_0042ae10": ("MenuReadinessCheckA", "Match/MatchS06_0042ae10.cpp", "100%"),
    "FUN_0042aeb0": ("MenuReadinessCheckB", "Match/MatchS07_0042aeb0.cpp", "byte-identical, relocheck OK (match_ledger PASS)"),
    "FUN_0042af50": ("MenuReadinessCheckC", "Match/MatchS07_0042af50.cpp", "100%"),
    "FUN_0042aff0": ("MenuButtonDetectA", "Match/MatchS07_0042aff0.cpp", "100%"),
    "FUN_0042b180": ("MenuButtonDetectB", "Match/MatchS07_0042b180.cpp", "100%"),
    "FUN_0042b310": ("MenuButtonDetectC", "Match/MatchS07_0042b310.cpp", "100%"),
    "FUN_0042b540": ("MenuButtonDetectD", "Match/MatchS07_0042b540.cpp", "100%"),
    "FUN_0042b770": ("MenuButtonDetectE", "Match/MatchS07_0042b770.cpp", "100%"),
    "FUN_0042b950": ("Set7f1a0c_1000", "Match/MatchS07_0042b950.cpp", "100%"),
    "FUN_0042b960": ("CarSlotInit1P", "Match/MatchS07_0042b960.cpp", "byte-identical, relocheck OK (match_ledger PASS)"),
    "FUN_0042b9e0": ("CarSlotAssign", "Match/MatchS07_0042b9e0.cpp", "byte-identical, relocheck OK (match_ledger PASS)"),
    "FUN_0042bb60": ("MenuTeamBalance", "Match/MatchS07_0042bb60.cpp", "byte-identical, relocheck OK (match_ledger PASS)"),
    "FUN_0042bf30": ("Post0042bf30", "Match/MatchS07_0042bf30.cpp", "100%"),
    "FUN_0042f400": ("Orig_0042f400", "Match/PortTopB43_0042f400.cpp", "100%"),
    "FUN_0042f500": ("GetDat0067ea64", "Match/MatchS07_0042f500.cpp", "100%"),
    "FUN_0042f6b0": ("MenuModeSync", "Match/MatchS07_0042f6b0.cpp", "100%"),
    "FUN_00430760": ("Orig08_00430760", "Match/PortTop_004332a0.cpp (local body of the admitted source)", "100%"),
    "FUN_004307a0": ("Prov_004307a0", "Match/PortTopB43_004307a0.cpp", "97.1%, NOT-PROVEN, PROVISIONAL"),
    "FUN_00430830": ("SplitScreenTrackAssignment", "Match/MatchS07_00430830.cpp", "100%"),
    "FUN_00430910": ("PortTopB43_004322c0_00430910", "Match/PortTopB43_004322c0.cpp (local copy in re/match/s08/004322c0.c)", "100%"),
    "FUN_004309b0": ("FrontendModeIndex", "Match/MatchS07_004309b0.cpp", "100%"),
    "FUN_00430b60": ("MenuSlotCount", "Match/MatchS07_00430b60.cpp", "100%"),
    "FUN_00431b30": ("Float67eaa8Get", "Match/MatchS07_00431b30.cpp (exe since PORT-TOP-BODY-43DFD0)", "100%"),
    "FUN_00431d00": ("CarSelectReset", "Match/MatchS07_00431d00.cpp", "byte-identical, as its callee 0x00431b80 (same source)"),
    "FUN_004322c0": ("Orig_004322c0", "Match/PortTopB43_004322c0.cpp", "100%"),
    "FUN_004324a0": ("Orig_004324a0", "Match/PortTopB43_004324a0.cpp", "100%"),
    "FUN_004325c0": ("MenuAnimTickTwin", "Match/MatchS08_004325c0.cpp", "100%"),
    "FUN_00432800": ("Orig_00432800", "Match/PortTopB43_00432800.cpp", "100%"),
    "FUN_0043c000": ("Orig_0043c000", "Match/PortTop_0043c000.cpp (PORT-TOP-08)", "100%"),
    "FUN_0043d2a0": ("Prov_0043d2a0", "Match/PortTopB43_0043d2a0.cpp", "54.3%, NOT-PROVEN, PROVISIONAL"),
    "FUN_0045b350": ("RwInitNullStub", "Match/MatchS09_0045b350.cpp", "100%"),
    "FUN_0046dc00": ("EntityFieldSet", "Match/MatchS11_0046dc00.cpp", "100%"),
    "FUN_00472640": ("Set86ecc8", "Match/MatchS11_00472640.cpp", "100%"),
    "FUN_00492340": ("CarSlotInit", "Match/MatchS15_00492340.cpp", "100%"),
    "FUN_00495080": ("Prov_00495080", "Match/PortTopB43_00495080.cpp", "byte-identical with its statics 0x00494f40 / 0x00494fd0"),
    "thunk_FUN_00493f70": ("RwCore_00493f70", "RwCore/RwCore_00493f70.cpp", "100%"),
    "thunk_FUN_00494460": ("IntroVideoClose", "Match/MatchS15_00494460.cpp", "100%"),
    "thunk_FUN_00494a80": ("FUN_00494a80", "Match/MatchS16_00494a80.cpp", "100%"),
}
# callees that keep a counting stub, with the reason (named stand-ins)
WHY = {
    "FUN_00402f40": "raw source (re/match/s01/raw, extern globals) has no port-includable form",
    "FUN_004098b0": "raw source (re/match/s01/raw, extern globals) has no port-includable form",
    "FUN_00409900": "raw source (re/match/s01/raw, extern globals, wprintf) has no port-includable form",
    "FUN_00409930": "raw source (re/match/s01/raw, extern globals) has no port-includable form",
    "FUN_0042f020": "register-argument callee (row, id), the provisional source calls it with no arguments",
    "FUN_00431b80": "arity: re/match/s08/0043dfd0.c passes one argument, re/match/s07/00431b80.c (byte-identical) takes three",
    "FUN_00494f30": "asi-only wrapper; its callee 0x00493fc0 has no exe body (movie-up branch, DAT_00771a04 != 0)",
    "thunk_FUN_00494480": "asi-only wrapper; its callees 0x004938e0 / 0x00493fc0 / 0x004942b0 have no exe body (movie-up branch)",
    "FUN_004323c0": "100% source, but it carries its own copies of 0x0042f6b0 / 0x00430830 / 0x00430910, which Match/PortTopB43_004322c0.cpp already compiles (one ORIG_TOP body per RVA, rva-lint)",
    "FUN_004a2c48": "__ftol: the provisional source converts with (int) at the four sites and makes no call",
}
missing = [n for _, n, _p in protos if n not in BIND and n not in WHY]
if missing:
    sys.exit("no binding or reason for: " + ", ".join(missing))
stubs = [(rt, n, p) for rt, n, p in protos if n not in BIND]
out = []
out.append("// RVA-LINT: ORIGTOP-ONLY")
out.append("// PROVISIONAL-BODIES (L-126 6a): provisional body of 0x0043dfd0 (re/match/s08/0043dfd0.c, 19.2% NOT-PROVEN,")
out.append("// PROVISIONAL.tsv) compiled in mashed_re.exe by VS2022 as C++ with MATCH_PORT. Never C4, never byte-matched.")
out.append("// Generated by re/tools/provbodies/gen_wrapper.py. PORT-TOP-BODY-43DFD0: %d of its %d callees bind by name to exe" % (len(protos) - len(stubs), len(protos)))
out.append("// bodies (table in the generator, status per callee below); %d keep a counting stub (named stand-ins, reason below)." % len(stubs))
out.append("// The body runs as the frontend machine under MASHED_ORIG_TOP=1 MASHED_PROV_43DFD0=1 (Match/PortTop_StandIns05.cpp),")
out.append("// and as the MASHED_PROV_43DFD0_SELFTEST=1 call (both default off).")
out.append("#define MATCH_PORT 1")
out.append("#ifdef MASHED_STANDALONE")
out.append("#include <cstdio>")
out.append("#include <cstdlib>")
out.append("#include <windows.h>")
for _, n, _p in protos:
    if n in BIND:
        sym, where, st = BIND[n]
        out.append("#define %s %s   // %s (%s)" % (n, sym, where, st))
    else:
        out.append("#define %s ProvStub_%s   // stand-in: %s" % (n, n, WHY[n]))
out.append("#define FUN_0043dfd0 ProvBody_0043dfd0")
out.append('extern "C" {')
out.append('#include "../../../../re/match/s08/0043dfd0.c"')
out.append("}")
out.append('extern "C" {')
out.append("unsigned g_ProvStubCalls_0043dfd0 = 0;")
out.append("unsigned g_ProvStubFirst_0043dfd0[%d];" % len(stubs))
out.append("static const char* const s_ProvStubName_0043dfd0[%d] = {%s};" % (len(stubs), ", ".join('"%s"' % n for _, n, _p in stubs)))
out.append("static void ProvStubHit(unsigned i) {")
out.append("    ++g_ProvStubCalls_0043dfd0;")
out.append("    if (g_ProvStubFirst_0043dfd0[i]++ == 0)")
out.append('        if (std::FILE* f = std::fopen("mashed_re.log", "a")) { std::fprintf(f, "[ORIG_TOP] [prov-43dfd0] stand-in %s: first call\\n", s_ProvStubName_0043dfd0[i]); std::fclose(f); }')
out.append("}")
for i, (rt, n, p) in enumerate(stubs):
    rt2 = rt.strip()
    ret = "" if rt2.startswith("void") else (" return 0;" if "float" not in rt2 else " return 0.0f;")
    out.append("%sProvStub_%s(%s) { ProvStubHit(%d);%s }" % (rt, n, p, i, ret))
out.append("// the stand-in call counts, one log line (PORT-TOP-BODY-43DFD0)")
out.append("void ProvBody_0043dfd0_LogStubs(const char* when) {")
out.append("    if (std::FILE* f = std::fopen(\"mashed_re.log\", \"a\")) {")
out.append("        std::fprintf(f, \"[ORIG_TOP] [prov-43dfd0] %s: stand-in calls %u:\", when, g_ProvStubCalls_0043dfd0);")
out.append("        for (unsigned i = 0; i < %d; ++i) std::fprintf(f, \" %%s=%%u\", s_ProvStubName_0043dfd0[i], g_ProvStubFirst_0043dfd0[i]);" % len(stubs))
out.append("        std::fprintf(f, \"\\n\");")
out.append("        std::fclose(f);")
out.append("    }")
out.append("}")
out.append("// MASHED_PROV_43DFD0_SELFTEST=1 (default off): one call of the provisional body after MainLoopInit (L-165), SEH-guarded, logged.")
out.append("int ProvBody_0043dfd0_SelfTest(void) {")
out.append("    char b[8];")
out.append('    if (GetEnvironmentVariableA("MASHED_PROV_43DFD0_SELFTEST", b, sizeof(b)) == 0 || b[0] != \'1\') return -1;')
out.append("    unsigned code = 0, at = 0; int ok = 1;")
out.append("    // run 48: the fault address (exe offset, against mashed_re.map) and the device global DAT_00771a0c at the call")
out.append("    const unsigned dev = *reinterpret_cast<const volatile unsigned*>(static_cast<unsigned long>(0x00771a0cu));")
out.append("    __try { ProvBody_0043dfd0(); } __except (code = GetExceptionCode(), at = static_cast<unsigned>(reinterpret_cast<unsigned long>(GetExceptionInformation()->ExceptionRecord->ExceptionAddress)), EXCEPTION_EXECUTE_HANDLER) { ok = 0; }")
out.append("    const unsigned base = static_cast<unsigned>(reinterpret_cast<unsigned long>(GetModuleHandleA(nullptr)));")
out.append("    unsigned distinct = 0; for (unsigned i = 0; i < %d; ++i) if (g_ProvStubFirst_0043dfd0[i]) ++distinct;" % len(stubs))
out.append('    if (std::FILE* f = std::fopen("mashed_re.log", "a")) { std::fprintf(f, "[ORIG_TOP] [prov-43dfd0] self-test %s code=%08x at=%08x (exe+0x%x) DAT_00771a0c=%08x stub calls=%u distinct stubs=%u of ' + str(len(stubs)) + r'\n", ok ? "returned" : "FAULT", code, at, ok ? 0u : at - base, dev, g_ProvStubCalls_0043dfd0, distinct); std::fclose(f); }')
out.append("    return ok;")
out.append("}")
out.append("}")
out.append("#endif // MASHED_STANDALONE")
sys.stdout.write("\n".join(out) + "\n")
