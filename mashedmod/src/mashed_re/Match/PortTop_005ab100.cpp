// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005ab100 = re/match/s25/005ab100.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005ab100 PortTop_Bound_005ab100
#define FUN_005509b0 RwCore_005509b0   // exe body (RwCore/RwCore_005509b0.cpp)
#define FUN_00550bc0 RwCore_00550bc0   // exe body (RwCore/RwCore_00550bc0.cpp)
#define FUN_005ab560 PortTop_Bound_005ab560   // exe body (Match/PortTop_005ab560.cpp)
#define FUN_005ab130 PortTop_Local_005ab100_005ab130   // file-local in this source
#define FUN_005ab200 PortTop_Local_005ab100_005ab200   // file-local in this source
extern "C" {
#include "../../../../re/match/s25/005ab100.c"
}
#endif // MASHED_STANDALONE
