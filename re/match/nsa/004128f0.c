// FLAGS: /O2 /GS /Ob1
/* 0x004128f0 (1015 B), MATCH-NOSRC-A. Register-arg static: EAX = camera (reads +0x20 matrix, +0x60 raster
   +0xc/+0x10, +0x80, +0x84; 0x004128fa..0x00412948), EDI = 0x2c-byte record (stores [edi+0x10] = 1 at 0x004128f3),
   one stack float ([esp+0x80] at 0x004129b9). Its only caller is 0x00413a00 (call at 0x00413a27: mov eax,ebx;
   edi walks 0x0089bea0 by 0x2c; push 0x3fcccccd), so the caller sits in this file too. Writes 4 x 0x1c-byte
   vertices at 0x00828320 + 0x70 * [0x008a94a0], then increments [0x008a94a0] (0x00412cdb).
   0x007d3ff8 is RwGlobals* (+0x18 / +0x1c floats). */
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
typedef struct { float x, y, z; } V3_4128f0;
typedef struct { int pad[3]; int width; int height; } Raster_4128f0;
typedef struct {
    int pad0[8];
    float viewMatrix[16];          /* +0x20 */
    Raster_4128f0 *frameBuffer;    /* +0x60 */
    int pad64[7];
    float nearPlane;               /* +0x80 */
    float farPlane;                /* +0x84 */
} Cam_4128f0;
typedef struct { int pad[6]; float zNear; float zFar; } Globals_4128f0;
typedef struct { uchar r, g, b, a; } RGBA_4128f0;
typedef struct {
    V3_4128f0 pos;      /* +0x00 */
    float size;         /* +0x0c */
    int drawn;          /* +0x10 */
    float u0, u1;       /* +0x14 */
    float v0, v1;       /* +0x1c */
    RGBA_4128f0 col;    /* +0x24 */
    int pad28;
} Icon_4128f0;
typedef struct { float x, y, z, rhw; uint color; float u, v; } Vtx_4128f0;
MGLOBAL(Globals_4128f0 *, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(int, DAT_008a94a0, 0x008a94a0);
MGLOBALA(Vtx_4128f0, DAT_00828320, 4, 0x00828320);
MGLOBAL(int, DAT_0063bc58, 0x0063bc58);
MGLOBALA(Icon_4128f0, DAT_0089bea0, 1, 0x0089bea0);
extern float _DAT_005cc320;   /* 1.0 */
extern float _DAT_005cc9bc;
extern float DAT_005d757c;    /* 0.0 */
void FUN_004c3d90(V3_4128f0 *out, V3_4128f0 *in, int n, float *m);

#define SETV_4128f0(vp, X, Y, Z, R, C, U, V) \
    (vp)->x = (X); (vp)->y = (Y); (vp)->z = (Z); (vp)->rhw = (R); (vp)->color = (C); (vp)->u = (U); (vp)->v = (V)

// MATCH: 0x004128f0 FUN_004128f0
static void FUN_004128f0(Cam_4128f0 *cam, Icon_4128f0 *ic, float scale)
{
    Vtx_4128f0 *vp;
    V3_4128f0 p;
    float nearp, farp, zn, zf, w, h;
    float recz, inv, hw, hh, z;
    float x[4], y[4], u[4], v[4];
    RGBA_4128f0 c;
    uint col;

    nearp = cam->nearPlane;
    farp = cam->farPlane;
    vp = &DAT_00828320[DAT_008a94a0 * 4];
    ic->drawn = 1;
    zf = DAT_007d3ff8->zFar;
    w = (float)cam->frameBuffer->width;
    zn = DAT_007d3ff8->zNear;
    h = (float)cam->frameBuffer->height;
    FUN_004c3d90(&p, &ic->pos, 1, cam->viewMatrix);
    if (p.z > nearp && p.z < farp) {
        recz = _DAT_005cc320 / p.z;
        p.x = recz * w * p.x;
        p.y = recz * h * p.y;
        inv = _DAT_005cc320 / scale;
        hw = w / h * (w * inv * _DAT_005cc9bc * ic->size * recz);
        hh = inv * h * _DAT_005cc9bc * ic->size * recz;
        if (-hw < p.x && p.x < hw + w && -hh < p.y && p.y < hh + h) {
            x[0] = x[2] = p.x - hw;
            y[0] = y[1] = p.y - hh;
            x[1] = x[3] = hw + p.x;
            y[2] = y[3] = hh + p.y;
            u[0] = u[2] = ic->u1;
            v[0] = v[1] = ic->v1;
            v[2] = v[3] = ic->v0;
            u[1] = u[3] = ic->u0;
            if (y[0] < DAT_005d757c) {
                y[0] = y[1] = 0.0f;
                v[0] = v[1] = ic->v0 - (ic->v0 - ic->v1) * (((hh + hh) - -y[0]) / (hh + hh));
            }
            if (y[2] > h) {
                v[2] = v[3] = ic->v0 - (ic->v0 - ic->v1) * ((y[2] - h) / (hh + hh));
                y[2] = y[3] = h;
            }
            if (x[1] > w) {
                u[1] = u[3] = ic->u0 - (ic->u0 - ic->u1) * ((x[1] - w) / (hw + hw));
                x[1] = x[3] = w;
            }
            if (x[0] < DAT_005d757c) {
                u[0] = u[2] = ic->u0 - (ic->u0 - ic->u1) * (((hw + hw) - -x[0]) / (hw + hw));
                x[0] = x[2] = 0.0f;
            }
            z = (p.z - nearp) * (farp / p.z) * ((zf - zn) / (farp - nearp)) + zn;
            c = ic->col;
            col = ((uint)c.a << 24) | ((uint)c.r << 16) | ((uint)c.g << 8) | (uint)c.b;
            SETV_4128f0(vp + 0, x[0], y[0], z, recz, col, u[0], v[0]);
            SETV_4128f0(vp + 1, x[1], y[1], z, recz, col, u[1], v[1]);
            SETV_4128f0(vp + 2, x[2], y[2], z, recz, col, u[2], v[2]);
            SETV_4128f0(vp + 3, x[3], y[3], z, recz, col, u[3], v[3]);
            DAT_008a94a0++;
        }
    }
}

// MATCH: 0x00413a00 FUN_00413a00
void FUN_00413a00(Cam_4128f0 *cam)
{
    int i;
    DAT_008a94a0 = 0;
    for (i = 0; i < DAT_0063bc58; i++)
        FUN_004128f0(cam, &DAT_0089bea0[i], 1.6f);
}
