// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* RACE-LOAD-X87-SLOTS 2026-12-01 0x00563090 (169 B, .rdata table 0x005e5330 slot +0x18 at 0x005e5348): hand from the listing 0x00563090..0x00563138, 53.3% under rw9044 (ddk 40.3%); g2s raw 27.8%. Residue: the original holds the matrix pointer in ecx and the shape pointer in eax, loaded per branch; the no-matrix branch copies the margin with fld/fstp where cl uses integer moves. Field names are mechanical (+0x40, +0x4c, matrix rows +0x20 / +0x30, out +0x00 / +0x10); unused third argument. */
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
double fabs(double);
#pragma intrinsic(fabs)
typedef struct { float x, y, z, w; } V4;
typedef struct { V4 right, up, at, pos; } Mat;
typedef struct { V4 sup, inf; } BBox;
typedef struct { char pad[0x40]; float r; float b, c; float margin; } Shape;
// MATCH: 0x00563090 FUN_00563090
void FUN_00563090(Shape *s, Mat *m, int unused, BBox *bb)
{
  if (m != 0) {
    float r = s->r;
    float ex = (float)fabs(m->at.x) * r + s->margin;
    float ey = (float)fabs(m->at.y) * r + s->margin;
    float ez = (float)fabs(m->at.z) * r + s->margin;
    bb->sup.x = ex + m->pos.x;
    bb->sup.y = ey + m->pos.y;
    bb->sup.z = ez + m->pos.z;
    bb->inf.x = m->pos.x - ex;
    bb->inf.y = m->pos.y - ey;
    bb->inf.z = m->pos.z - ez;
    return;
  }
  bb->sup.x = s->margin;
  bb->sup.y = s->margin;
  bb->sup.z = s->r + s->margin;
  bb->inf.x = -bb->sup.x;
  bb->inf.y = -bb->sup.y;
  bb->inf.z = -bb->sup.z;
}
