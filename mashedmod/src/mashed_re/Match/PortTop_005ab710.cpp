// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005ab710 = re/match/s25/005ab710.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005ab710 PortTop_Bound_005ab710
#define FUN_00550950 RwCore_00550950   // exe body (RwCore/RwCore_00550950.cpp)
#define FUN_005509b0 RwCore_005509b0   // exe body (RwCore/RwCore_005509b0.cpp)
#define FUN_00550bc0 RwCore_00550bc0   // exe body (RwCore/RwCore_00550bc0.cpp)
#define FUN_005ab980 PortTop_Bound_005ab980   // exe body (Match/PortTop_005ab980.cpp)
extern "C" {
#include "../../../../re/match/s25/005ab710.c"
}
#endif // MASHED_STANDALONE
