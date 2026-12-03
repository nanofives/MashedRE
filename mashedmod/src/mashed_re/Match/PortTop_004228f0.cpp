// PORT-TOP-RENDERFRAME-492E90 (2026-11-21): exe-only port body of rva 0x004228f0 = re/match/s05/004228f0.c
// (L-126 provisional (re/match/PROVISIONAL.tsv), knob path only, not C4). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RENDERFRAME
// through the frame-render closure of 0x00492e90 (re/tools/bind/porttop_bind.py --profile renderframe). Callees bind to
// exe bodies by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RenderFrameStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004228f0 PortTop_Bound_004228f0
#define FUN_004cd070 RwCore_004cd070   // exe body (RwCore/RwCore_004cd070.cpp)
#define FUN_004cd140 RwCore_004cd140   // exe body (RwCore/RwCore_004cd140.cpp)
#define FUN_004cd2d0 PortTop_Bound_004cd2d0
extern "C" {
#include "../../../../re/match/s05/004228f0.c"
}
#endif // MASHED_STANDALONE
