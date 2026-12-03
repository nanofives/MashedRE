// RACE-BIND-C4-BULK (2026-11-21): exe-only port body of rva 0x00459000 = re/match/s09/00459000.c
// (hooks.csv C4 c4=frida-replay (L-128)). Reached on the exe only under MASHED_ORIG_TOP + MASHED_OT_RACELOAD
// through the race-load census (verify/bindbulk_20261121/tools/bulk_bind_gen.py). Callees bind to exe bodies
// by name; a callee with no matched or admitted body is a named stop (Match/PortTop_BulkStops.cpp).
// RVA-LINT: ORIGTOP-ONLY
#ifdef MASHED_STANDALONE
#define MATCH_PORT 1
#define FUN_00459000 PortTop_Bound_00459000
#define FUN_004576b0 AnyActive4576b0   // exe body (Match/MatchS09_004576b0.cpp)
#define FUN_00458920 PK_458920   // exe body (Match/MatchS09_00458920.cpp)
#define FUN_00458d00 PortTop_Bound_00458d00   // exe body (Match/PortTop_00458d00.cpp)
#define FUN_00458dd0 PortTop_Bound_00458dd0   // exe body (Match/PortTop_00458dd0.c)
#define FUN_004769a0 ParticleEmitter_SetPosition   // exe body (Match/MatchS12_004769a0.cpp)
#define FUN_004769d0 ParticleEmitter_SetVelocity   // exe body (Match/MatchS12_004769d0.cpp)
#define FUN_004769f0 ParticleEmitter_SetColour   // exe body (Match/MatchS12_004769f0.cpp)
#define FUN_00476a30 ParticleEmitter_SetScalar   // exe body (Match/MatchS12_00476a30.cpp)
#define FUN_00476d00 MultiArrayScatter476d00   // exe body (Match/MatchS12_00476d00.cpp)
#define FUN_00476df0 PortTop_Bound_00476df0   // exe body (Match/PortTop_00476df0.cpp)
#define FUN_00484cf0 PortTop_Bound_00484cf0   // exe body (Match/PortTop_00484cf0.cpp)
#define FUN_004c1340 PortTop_Bound_004c1340   // exe body (Match/PortTop_004c1340.cpp)
#define FUN_004c1520 PortTop_Bound_004c1520   // exe body (Match/PortTop_004c1520.cpp)
#define FUN_004c39b0 RwCore_004c39b0   // exe body (RwCore/RwCore_004c39b0.cpp)
#define FUN_004c3ac0 RwCore_004c3ac0   // exe body (RwCore/RwCore_004c3ac0.cpp)
#define FUN_004584e0 PortTop_Local_00459000_004584e0   // file-local in this source
#define FUN_00458a40 PortTop_Local_00459000_00458a40   // file-local in this source
extern "C" {
#include "../../../../re/match/s09/00459000.c"
}
extern "C" { void *PortTop_Keep_00459000 = (void *)PortTop_Bound_00459000; }   // anchor: BulkRefs /include
#endif // MASHED_STANDALONE
