// STANDIN-CLASS-25 (2026-12-03): exe-only port body of rva 0x004034a0 = re/match/s01/004034a0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP, where the caller selects the matched body over its hand
// stand-in (re/tools/bind/porttop_bind.py --profile standin25). Callees bind to exe bodies by name; a callee with no
// matched or admitted body is a named stop (Match/PortTop_StandinStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004034a0 PortTop_Bound_004034a0
#define FUN_004963e0 Orig_004963e0   // exe body (Match/PortTop_004963e0.cpp)
#define FUN_00496400 Orig_00496400   // exe body (Match/PortTop_00496400.cpp)
#define FUN_00498bc0 VideoGetRenderWidth   // exe body (Match/MatchS16_00498bc0.cpp)
#define FUN_00498bd0 VideoGetRenderHeight   // exe body (Match/MatchS16_00498bd0.cpp)
#define FUN_00498be0 PortTop_Bound_00498be0
#define FUN_00498bf0 RwCore_00498bf0   // exe body (RwCore/RwCore_00498bf0.cpp)
#define FUN_004c77c0 RwCore_004c77c0   // exe body (RwCore/RwCore_004c77c0.cpp)
extern "C" {
#include "../../../../re/match/s01/004034a0.c"
}
#endif // MASHED_STANDALONE
