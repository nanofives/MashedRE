// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-544A70-544AD0-420290 (run 62): 0x00544ad0 100% under rw9044 (was 46.0% under ddk). RenderWare RpMorph
   plugin: sets an atomic's current morph interpolator. Error pluginID 0x105 (rwID_MORPHPLUGIN) at 0x00544bc6; the four
   blocks are rpworld.h's RpInterpolatorSet{StartMorphTarget,EndMorphTarget,Value,Scale} macros on the atomic's
   RpInterpolator at +0x4c (flags |= 3, test 4 = rpINTERPOLATORNOFRAMEDIRTY, RwFrameUpdateObjects(parent) =
   FUN_004c0e50). The scale block needs the time in a local (keeps it on the x87 stack: fst / fdiv st(1)).
   DAT_007dc66c / DAT_007dc670 = atomic / geometry plugin offsets. The RW API name is [UNCERTAIN] (no symbol in the
   image): RpMorphAtomicSetCurrentInterpolator by its signature in rpmorph.h. The C4 claim rests on the bytes. */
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
typedef struct MorphInterpD0 MorphInterpD0;
struct MorphInterpD0             /* RpMorphInterpolator, 0x14 bytes */
{
    int flags;                   /* +0x00 */
    short startMorphTarget;      /* +0x04 */
    short endMorphTarget;        /* +0x06 */
    float time;                  /* +0x08 */
    float recipTime;             /* +0x0c */
    MorphInterpD0 *next;         /* +0x10 */
};
typedef struct MorphGeomDataD0   /* geometry plugin data at geometry + DAT_007dc670 */
{
    int numInterpolators;        /* +0x00 */
    void *callBack;              /* +0x04 */
    MorphInterpD0 *interpolators; /* +0x08 */
} MorphGeomDataD0;
typedef struct MorphAtomicDataD0 /* atomic plugin data at atomic + DAT_007dc66c */
{
    MorphInterpD0 *currentInterpolator; /* +0x00 */
    int pad04;                   /* +0x04 */
    void *geometry;              /* +0x08 */
} MorphAtomicDataD0;
typedef struct AtomicInterpD0    /* RpInterpolator */
{
    int flags;                   /* +0x00 */
    short startMorphTarget;      /* +0x04 */
    short endMorphTarget;        /* +0x06 */
    float time;                  /* +0x08 */
    float recipTime;             /* +0x0c */
    float position;              /* +0x10 */
} AtomicInterpD0;
typedef struct AtomicD0
{
    unsigned char type, subType, flags, privateFlags;
    void *parent;                /* +0x04 */
    char pad08[0x10];
    void *geometry;              /* +0x18 */
    char pad1c[0x30];
    AtomicInterpD0 interpolator; /* +0x4c */
} AtomicD0;
typedef struct RwErrorD0 { int pluginID; int errorCode; } RwErrorD0;
MGLOBAL(int, DAT_007dc66c, 0x007dc66c);
MGLOBAL(int, DAT_007dc670, 0x007dc670);
void *FUN_004c0e50(void *frame);
int FUN_004d7ff0(int code, ...);
RwErrorD0 *FUN_004d8480(RwErrorD0 *err);

/* flags |= (DIRTYINSTANCE | DIRTYSPHERE); if !(flags & NOFRAMEDIRTY) and the atomic has a frame, update it */
#define INTERP_DIRTY_D0(_intrp, _atomic) \
     (_intrp)->flags |= (int)(1 | 2), \
     ((!((_intrp)->flags & 4)) ? (((_atomic)->parent) ? (FUN_004c0e50((_atomic)->parent)) : (0)) : (0))

// MATCH: 0x00544ad0 FUN_00544ad0
AtomicD0 *FUN_00544ad0(AtomicD0 *atomic, int interpNum)
{
    void *geometry;

    geometry = atomic->geometry;
    if (geometry)
    {
        MorphAtomicDataD0 *atomicData;
        MorphGeomDataD0 *geomData;

        atomicData = (MorphAtomicDataD0 *)((char *)atomic + DAT_007dc66c);
        geomData = (MorphGeomDataD0 *)((char *)geometry + DAT_007dc670);

        if (atomicData->geometry != geometry)
        {
            atomicData->geometry = geometry;
        }

        atomicData->currentInterpolator = &geomData->interpolators[interpNum];

        ((&atomic->interpolator)->startMorphTarget = (short)(atomicData->currentInterpolator->startMorphTarget),
         INTERP_DIRTY_D0(&atomic->interpolator, atomic), (&atomic->interpolator));
        ((&atomic->interpolator)->endMorphTarget = (short)(atomicData->currentInterpolator->endMorphTarget),
         INTERP_DIRTY_D0(&atomic->interpolator, atomic), (&atomic->interpolator));
        ((&atomic->interpolator)->position = (0.0f),
         INTERP_DIRTY_D0(&atomic->interpolator, atomic), (&atomic->interpolator));
        {
            float t = atomicData->currentInterpolator->time;

            ((&atomic->interpolator)->time = t,
             (&atomic->interpolator)->recipTime = (float)(1.0) / t,   /* 1.0f = the constant at 0x005cc320 */
             INTERP_DIRTY_D0(&atomic->interpolator, atomic), (&atomic->interpolator));
        }

        return atomic;
    }

    {
        RwErrorD0 err;

        err.pluginID = 0x105;
        err.errorCode = FUN_004d7ff0(1);
        FUN_004d8480(&err);
    }
    return 0;
}
