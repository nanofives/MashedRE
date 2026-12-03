// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-544A70-544AD0-420290 (run 62): 0x00544a70 100% under rw9044 (was 58.1% under ddk). Body is RenderWare's
   RpMorph plugin interpolator setter: plugin id 0x105 (rwID_MORPHPLUGIN) is the error pluginID in the sibling 0x00544ad0
   (0x00544bc6), the 0x14-byte record {flags, short start, short end, time, recipTime, next} is RpMorphInterpolator
   (re/prior_art/renderware/gta-reversed-modern/source/game_sa/RenderWare/rw/rpmorph.h), DAT_007dc670 is the geometry
   plugin offset. The function name in the RW API is [UNCERTAIN] (no symbol in the image): RpMorphGeometrySetInterpolator
   by its signature in rpmorph.h. The C4 claim rests on the bytes, not on the name. */
/* ---- MATCH-S11 preamble (same text in every re/match/s11 source; not part of any function body) ----
   C under the DDK (match.py), C++ under VS2022 when the port includes this file (MATCH_PORT). */
#ifndef MATCH_PREAMBLE
#define MATCH_PREAMBLE
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10;
#ifndef __cplusplus
typedef unsigned char bool;
#endif
#ifdef __cplusplus
/* port: a global is a reference to its original address (the exe maps the original data range) */
#define MGLOBAL(T, n, a) static T &n = *(T *)(a)
#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)
#else
#define MGLOBAL(T, n, a) extern T n
#define MGLOBALA(T, n, N, a) extern T n[N]
#endif
#endif
/* ---- end preamble ---- */
typedef struct MorphInterp544 MorphInterp544;
struct MorphInterp544            /* RpMorphInterpolator, 0x14 bytes */
{
    int flags;                   /* +0x00 */
    short startMorphTarget;      /* +0x04 */
    short endMorphTarget;        /* +0x06 */
    float time;                  /* +0x08 */
    float recipTime;             /* +0x0c */
    MorphInterp544 *next;        /* +0x10 */
};
typedef struct MorphGeomData544  /* geometry plugin data at geometry + DAT_007dc670 */
{
    int numInterpolators;        /* +0x00 */
    void *callBack;              /* +0x04 */
    MorphInterp544 *interpolators; /* +0x08 */
} MorphGeomData544;
MGLOBAL(int, DAT_007dc670, 0x007dc670);
// MATCH: 0x00544a70 FUN_00544a70
void *FUN_00544a70(void *geometry, int interpNum, int startKey, int endKey, float time)
{
    MorphGeomData544 *morphData;
    MorphInterp544 *interp;

    morphData = (MorphGeomData544 *)((char *)geometry + DAT_007dc670);
    interp = &morphData->interpolators[interpNum];

    interp->flags = 0;
    interp->startMorphTarget = (short)startKey;
    interp->endMorphTarget = (short)endKey;
    interp->time = time;
    interp->recipTime = (float)(1.0) / time;   /* 1.0f = the constant at 0x005cc320 */

    if (interpNum == (morphData->numInterpolators - 1))
    {
        interp->next = morphData->interpolators;
    }
    else
    {
        interp->next = interp + 1;
    }

    return geometry;
}
