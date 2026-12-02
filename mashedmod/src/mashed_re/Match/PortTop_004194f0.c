// PORT-OT-RACE (2026-11-16): exe-only port body of rva 0x004194f0 = re/match/s03/h1_00418a30.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load closure of 0x0040d270 (verify/ro_20261116/rltools/rl_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_RaceLoadStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C3861 (state/raceload/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_004194f0 PortTop_Bound_004194f0
#define FUN_0040bb30 Search40bb30   // exe body (Match/MatchS02_0040bb30.cpp)
#define FUN_00413c70 PortTop_Bound_00413c70
#define FUN_00418e50 PortTop_Bound_00418e50
#define FUN_00418e70 PortTop_Bound_00418e70
#define FUN_00419100 PortTop_RLStop_00419100   // named stop
#define FUN_004197e0 PortTop_RLStop_004197e0   // named stop
#define FUN_00419fd0 PortTop_Bound_00419fd0
#define FUN_00419ff0 PortTop_Bound_00419ff0
#define FUN_0042a5d0 PortTop_Bound_0042a5d0
#define FUN_0042a6b0 PortTop_Bound_0042a6b0
#define FUN_0042fe50 PortTop_Bound_0042fe50
#define FUN_004661a0 PortTop_Bound_004661a0
#define FUN_00476df0 PortTop_Bound_00476df0   // exe body (Match/PortTop_00476df0.cpp)
#define FUN_004770c0 Orig_004770c0   // exe body (Match/PortTop_004770c0.cpp)
#define FUN_004b3f90 RwCore_004b3f90   // exe body (RwCore/RwCore_004b3f90.cpp)
#define FUN_004b3fc0 Orig_004b3fc0   // exe body (Match/PortTop_004b3fc0.cpp)
#define FUN_004b5190 RwCore_004b5190   // exe body (RwCore/RwCore_004b5190.cpp)
#define FUN_004b52c0 RwCore_004b52c0   // exe body (RwCore/RwCore_004b52c0.cpp)
#define FUN_004b6520 Orig_004b6520   // exe body (Match/PortTop_004b6520.cpp)
#define FUN_004c0b30 RwCore_004c0b30   // exe body (RwCore/RwCore_004c0b30.cpp)
#define FUN_004c5c80 RwCore_004c5c80   // exe body (RwCore/RwCore_004c5c80.cpp)
#define FUN_004e69a0 RwCore_004e69a0   // exe body (RwCore/RwCore_004e69a0.cpp)
#define FUN_004e7e30 Orig_004e7e30   // exe body (Match/PortTop_004e7e30.cpp)
#define FUN_00418a00 PortTop_Local_004194f0_00418a00   // file-local in this source
#define FUN_00418a30 PortTop_Local_004194f0_00418a30   // file-local in this source
#define FUN_00418de0 PortTop_Local_004194f0_00418de0   // file-local in this source
#define FUN_00418e30 PortTop_Local_004194f0_00418e30   // file-local in this source
#define FUN_00419090 PortTop_Local_004194f0_00419090   // file-local in this source
#define FUN_004190f0 PortTop_Local_004194f0_004190f0   // file-local in this source
#define FUN_00419480 PortTop_Local_004194f0_00419480   // file-local in this source
#define FUN_00419760 PortTop_Local_004194f0_00419760   // file-local in this source
#define FUN_0041a060 PortTop_Local_004194f0_0041a060   // file-local in this source
#define FUN_0041a180 PortTop_Local_004194f0_0041a180   // file-local in this source
#include "../../../../re/match/s03/h1_00418a30.c"
#endif // MASHED_STANDALONE
