// FLAGS: /O2 /GS /Ob1
/* MATCH-NOSRC-B best bounded score (2026-11-21): 43.0% (regs 44.9%, ops 87.9%), 658/675 ins, --bytes 2303/2665 differ. Residue: shrink-wrapped prologue (the original pushes only EBP before the camera/world test, EBX/ESI/EDI after it at 0x004872c9, own early-return epilogue at 0x004872bc) and frame 0x168 vs 0x164 (sub esp at 0x00487280), so every esp offset is shifted. Not semantics-checked beyond reading; no equiv.py run. */
/* 0x00487280 (2679 B), MATCH-NOSRC-B. cdecl (world, mtx, bbox, out, rec), returns 0/1. Callers 0x00480100 (0x004801xx,
   re/match/s13/00480100.c) and 0x00481a30 (re/match/s13/00481a30.c). Reads the current camera through FUN_004260b0 and
   FUN_004c0ed0(cam+4) (0x004872c6..0x004872cd), inverts that matrix with FUN_004c4dc0 (0x004872dd), copies its +0x20 row to
   0x0070305c..0x00703064 (0x004872f4..0x00487318). Line from mtx+0x30 along 2.0 * that row (0x005cf47c = 2.0): first
   FUN_00547230 against rec's three vertex pointers (+0x1c/+0x20/+0x24) when rec->idx (+0x18) >= 0, else FUN_00538c80 with
   callback 0x00487180 (0x00487570). Then out = identity (RwMatrixSetIdentity store order, flags |= 0x20003 at 0x0048763d),
   FUN_0045c030, normalize + cross for the right and up rows, FUN_004c45f0, the 8 bbox corners through FUN_004c3df0 twice,
   X/Y extents with +-1000.0 starts (0x005cda84 / 0x005cc9fc), FUN_004c5010 scale {h / tan(acos(dot)), w * 1.4, 1.0}
   (CRT 0x004a3384 + fptan), FUN_004c51a0 translate by 0.1 * h along the right row (0x005cc56c = 0.1). */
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

typedef struct { float x, y, z; } V3_487280;
typedef struct {
    V3_487280 right; uint flags; V3_487280 up; uint pad1; V3_487280 at; uint pad2; V3_487280 pos; uint pad3;
} Mtx_487280;
typedef struct { V3_487280 inf; V3_487280 sup; } BBox_487280;
typedef struct { V3_487280 n; V3_487280 m; int idx; float *v[3]; } Tri_487280;   /* 0x28 bytes */
typedef struct { V3_487280 start; V3_487280 end; int one; } Line_487280;
typedef struct {
    int u0; int u4; V3_487280 n; V3_487280 hit; int found; Tri_487280 tri; float dist;
} Hit_487280;                                                                         /* 0x50 bytes */
typedef struct { int pad0; int frame; } Cam_487280;

MGLOBAL(V3_487280, DAT_0070305c, 0x0070305c);
MGLOBAL(float, _DAT_005cf47c, 0x005cf47c);   /* 2.0, a variable: the original multiplies by it (fmul [0x005cf47c] at 0x004872f9), a literal 2.0 folds to fadd st,st */

Cam_487280 *FUN_004260b0(void);
Mtx_487280 *FUN_004c0ed0(int frame);
void FUN_004c4dc0(Mtx_487280 *dst, Mtx_487280 *src);
int FUN_00547230(Line_487280 *line, V3_487280 *d, float *v0, float *v1, float *v2, float *t);
void FUN_00538c80(int world, Line_487280 *line, void *cb, Hit_487280 *data);
int FUN_00487180();
int FUN_0045c110(int a);
void FUN_0045c030(Mtx_487280 *m, Tri_487280 *tri, int flag);
float FUN_004726f0(Tri_487280 *tri, V3_487280 *v);
float FUN_004c39b0(V3_487280 *out, V3_487280 *in);
void FUN_004c45f0(Mtx_487280 *m);
void FUN_004c3df0(V3_487280 *out, V3_487280 *in, int n, Mtx_487280 *m);
void FUN_004c5010(Mtx_487280 *m, V3_487280 *s, int op);
void FUN_004c51a0(Mtx_487280 *m, V3_487280 *t, int op);
double acos(double);
double tan(double);
#pragma intrinsic(acos, tan)

// MATCH: 0x00487280 FUN_00487280
int FUN_00487280(int world, Mtx_487280 *mtx, BBox_487280 *bb, Mtx_487280 *out, Tri_487280 *rec)
{
    Mtx_487280 inv;
    V3_487280 d;
    V3_487280 s;
    Hit_487280 cb;
    Line_487280 line;
    V3_487280 dd;
    V3_487280 delta;
    V3_487280 c[8];
    V3_487280 q;
    V3_487280 p;
    float minY;
    float maxX;
    float maxY;
    float minX;
    float t;
    float f;
    float w;
    float dot;
    Cam_487280 *cam;
    Mtx_487280 *ltm;

    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = 0.0f;
    cam = FUN_004260b0();
    if (cam == 0 || world == 0)
        return 0;
    ltm = FUN_004c0ed0(cam->frame);
    FUN_004c4dc0(&inv, ltm);
    DAT_0070305c = ltm->at;
    delta.x = DAT_0070305c.x * _DAT_005cf47c;
    delta.y = DAT_0070305c.y * _DAT_005cf47c;
    delta.z = DAT_0070305c.z * _DAT_005cf47c;
    line.start = mtx->pos;
    line.end = delta;
    line.end.x = line.end.x + mtx->pos.x;
    line.end.y = mtx->pos.y + line.end.y;
    line.end.z = mtx->pos.z + line.end.z;
    cb.found = 0;
    line.one = 1;
    if (rec != 0 && (t = 0.0f, rec->idx >= 0) && rec->v[0] != 0 && rec->v[1] != 0 && rec->v[2] != 0) {
        if (FUN_00547230(&line, &delta, rec->v[0], rec->v[1], rec->v[2], &t) != 0) {
            cb.n = rec->n;
            dd.x = line.end.x - line.start.x;
            dd.y = line.end.y - line.start.y;
            dd.z = line.end.z - line.start.z;
            cb.found = 1;
            cb.hit.x = dd.x * t + line.start.x;
            cb.hit.y = dd.y * t + line.start.y;
            cb.hit.z = dd.z * t + line.start.z;
            cb.hit.x = cb.hit.x + rec->n.x * 0.02f;
            cb.hit.y = cb.hit.y + (rec->n.y * 0.02f + 0.01f);
            cb.hit.z = cb.hit.z + rec->n.z * 0.02f;
            cb.dist = t * _DAT_005cf47c;
            cb.tri = *rec;
        }
    }
    if (cb.found == 0) {
        FUN_00538c80(world, &line, FUN_00487180, &cb);
        if (cb.found == 0 || FUN_0045c110(cb.u4) != 0)
            return 0;
        if (rec != 0) {
            rec->idx = cb.tri.idx;
            rec->n = cb.tri.n;
            rec->m = cb.tri.m;
            rec->v[0] = cb.tri.v[0];
            rec->v[1] = cb.tri.v[1];
            rec->v[2] = cb.tri.v[2];
        }
    }
    out->right.x = out->up.y = out->at.z = 1.0f;
    out->right.y = out->right.z = out->up.x = 0.0f;
    out->up.z = out->at.x = out->at.y = 0.0f;
    out->pos.x = out->pos.y = out->pos.z = 0.0f;
    out->flags = out->flags | 0x20003;
    FUN_0045c030(out, &cb.tri, 0);
    p = cb.hit;
    p.x = ltm->up.x + p.x;
    p.y = ltm->up.y + p.y;
    p.z = ltm->up.z + p.z;
    d.x = cb.tri.v[0][0] - p.x;
    d.y = cb.tri.v[0][1] - p.y;
    d.z = cb.tri.v[0][2] - p.z;
    t = FUN_004726f0(&cb.tri, &d);
    f = FUN_004726f0(&cb.tri, &DAT_0070305c);
    if (f == 0.0f)
        f = 0.01f;
    f = t / f;
    q = p;
    q.x = DAT_0070305c.x * f + q.x;
    q.y = DAT_0070305c.y * f + q.y;
    q.z = DAT_0070305c.z * f + q.z;
    dd.x = q.x - cb.hit.x;
    dd.y = q.y - cb.hit.y;
    dd.z = q.z - cb.hit.z;
    FUN_004c39b0(&out->right, &dd);
    out->up.x = out->at.y * out->right.z - out->right.y * out->at.z;
    out->up.y = out->at.z * out->right.x - out->at.x * out->right.z;
    out->up.z = out->at.x * out->right.y - out->at.y * out->right.x;
    FUN_004c45f0(out);
    minY = 1000.0f;
    maxY = -1000.0f;
    minX = 1000.0f;
    maxX = -1000.0f;
    c[0].x = bb->sup.x; c[0].y = bb->sup.y; c[0].z = bb->sup.z;
    c[1].x = bb->inf.x; c[1].y = bb->sup.y; c[1].z = bb->sup.z;
    c[2].x = bb->inf.x; c[2].y = bb->inf.y; c[2].z = bb->sup.z;
    c[3].x = bb->sup.x; c[3].y = bb->inf.y; c[3].z = bb->sup.z;
    c[4].x = bb->sup.x; c[4].y = bb->sup.y; c[4].z = bb->inf.z;
    c[5].x = bb->inf.x; c[5].y = bb->sup.y; c[5].z = bb->inf.z;
    c[6].x = bb->inf.x; c[6].y = bb->inf.y; c[6].z = bb->inf.z;
    c[7].x = bb->sup.x; c[7].y = bb->inf.y; c[7].z = bb->inf.z;
    FUN_004c3df0(c, c, 8, mtx);
    FUN_004c3df0(c, c, 8, &inv);
#define EXT_487280(i) \
    if (c[i].y > maxY) maxY = c[i].y; \
    if (c[i].y < minY) minY = c[i].y; \
    if (c[i].x > maxX) maxX = c[i].x; \
    if (c[i].x < minX) minX = c[i].x;
    EXT_487280(0)
    EXT_487280(1)
    EXT_487280(2)
    EXT_487280(3)
    EXT_487280(4)
    EXT_487280(5)
    EXT_487280(6)
    EXT_487280(7)
    dot = DAT_0070305c.x * out->right.x + DAT_0070305c.y * out->right.y + DAT_0070305c.z * out->right.z;
    maxY = maxY - minY;
    w = (float)(maxY / tan(acos(dot)));
    s.x = w;
    s.y = (maxX - minX) * 1.4f;
    s.z = 1.0f;
    FUN_004c5010(out, &s, 1);
    f = w * 0.1f;
    dd.y = f * out->right.y;
    dd.z = f * out->right.z;
    cb.hit.x = cb.hit.x + f * out->right.x;
    cb.hit.y = cb.hit.y + dd.y;
    cb.hit.z = cb.hit.z + dd.z;
    FUN_004c51a0(out, &cb.hit, 2);
    return 1;
}
