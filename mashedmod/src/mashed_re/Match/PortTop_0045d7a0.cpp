// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x0045d7a0 = re/match/s10/0045d7a0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0045d7a0 PortTop_Bound_0045d7a0
#define FUN_004417e0 PortTop_Bound_004417e0
#define FUN_00467210 PortTop_Bound_00467210   // exe body (Match/PortTop_00467210.cpp)
#define FUN_00472820 PortTop_Bound_00472820   // exe body (Match/PortTop_00472820.cpp)
#define FUN_004728a0 PortTop_Bound_004728a0   // exe body (Match/PortTop_004728a0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
extern "C" {
#include "../../../../re/match/s10/0045d7a0.c"
}
#endif // MASHED_STANDALONE
