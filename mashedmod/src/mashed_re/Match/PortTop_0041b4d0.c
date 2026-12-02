// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0041b4d0 = re/match/s03/h1_grp_0041ad60.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C3861 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0041b4d0 PortTop_Bound_0041b4d0
#define FUN_0040b890 PortTop_Bound_0040b890   // exe body (Match/PortTop_0040b890.cpp)
#define FUN_0040e340 GetLiveCarCount   // exe body (Match/MatchS02_0040e340.cpp)
#define FUN_0042a5d0 PortTop_Bound_0042a5d0
#define FUN_0042a6b0 PortTop_Bound_0042a6b0
#define FUN_004b3fc0 Orig_004b3fc0   // exe body (Match/PortTop_004b3fc0.cpp)
#define FUN_004b5190 RwCore_004b5190   // exe body (RwCore/RwCore_004b5190.cpp)
#define FUN_004b5260 PortTop_Bound_004b5260   // exe body (Match/PortTop_004b5260.cpp)
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
#define FUN_004c13e0 RwCore_004c13e0   // exe body (RwCore/RwCore_004c13e0.cpp)
#define FUN_004c5930 RwCore_004c5930   // exe body (RwCore/RwCore_004c5930.cpp)
#define FUN_004c5c80 RwCore_004c5c80   // exe body (RwCore/RwCore_004c5c80.cpp)
#define FUN_0041ad60 PortTop_Local_0041b4d0_0041ad60   // file-local in this source
#define FUN_0041adb0 PortTop_Local_0041b4d0_0041adb0   // file-local in this source
#define FUN_0041ae20 PortTop_Local_0041b4d0_0041ae20   // file-local in this source
#define FUN_0041ae60 PortTop_Local_0041b4d0_0041ae60   // file-local in this source
#define FUN_0041af00 PortTop_Local_0041b4d0_0041af00   // file-local in this source
#define FUN_0041b340 PortTop_Local_0041b4d0_0041b340   // file-local in this source
#define FUN_0041b440 PortTop_Local_0041b4d0_0041b440   // file-local in this source
#define FUN_0041b450 PortTop_Local_0041b4d0_0041b450   // file-local in this source
#define FUN_0041b520 PortTop_Local_0041b4d0_0041b520   // file-local in this source
#define FUN_0041b630 PortTop_Local_0041b4d0_0041b630   // file-local in this source
#define FUN_0041b660 PortTop_Local_0041b4d0_0041b660   // file-local in this source
#define RpClumpDestroy RwCore_004e6e00   // 0x0041b444 call 0x4e6e00
#include "../../../../re/match/s03/h1_grp_0041ad60.c"
#endif // MASHED_STANDALONE
