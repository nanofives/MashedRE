// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005b1260 = re/match/s27/005b1260.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005b1260 PortTop_Bound_005b1260
#define FUN_005ab090 PortTop_AStop_005ab090   // named stop
#define FUN_005adfe0 PortTop_Bound_005adfe0
#define FUN_005ae010 PortTop_Bound_005ae010
#define FUN_005ae0b0 AudioSubStructZeroInit   // exe body (Audio/AudioRwsLeaves.cpp)
#define FUN_005aea10 PortTop_Bound_005aea10
#define FUN_005aeea0 AudioSemaphoreCreate   // exe body (Audio/AudioDSound.cpp)
#define FUN_005b1240 PortTop_AStop_005b1240   // named stop
#define FUN_005b1250 PortTop_AStop_005b1250   // named stop
#define FUN_005b1500 PortTop_Bound_005b1500
#define FUN_005b15e0 PortTop_AStop_005b15e0   // named stop
#define FUN_005b73b0 AudioFindExtension   // exe body (Audio/AudioLeaves_ab3.cpp)
#define FUN_005b8040 PortTop_Bound_005b8040   // exe body (Match/PortTop_005b8040.cpp)
extern "C" {
#include "../../../../re/match/s27/005b1260.c"
}
#endif // MASHED_STANDALONE
