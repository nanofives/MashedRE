// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005af8f0 = re/match/s26/005af8f0.c
// (L-126 admitted (re/match/ADMITTED.tsv, EQUIV)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005af8f0 PortTop_Bound_005af8f0
#define FUN_005af260 PortTop_Bound_005af260
#define FUN_005afa00 PortTop_AStop_005afa00   // named stop
#define FUN_005afcf0 PortTop_AStop_005afcf0   // named stop
#define FUN_005b09c0 PortTop_Bound_005b09c0
#define FUN_005b0bb0 PortTop_AStop_005b0bb0   // named stop
#define FUN_005b1110 PortTop_Bound_005b1110
extern "C" {
#include "../../../../re/match/s26/005af8f0.c"
}
#endif // MASHED_STANDALONE
