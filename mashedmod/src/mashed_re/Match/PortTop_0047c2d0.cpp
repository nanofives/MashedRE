// PORT-TOP-RENDERFRAME-492E90 (2026-11-21): exe-only port body of rva 0x0047c2d0 = re/match/s13/0047c2d0.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RENDERFRAME
// through the frame-render closure of 0x00492e90 (re/tools/bind/porttop_bind.py --profile renderframe). Callees bind to
// exe bodies by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RenderFrameStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0047c2d0 PortTop_Bound_0047c2d0
#define FUN_00478030 PortTop_Bound_00478030
#define FUN_0047c1f0 PortTop_Local_0047c2d0_0047c1f0   // file-local in this source
extern "C" {
#include "../../../../re/match/s13/0047c2d0.c"
}
#endif // MASHED_STANDALONE
