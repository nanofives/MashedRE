// FLAGS: /O2 /GS /Ob1
/* 0x00412190 (1159 B), MATCH-NOSRC-A. Six 0x2c-byte records at 0x0063bb38 (index loop 0..5, cmp edi,6 at 0x004125ff).
   Matrix block = RenderWare RwMatrixSetIdentityMacro (chained 1.0 / 0.0 stores, flags |= 0x20003 at 0x004124a1). */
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
#define MGLOBAL(T, n, a) static T &n = *(T *)(a)
#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)
#else
#define MGLOBAL(T, n, a) extern T n
#define MGLOBALA(T, n, N, a) extern T n[N]
#endif
#endif
typedef struct { float x, y, z; } V3_412190;
typedef struct { V3_412190 start, end; } Line_412190;
typedef struct {
    V3_412190 right; uint flags; V3_412190 up; uint pad1; V3_412190 at; uint pad2; V3_412190 pos; uint pad3;
} Mat_412190;
typedef struct { int pad[14]; float t; int pad3c; } Hit_412190;
typedef struct {
    int *obj;         /* +0x00 0x0063bb38 */
    int active;       /* +0x04 0x0063bb3c */
    V3_412190 a;      /* +0x08 0x0063bb40 */
    V3_412190 b;      /* +0x14 0x0063bb4c */
    float len;        /* +0x20 0x0063bb58 */
    int h5c;          /* +0x24 0x0063bb5c */
    int h60;          /* +0x28 0x0063bb60 */
} Rec63bb38;
MGLOBALA(Rec63bb38, DAT_0063bb38, 6, 0x0063bb38);
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_005cc358 (*(float *)0x005cc358u)
#else
extern float _DAT_005cc358;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_005cc574 (*(float *)0x005cc574u)
#else
extern float _DAT_005cc574;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_005cd02c (*(float *)0x005cd02cu)
#else
extern float _DAT_005cd02c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_006146fc (*(char (*)[1])0x006146fcu)
#else
extern char DAT_006146fc[];
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_005f2a40 (*(char (*)[1])0x005f2a40u)
#else
extern char DAT_005f2a40[];
#endif
int *FUN_00426cf0(void);
int FUN_00412130(void);
void FUN_0047d080(int h, int v);
void FUN_0047d100(int h, int v);
V3_412190 *FUN_00426d00(int idx, int k);
float FUN_004c3ac0(V3_412190 *v);
void *FUN_0045bfe0(Line_412190 *l, Hit_412190 *h);
int FUN_004b4cd0(void *p);
void FUN_004c1340(int f, V3_412190 *v, int k);
void FUN_004b42c0(int f, V3_412190 *v, void *u);
void FUN_004c13e0(int f, void *v, int k);
void FUN_004c51a0(Mat_412190 *m, V3_412190 *v, int k);
void FUN_004b4430(Mat_412190 *m, V3_412190 *v, void *u);
void FUN_0047d180(int h, Mat_412190 *m);

#define IDENT_412190(m) \
    (m).right.x = (m).up.y = (m).at.z = 1.0f; \
    (m).right.y = (m).right.z = (m).up.x = 0.0f; \
    (m).up.z = (m).at.x = (m).at.y = 0.0f; \
    (m).pos.x = (m).pos.y = (m).pos.z = 0.0f; \
    (m).flags = (m).flags | 0x20003

// MATCH: 0x00412190 FUN_00412190
void FUN_00412190(void)
{
    Hit_412190 hit;
    V3_412190 d2;
    int *ends;
    int n;
    V3_412190 pos;
    Mat_412190 m;
    V3_412190 d;
    int i;
    int idx;
    float len;
    Line_412190 line;
    int f;

    i = 0;
    ends = FUN_00426cf0();
    n = FUN_00412130();
    do {
        DAT_0063bb38[i].active = 0;
        FUN_0047d080(DAT_0063bb38[i].h5c, 0);
        FUN_0047d100(DAT_0063bb38[i].h5c, 0);
        FUN_0047d080(DAT_0063bb38[i].h60, 0);
        FUN_0047d100(DAT_0063bb38[i].h60, 0);
        if (i >= n)
            goto next;
        if (i == 0) {
            idx = 0;
        } else {
            idx = ends[i - 1];
            if (idx <= 0)
                goto next;
        }
        DAT_0063bb38[i].active = 1;
        FUN_0047d080(DAT_0063bb38[i].h5c, 1);
        FUN_0047d100(DAT_0063bb38[i].h5c, 1);
        FUN_0047d080(DAT_0063bb38[i].h60, 1);
        FUN_0047d100(DAT_0063bb38[i].h60, 1);

        pos = *FUN_00426d00(idx, 0);
        line.start = pos;
        line.start.y = _DAT_005cc358 + pos.y;
        line.end = pos;
        line.end.y = pos.y - _DAT_005cc574;
        d.x = line.start.x - line.end.x;
        d.y = line.start.y - line.end.y;
        d.z = line.start.z - line.end.z;
        len = FUN_004c3ac0(&d);
        if (FUN_004b4cd0(FUN_0045bfe0(&line, &hit))) {
            DAT_0063bb38[i].a = pos;
            DAT_0063bb38[i].a.y = (line.start.y - hit.t * len) + _DAT_005cd02c;
        }

        pos = *FUN_00426d00(idx, 3);
        line.start = pos;
        line.start.y = _DAT_005cc358 + pos.y;
        line.end = pos;
        line.end.y = pos.y - _DAT_005cc574;
        d.x = line.start.x - line.end.x;
        d.y = line.start.y - line.end.y;
        d.z = line.start.z - line.end.z;
        len = FUN_004c3ac0(&d);
        if (FUN_004b4cd0(FUN_0045bfe0(&line, &hit))) {
            DAT_0063bb38[i].b = pos;
            DAT_0063bb38[i].b.y = (line.start.y - hit.t * len) + _DAT_005cd02c;
        }

        f = DAT_0063bb38[i].obj[1];
        FUN_004c1340(f, &DAT_0063bb38[i].a, 0);
        FUN_004b42c0(f, &DAT_0063bb38[i].b, DAT_006146fc);
        FUN_004c13e0(f, DAT_005f2a40, 1);
        d2.x = DAT_0063bb38[i].a.x - DAT_0063bb38[i].b.x;
        d2.y = DAT_0063bb38[i].a.y - DAT_0063bb38[i].b.y;
        d2.z = DAT_0063bb38[i].a.z - DAT_0063bb38[i].b.z;
        DAT_0063bb38[i].len = FUN_004c3ac0(&d2);

        DAT_0063bb38[i].active = 1;
        IDENT_412190(m);
        FUN_004c51a0(&m, &DAT_0063bb38[i].a, 0);
        FUN_004b4430(&m, &DAT_0063bb38[i].b, DAT_006146fc);
        IDENT_412190(m);
        FUN_0047d180(DAT_0063bb38[i].h5c, &m);
        FUN_004c51a0(&m, &DAT_0063bb38[i].b, 0);
        FUN_004b4430(&m, &DAT_0063bb38[i].a, DAT_006146fc);
        FUN_0047d180(DAT_0063bb38[i].h60, &m);
next:
        i++;
    } while (i < 6);
}
