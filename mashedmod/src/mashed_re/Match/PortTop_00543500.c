// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00543500 = re/match/rwtb/00543500.c
// (match.py BYTE-IDENTICAL, hooks.csv C4 c4=match). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// C unit (BIND-CUNCLEAN-AS-C, re/tools/bind/porttop_bind.py): as C++ (MATCH_PORT, VS2022) the source fails
// with C2632 (state/bulk/cpp_unclean.txt); cl compiles a .c as C, same exe symbol, C-linkage callees.
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00543500 PortTop_Bound_00543500
#define FUN_004cb190 RwCore_004cb190   // exe body (RwCore/RwCore_004cb190.cpp)
#define FUN_004d5480 RwCore_004d5480   // exe body (RwCore/RwCore_004d5480.cpp)
#define FUN_004d54d0 RwCore_004d54d0   // exe body (RwCore/RwCore_004d54d0.cpp)
#define FUN_004d54f0 RwCore_004d54f0   // exe body (RwCore/RwCore_004d54f0.cpp)
#define FUN_004d55b0 RwCore_004d55b0   // exe body (RwCore/RwCore_004d55b0.cpp)
#define FUN_004d6e70 RwCore_004d6e70   // exe body (RwCore/RwCore_004d6e70.cpp)
#define FUN_004d7100 RwCore_004d7100   // exe body (RwCore/RwCore_004d7100.cpp)
#define FUN_004ec130 RwCore_004ec130   // exe body (RwCore/RwCore_004ec130.cpp)
#define FUN_00540340 RwCore_00540340   // exe body (RwCore/RwCore_00540340.cpp)
#define FUN_00540510 RwCore_00540510   // exe body (RwCore/RwCore_00540510.cpp)
#define FUN_005405c0 PortTop_BulkStop_005405c0   // named stop
#define FUN_005412d0 RwCore_005412d0   // exe body (RwCore/RwCore_005412d0.cpp)
#define FUN_00541d40 PortTop_BulkStop_00541d40   // named stop
#include "../../../../re/match/rwtb/00543500.c"
void *PortTop_Keep_00543500 = (void *)PortTop_Bound_00543500;   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
