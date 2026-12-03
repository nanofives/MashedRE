// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005ab090 = re/match/s25/005ab090.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005ab090 PortTop_Bound_005ab090
#define FUN_00550670 PortTop_Bound_00550670   // exe body (Match/PortTop_00550670.cpp)
#define FUN_005ab100 PortTop_AStop_005ab100   // named stop
#define FUN_005ab710 PortTop_AStop_005ab710   // named stop
extern "C" {
#include "../../../../re/match/s25/005ab090.c"
}
#endif // MASHED_STANDALONE
