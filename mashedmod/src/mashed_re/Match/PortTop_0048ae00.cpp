// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x0048ae00 = re/match/s14/0048ae00.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_0048ae00 PortTop_Bound_0048ae00
#define FUN_0040bb30 Search40bb30   // exe body (Match/MatchS02_0040bb30.cpp)
#define FUN_0042a5d0 PortTop_Bound_0042a5d0
#define FUN_004770c0 Orig_004770c0   // exe body (Match/PortTop_004770c0.cpp)
#define FUN_004b3f90 RwCore_004b3f90   // exe body (RwCore/RwCore_004b3f90.cpp)
#define FUN_004b52f0 RwCore_004b52f0   // exe body (RwCore/RwCore_004b52f0.cpp)
#define FUN_004b6480 Orig_004b6480   // exe body (Match/PortTop_004b6480.cpp)
#define FUN_004c0b30 RwCore_004c0b30   // exe body (RwCore/RwCore_004c0b30.cpp)
#define FUN_004c1040 RwCore_004c1040   // exe body (RwCore/RwCore_004c1040.cpp)
#define FUN_004e69a0 RwCore_004e69a0   // exe body (RwCore/RwCore_004e69a0.cpp)
#define FUN_004e6e00 RwCore_004e6e00   // exe body (RwCore/RwCore_004e6e00.cpp)
#define FUN_004e7e30 Orig_004e7e30   // exe body (Match/PortTop_004e7e30.cpp)
#define FUN_005449f0 PortTop_Bound_005449f0   // exe body (Match/PortTop_005449f0.cpp)
#define FUN_00544a70 PortTop_Bound_00544a70
#define FUN_00544ad0 PortTop_Bound_00544ad0
#define FUN_00544bf0 PortTop_RLStop_00544bf0   // named stop
extern "C" {
#include "../../../../re/match/s14/0048ae00.c"
}
#endif // MASHED_STANDALONE
