// PORT-TOP-RWAUDIO-TABLE-632BA8 (2026-11-13): exe-only port body of rva 0x005ba7f0 = re/match/s27/005ba7f0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_AUDIOINIT
// through the RW-audio init/shutdown table 0x00632ba8 that 0x005a5f60 walks for 0x005a5f00 (slots bound by the
// image code-pointer fix-up, Compat/PortTopCodePtrImage.inc). Callees bind to exe bodies by name;
// a callee with no matched or admitted body is a named stop (Match/PortTop_AudioStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_005ba7f0 PortTop_Bound_005ba7f0
#define FUN_005aab70 PortTop_Bound_005aab70
#define FUN_005baa60 PortTop_AStop_005baa60   // named stop
#define FUN_005bc750 PortTop_BootPatch_005bc750   // exe body (Match/PortTop_BootPatchAudioCom.cpp)
extern "C" {
#include "../../../../re/match/s27/005ba7f0.c"
}
#endif // MASHED_STANDALONE
