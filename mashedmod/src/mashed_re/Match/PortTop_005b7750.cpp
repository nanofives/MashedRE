// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005b7750 = re/match/s27/005b7750.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005b7750 PortTop_Bound_005b7750
#define FUN_005ad0b0 PortTop_Bound_005ad0b0
#define FUN_005ad6a0 PortTop_Bound_005ad6a0
#define FUN_005b0df0 PortTop_Bound_005b0df0
#define FUN_005b1160 RingHeaderInit   // exe body (Audio/RingHeaderInit.cpp)
#define FUN_005b1260 PortTop_AStop_005b1260   // named stop
#define FUN_005b78c0 PortTop_AStop_005b78c0   // named stop
extern "C" {
#include "../../../../re/match/s27/005b7750.c"
}
#endif // MASHED_STANDALONE
