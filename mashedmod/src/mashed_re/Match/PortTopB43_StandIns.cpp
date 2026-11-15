// RVA-LINT: ORIGTOP-ONLY
// PORT-TOP-BODY-43DFD0: named stand-ins for the six callees of 0x0040acd0 (re/match/s02/0040acd0.c, the switch on
// DAT_008a9584 at 0x0040acd0: case 1 0x00409b00, 2 0x0040a130, 3 0x0040a650, 5 0x0040a3a0, 4 0x00409e90, 6 0x00409ad0).
// None of the six has a re/match source or an exe body. Each counts its calls and logs its first one. Reached only under
// MASHED_ORIG_TOP=1 MASHED_PROV_43DFD0=1 through Match/PortTopB43_0040acd0.cpp. Not bodies of these RVAs.
#ifdef MASHED_STANDALONE
#include <cstdio>

extern "C" {
unsigned g_PortTopB43_StandInCalls[6];
static const char* const s_name[6] = {"0x00409ad0", "0x00409b00", "0x00409e90", "0x0040a130", "0x0040a3a0", "0x0040a650"};
static void Hit(unsigned i) {
    if (g_PortTopB43_StandInCalls[i]++ == 0)
        if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
            std::fprintf(f, "[ORIG_TOP] [prov-43dfd0] stand-in %s (callee of 0x0040acd0, DAT_008a9584 = %d): first call\n",
                         s_name[i], *reinterpret_cast<volatile int*>(0x008a9584u));
            std::fclose(f);
        }
}
void PortTopB43_StandIn_00409ad0(void) { Hit(0); }
void PortTopB43_StandIn_00409b00(void) { Hit(1); }
void PortTopB43_StandIn_00409e90(void) { Hit(2); }
void PortTopB43_StandIn_0040a130(void) { Hit(3); }
void PortTopB43_StandIn_0040a3a0(void) { Hit(4); }
void PortTopB43_StandIn_0040a650(void) { Hit(5); }
void PortTopB43_LogStandIns(const char* when) {
    if (std::FILE* f = std::fopen("mashed_re.log", "a")) {
        std::fprintf(f, "[ORIG_TOP] [prov-43dfd0] %s: 0x0040acd0 callee stand-ins", when);
        for (unsigned i = 0; i < 6; ++i) std::fprintf(f, " %s=%u", s_name[i], g_PortTopB43_StandInCalls[i]);
        std::fprintf(f, "\n");
        std::fclose(f);
    }
}
}
#endif // MASHED_STANDALONE
