// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005afa00 = re/match/s26/005afa00.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005afa00 PortTop_Bound_005afa00
#define FUN_004522d0 RwCore_004522d0   // exe body (RwCore/RwCore_004522d0.cpp)
#define FUN_005a9e40 AudioOutputNodeCbDispatch   // exe body (Audio/AudioDSound.cpp)
#define FUN_005a9ff0 PortTop_Bound_005a9ff0   // exe body (Match/PortTop_005a9ff0.cpp)
#define FUN_005aa060 PortTop_Bound_005aa060
#define FUN_005aa560 PortTop_Bound_005aa560
#define FUN_005ac9e0 PortTop_Bound_005ac9e0
#define FUN_005ad6a0 PortTop_Bound_005ad6a0
#define FUN_005ade90 PortTop_Bound_005ade90
#define FUN_005ae170 PortTop_Bound_005ae170   // exe body (Match/PortTop_005ae170.cpp)
#define FUN_005aea00 PortTop_Bound_005aea00
#define FUN_005b73b0 AudioFindExtension   // exe body (Audio/AudioLeaves_ab3.cpp)
extern "C" {
#include "../../../../re/match/s26/005afa00.c"
}
#endif // MASHED_STANDALONE
