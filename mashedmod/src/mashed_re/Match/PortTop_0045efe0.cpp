// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x0045efe0 = re/match/s10/0045efe0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0045efe0 PortTop_Bound_0045efe0
#define FUN_0045e0f0 PortTop_Bound_0045e0f0
#define FUN_00472650 PortTop_Bound_00472650
#define FUN_004b44f0 PortTop_Bound_004b44f0
#define FUN_005a66d0 PortTop_Bound_005a66d0
#define FUN_005a6d60 PortTop_Bound_005a6d60
#define FUN_005a6dc0 PortTop_Bound_005a6dc0
extern "C" {
#include "../../../../re/match/s10/0045efe0.c"
}
#endif // MASHED_STANDALONE
