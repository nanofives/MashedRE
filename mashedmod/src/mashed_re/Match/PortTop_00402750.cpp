// PORT-TOP-04E (L-96 top-down lane): exe-only port body of rva 0x00402750 AppInitialiseOnBootup = the matched source
// re/match/s01/00402750.c (match.py BYTE-IDENTICAL 739 B after the MGLOBAL conversion, relocheck OK 93/93). Reached only
// on the MASHED_ORIG_TOP path (WinMain 0x00492370 -> 0x00402750). Every callee binds by name, no raw-address call:
// a matched or existing exe body where one runs safely, else a hand piece (HandTop_InitRest split at this body's call
// points), the piz file system on the exe's piz reader, or a stand-in (Match/PortTop_00402750_Pieces.cpp).
#ifdef MASHED_STANDALONE

#define MATCH_PORT 1
#define FUN_00402750 Orig_00402750
// exe bodies
#define FUN_004d8560 UtilReturnOne4d8560                     // exe body, Util/UtilLeaves_ab6.cpp (returns 1)
#define FUN_004963e0 Orig_004963e0                           // matched, Match/PortTop_004963e0.cpp (BIND-CRT-STDIO-CALLERS)
#define FUN_004c2ed0 MashedRw_EngineGetModeInfo_004c2ed0     // RW: RwEngineGetModeInfo -> librw
#define FUN_004c2f00 MashedRw_EngineGetCurrentMode_004c2f00  // RW: RwEngineGetCurrentMode -> librw
#define FUN_00498bc0 VideoGetRenderWidth                     // matched, Match/MatchS16_00498bc0.cpp
#define FUN_00498bd0 VideoGetRenderHeight                    // matched, Match/MatchS16_00498bd0.cpp
#define FUN_004671a0 BackBuffRasterOpen                      // matched, Match/MatchS11_004671a0.cpp
#define FUN_0045b350 RwInitNullStub                          // matched, Match/MatchS09_0045b350.cpp (bare RET)
#define FUN_00499ce0 Orig_00499ce0                           // matched, Match/PortTop_00499ce0.cpp (identity matrix 0x00773928)
#define FUN_004274d0 LangIndexSeedFromCli                    // matched, Match/MatchS06_004274d0.cpp (DAT_007f0f60 = DAT_007719e8), exe list since PORT-TOP-04E
#define FUN_00431b40 Set67eaa8                               // matched, Match/MatchS07_00431b40.cpp (DAT_0067eaa8 = 0.3f), exe list since PORT-TOP-04E
// matched bodies moved off their stand-ins in PORT-TOP-04F (fonts, pc.txd, perm families)
#define FUN_004283a0 Orig_004283a0                           // matched, Match/PortTop_004283a0.cpp (four logo textures)
#define FUN_004274e0 LocalizationFileLoad                    // matched, Match/MatchS06_004274e0.cpp (english.dat -> DAT_0066d828), exe list since PORT-TOP-04F
#define FUN_004b3d80 Orig_004b3d80                           // matched, Match/PortTop_004b3d80.cpp (pc.txd -> DAT_00636ac8)
#define FUN_00425bc0 Orig_00425bc0                           // matched, Match/PortTop_00425bc0.cpp (Copters.txd -> DAT_00644150)
#define FUN_0040bb50 SpriteLookupC                          // matched, Match/MatchS02_0040bb50.cpp (BADGES dict DAT_0063b8fc), both targets since PORT-TOP-04G
#define FUN_0040bbb0 Orig_0040bbb0                          // matched, Match/PortTop_0040bbb0.cpp (sfx.piz dictionaries), since PORT-TOP-04G
#define FUN_0040bb30 Search40bb30                           // matched, Match/MatchS02_0040bb30.cpp (FX dict DAT_0063b8f8), both targets since PORT-TOP-04G
// hand pieces
#define FUN_00496e40 PortTop_Piece_00496e40                  // piece 1: data wedge, boot chain, DirectInput
#define FUN_00495350 PortTop_Piece_00495350                  // piece 2: dsound.dll guard, boot movies
#define FUN_004669b0 PortTop_AudioInit_004669b0              // PORT-TOP-4669B0: matched body under MASHED_OT_AUDIOINIT=1 (Match/PortTop_004669b0.cpp), else piece 3: exe audio, permdict.rws, menu music
#define FUN_00403640 PortTop_Piece_00403640                  // piece 4: texture upload, B15 bridge, B16 thunks
#define FUN_00428390 PortTop_Piece_00428390                  // piece 5: frontend assets
// piz file system on the exe's piz reader
#define FUN_004b6540 PortTop_PizFs_Init_004b6540
#define FUN_004b6560 PortTop_PizFs_SetIdle_004b6560
#define FUN_00495280 PortTop_PizFs_Mount_00495280
#define FUN_004952f0 PortTop_PizFs_Unmount_004952f0
// device stand-in
#define FUN_004caea0 PortTop_StandIn04E_004caea0
// stand-ins (loader families not moved yet)
#define FUN_00429290 PortTop_Sel_00429290   // Match/PortTop_00402750_Pieces.cpp: the stand-in, or PortTop_Bound_00429290 under MASHED_OT_TITLETICK=1 (PORT-TOP-LAND-06-RF cp3)
#define FUN_00494c80 PortTop_StandIn04E_00494c80
#define FUN_00427ca0 PortTop_00402750_Call00427ca0           // HUDINIT-A selector, Match/PortTop_00552b60.cpp: RWMOD runs the Rt2d open 0x00552b60(0) first, then the stand-in
#define FUN_004275d0 PortTop_00402750_Call004275d0          // [RWC-FRAME-CLUMP] selector, Match/PortTop_00552b60.cpp: RW core body under MASHED_RWC_FRAME, else the stand-in
#define FUN_004113b0 PortTop_StandIn04E_004113b0
#define FUN_00558240 PortTop_StandIn04E_00558240
#define FUN_004841d0 PortTop_StandIn04E_004841d0
#define FUN_00484170 PortTop_StandIn04E_00484170
#define FUN_004723d0 Orig_004723d0                          // matched, Match/PortTop_004723d0.cpp (0x00691500 table), since PORT-OT-BOOT
#define FUN_004881d0 Obj7030a8Create                        // matched, Match/MatchS14_004881d0.cpp (both targets; PTank record), since PORT-TOP-04I
#define FUN_0047ba00 Orig_0047ba00                          // matched, Match/PortTop_0047ba00.cpp (-> 0x00496940 raster), since PORT-OT-BOOT
#define FUN_0045bae0 PortTop_PWI_Call0045bae0                 // matched, Match/PortTop_0045bae0.cpp (type-table stand-ins, L-114 Lua binding), since POWERUPINIT-A
// RACE-BIND-62 (run 62, L0 decision (2)): the boot stand-ins below with C4 match sources now call their matched bodies
// (raceload roots). 0x0041eaa0 writes DAT_0063e49c / DAT_0063e4a0, which the render frame 0x0041ebb0 passes to 0x00476df0
// (RO_RFWA-d1 AV with the stand-in). The rest: the boot panel / powerups families of the original 0x00402750.
#define FUN_00418980 PortTop_Sel04E_00418980   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
// matched (re/match/s03/h1_grp_0041ad60.c, c4=match): the C unit Match/PortTop_0041b4d0.c (raceload) compiles it under this
// name. Builds the 4 panel records at 0x0063c8d0 the race frame's 0x0041b4d0 -> 0x0041adb0 reads (slot[5] / slot[2]); with
// the stand-in they stayed 0 and the race frame faulted in 0x004b4130 (RACE-BIND-62, RO_RFWA-b1). Since RACE-BIND-62.
#define FUN_0041b450 PortTop_Sel04E_0041b450   // the C unit copy PortTop_Local_0041b4d0_0041b450 on the RW core frame route, else the stand-in (Pieces)
#define FUN_0041bec0 PortTop_Sel04E_0041bec0   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_0041cb10 PortTop_Sel04E_0041cb10   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_0041d6e0 PortTop_Sel04E_0041d6e0   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_0041def0 PortTop_Sel04E_0041def0   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_0041d8b0 Orig_0041d8b0                           // matched, Match/PortTop_0041d8b0.cpp (startlights.dff -> DAT_0063d57c), since PORT-TOP-04K
#define FUN_0041c100 PortTop_Sel04E_0041c100   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_0041db90 PortTop_Sel04E_0041db90   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_0041a1e0 PortTop_Sel04E_0041a1e0   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_0041eaa0 PortTop_Sel04E_0041eaa0   // matched body on the RW core frame route, else the stand-in (Pieces), RACE-BIND-62
#define FUN_00420d00 Orig_00420d00                          // matched, Match/PortTop_00420d00.cpp (PanelSortInit), since PORT-OT-BOOT
#define FUN_00412890 Orig_00412890                          // matched, Match/PortTop_00412890.cpp (quad index table, headlight), since PORT-OT-BOOT
#define FUN_00471eb0 Orig_00471eb0                          // matched, Match/PortTop_00471eb0.cpp (thunk -> 0x00471df0), since PORT-OT-BOOT
#define FUN_00404830 Orig_00404830                          // matched, Match/PortTop_00404830.cpp (car material tables), since PORT-OT-BOOT
#define FUN_004025f0 Orig_004025f0                          // matched, Match/PortTop_004025f0.cpp (perm clumps), since PORT-TOP-04H
#define FUN_00402f50 BootDefaultParamsInit                  // matched, Match/MatchS01.cpp (both targets; 0x00636ae8 block), since PORT-OT-BOOT
#define FUN_004026d0 Orig_004026d0                          // matched, Match/PortTop_004026d0.cpp (n camera clear / show passes), since PORT-OT-BOOT
extern "C" {
#include "../../../../re/match/s01/00402750.c"
}
#endif  // MASHED_STANDALONE
