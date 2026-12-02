// PORT-TOP-RENDERFRAME-492E90 (2026-11-21): exe-only port body of rva 0x00484360 = re/match/racepath/00484360.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RENDERFRAME
// through the frame-render closure of 0x00492e90 (re/tools/bind/porttop_bind.py --profile renderframe). Callees bind to
// exe bodies by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RenderFrameStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00484360 PortTop_Bound_00484360
#define FUN_004292c0 UtilWritePtr   // exe body (Match/MatchS06_004292c0.cpp)
#define FUN_004292d0 FUN_004292d0   // exe body (Match/MatchS06_004292d0.cpp)
#define FUN_0047c270 PortTop_Bound_0047c270
#define FUN_0047c2d0 PortTop_Bound_0047c2d0
#define FUN_004e5820 RwCore_004e5820   // exe body (RwCore/RwCore_004e5820.cpp)
#define FUN_00543dc0 PortTop_Bound_00543dc0   // exe body (Match/PortTop_00543dc0.cpp)
#define FUN_00543e00 PortTop_Bound_00543e00
#define FUN_00550bc0 RwCore_00550bc0   // exe body (RwCore/RwCore_00550bc0.cpp)
#define FUN_0055dec0 UtilDeref55dec0   // exe body (Util/UtilLeaves_ab6.cpp)
#define FUN_00484280 PortTop_Local_00484360_00484280   // file-local in this source
extern "C" {
#include "../../../../re/match/racepath/00484360.c"
}
#endif // MASHED_STANDALONE
