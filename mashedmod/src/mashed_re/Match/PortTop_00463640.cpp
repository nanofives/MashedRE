// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x00463640 = re/match/s10/00463640.c
// (L-126 admitted (re/match/ADMITTED.tsv, EQUIV)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00463640 PortTop_Bound_00463640
#define FUN_0040e350 GetRenderSubMode   // exe body (Match/MatchS02_0040e350.cpp)
#define FUN_0041efc0 PortTop_Bound_0041efc0
#define FUN_00420d80 PortTop_Local_00421160_00420d80   // exe body (Match/PortTop_00421160.cpp)
#define FUN_0045daf0 PortTop_Bound_0045daf0
#define FUN_0045e0f0 PortTop_Bound_0045e0f0
#define FUN_0046c7b0 PortTop_Bound_0046c7b0   // exe body (Match/PortTop_0046c7b0.cpp)
#define FUN_0046cc10 VehicleFloatFieldAsInt   // exe body (Match/MatchS11_0046cc10.cpp)
#define FUN_0046d6d0 PortTop_Bound_0046d6d0
#define FUN_00472650 PortTop_Bound_00472650
#define FUN_005a66d0 PortTop_Bound_005a66d0
#define FUN_005a6dc0 PortTop_Bound_005a6dc0
extern "C" {
#include "../../../../re/match/s10/00463640.c"
}
#endif // MASHED_STANDALONE
