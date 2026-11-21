// FLAGS: /O2 /GS /Ob1
/* MATCH-NOSRC-B best bounded score (2026-11-21): 18.1% (regs 65.7%, ops 89.8%), 810/785 ins, --bytes 2146/2820 differ. Residue: ours saves EBP (vertex block register pressure), frame +4, so every esp offset is shifted; the record copy goes through integer moves, the original through fld/fstp (0x004884cf..0x004884e0); dot-product term order (original x first at 0x004884b4). Not semantics-checked beyond reading. */
/* 0x004883b0 (2738 B), MATCH-NOSRC-B. cdecl (frame), no return value. Only caller 0x00488e70 (re/match/racepath/00488e70.c).
   Gated by DAT_007030b0 (0x004883b3). Four FUN_00535700(DAT_007030ac, &{ptr, stride}, kind, 0x40000000) calls with kind
   1, 4, 2, 0x80 (0x004883e1..0x00488438). Walks 128 records of 0x38 bytes from 0x0086ae24 (esi = 0x0086ae4c at 0x00488450 is
   record + 0x28, end test cmp esi,0x0086ca4c at 0x00488e17). Each enabled record (+0x10) with a nonzero pos stride pointer
   writes 16 vertices, eight per pass of the k loop (add eax,8 / cmp eax,0x10 at 0x00488df6..0x00488e07). Vertex count in
   DAT_0086ca20, written to +4 of the plugin block at DAT_007dc57c + DAT_007030ac (0x00488e4c..), flags +0x40 |= 0x800000. */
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

typedef struct { float x, y, z; } V3_4883b0;
typedef struct { float m[8]; V3_4883b0 at; float pad2c; V3_4883b0 pos; float pad3c; } Frame_4883b0;
typedef struct { float x, y, z; float pad0c; } V4_4883b0;
typedef struct {
    V3_4883b0 p;        /* +0x00 */
    int pad0c;          /* +0x0c */
    int on;             /* +0x10 */
    float scale;        /* +0x14 */
    int pad18;          /* +0x18 */
    float *size;        /* +0x1c */
    int pad20;          /* +0x20 */
    uchar *rgb;         /* +0x24 */
    Frame_4883b0 *frame;/* +0x28 */
    int pad2c[3];       /* +0x2c */
} Rec_4883b0;
typedef struct { float *p; int stride; } LockF_4883b0;
typedef struct { uchar *p; int stride; } LockB_4883b0;

MGLOBAL(int, DAT_007030b0, 0x007030b0);
MGLOBAL(int, DAT_007030ac, 0x007030ac);
MGLOBAL(int, DAT_007dc57c, 0x007dc57c);
MGLOBAL(int, DAT_0086ca20, 0x0086ca20);
MGLOBALA(Rec_4883b0, DAT_0086ae24, 128, 0x0086ae24);
/* _DAT_005cc31c = 3.0f literal (.rdata real) */
/* _DAT_005cc320 = 1.0f literal (.rdata real) */
/* _DAT_005cc32c = 0.5f literal (.rdata real) */
/* DAT_005d757c = 0.0f literal (.rdata real) */
MGLOBAL(float, _DAT_00614260, 0x00614260);
MGLOBAL(float, _DAT_00614264, 0x00614264);
MGLOBAL(float, _DAT_00614268, 0x00614268);
MGLOBAL(float, _DAT_0061426c, 0x0061426c);

void FUN_00535700(int obj, void *lock, int kind, int flags);
void FUN_00535910(int obj);
void FUN_004c3d90(V3_4883b0 *out, V3_4883b0 *in, int n, Frame_4883b0 *m);
float FUN_004c39b0(V3_4883b0 *out, V3_4883b0 *in);

#define VTX_4883b0(N) \
    pos.p[0] = len * dir.x + base.x; \
    pos.p[1] = len * dir.y + base.y - (float)(k + N) * s * 0.5f; \
    pos.p[2] = len * dir.z + base.z; \
    pos.p = (float *)((char *)pos.p + pos.stride); \
    uv.p[0] = a * *r->size * s; \
    uv.p[1] = a * *r->size * s; \
    uv.p = (float *)((char *)uv.p + uv.stride); \
    col.p[0] = r->rgb[0]; \
    col.p[1] = r->rgb[1]; \
    col.p[2] = r->rgb[2]; \
    col.p[3] = (uchar)((16 - (k + N)) * 8); \
    col.p += col.stride; \
    tex.p[0] = _DAT_00614260; \
    tex.p[1] = _DAT_00614264; \
    tex.p[2] = _DAT_00614268; \
    tex.p[3] = _DAT_0061426c; \
    tex.p = (float *)((char *)tex.p + tex.stride); \
    DAT_0086ca20++;

// MATCH: 0x004883b0 FUN_004883b0
void FUN_004883b0(Frame_4883b0 *cam)
{
    float s;
    unsigned k;
    LockB_4883b0 col;
    LockF_4883b0 tex;
    LockF_4883b0 pos;
    LockF_4883b0 uv;
    V3_4883b0 base;
    V3_4883b0 dir;
    V3_4883b0 v;
    Rec_4883b0 *r;
    int i;
    float len;
    float a;

    v.y = 0.0f;
    v.z = 0.0f;
    v.x = 0.0f;
    if (DAT_007030b0 != 0) {
        FUN_00535700(DAT_007030ac, &pos, 1, 0x40000000);
        FUN_00535700(DAT_007030ac, &uv, 4, 0x40000000);
        FUN_00535700(DAT_007030ac, &col, 2, 0x40000000);
        FUN_00535700(DAT_007030ac, &tex, 0x80, 0x40000000);
        base.x = cam->at.x * 3.0f + cam->pos.x;
        base.y = cam->at.y * 3.0f + cam->pos.y;
        base.z = cam->at.z * 3.0f + cam->pos.z;
        DAT_0086ca20 = 0;
        for (i = 0; i < 128; i++) {
            r = &DAT_0086ae24[i];
            if (r->on == 0)
                continue;
            if (r->frame != 0) {
                FUN_004c3d90(&v, &r->p, 1, r->frame);
                s = r->frame->at.x * cam->at.x + r->frame->at.y * cam->at.y + r->frame->at.z * cam->at.z;
            } else {
                v.x = r->p.x;
                v.y = r->p.y;
                v.z = r->p.z;
                s = 1.0f;
            }
            s = s * r->scale;
            if (s < 0.0f)
                s = 0.0f;
            v.y = -v.y;
            if (pos.p == 0)
                continue;
            dir.x = v.x - base.x;
            dir.y = v.y - base.y;
            dir.z = v.z - base.z;
            len = FUN_004c39b0(&dir, &dir);
            a = s + 0.5f;
            for (k = 0; k < 16; k += 8) {
                VTX_4883b0(0)
                VTX_4883b0(1)
                VTX_4883b0(2)
                VTX_4883b0(3)
                VTX_4883b0(4)
                VTX_4883b0(5)
                VTX_4883b0(6)
                VTX_4883b0(7)
            }
        }
        FUN_00535910(DAT_007030ac);
        (*(int **)(DAT_007dc57c + DAT_007030ac))[0x10] |= 0x800000;
        (*(int **)(DAT_007dc57c + DAT_007030ac))[1] = DAT_0086ca20;
    }
}
