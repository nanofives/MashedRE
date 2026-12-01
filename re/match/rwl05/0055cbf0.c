// FLAGS: /O2 /Ob1 /G6
// TOOLCHAIN rw9044
/* RACE-LOAD-X87-SLOTS 2026-12-01 0x0055cbf0 (335 B, .rdata table 0x005e4fd8 slot +0x18 at 0x005e4ff0): hand from the listing 0x0055cbf0..0x0055cd3e, 55.3% under rw9044 /G6 (/G5 44.7%, ddk /G6 49.1%); g2s raw 10.7%. /G6 is the best score only, the rwl05 neighbours carry /G5 [UNCERTAIN: flags not otherwise evidenced]. Residue: the original copies the six shape floats (+0x40..+0x4c) to locals with fld/fstp where cl uses integer moves, and holds the matrix pointer in ecx where cl uses eax. Field names are mechanical; unused third argument. */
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
typedef struct { float x, y, z; } V3;
typedef struct { float x, y, z, w; } V4;
typedef struct { V4 right, up, at, pos; } Mat;
typedef struct { V4 sup, inf; } BBox;
typedef struct { char pad[0x40]; V3 h; float margin; } Shape;
// MATCH: 0x0055cbf0 FUN_0055cbf0
void FUN_0055cbf0(Shape *s, Mat *m, int unused, BBox *bb)
{
  V3 c;
  V3 h;
  c.x = s->margin;
  c.y = s->margin;
  c.z = s->margin;
  h.x = s->h.x;
  h.y = s->h.y;
  h.z = s->h.z;
  if (m != 0) {
    bb->sup.x = (float)fabs(m->right.x) * h.x + (float)fabs(m->up.x) * h.y + (float)fabs(m->at.x) * h.z;
    bb->sup.y = (float)fabs(m->right.y) * h.x + (float)fabs(m->up.y) * h.y + (float)fabs(m->at.y) * h.z;
    bb->sup.z = (float)fabs(m->right.z) * h.x + (float)fabs(m->up.z) * h.y + (float)fabs(m->at.z) * h.z;
    bb->sup.x = c.x + bb->sup.x;
    bb->sup.y = bb->sup.y + c.y;
    bb->sup.z = bb->sup.z + c.z;
    bb->inf.x = m->pos.x - bb->sup.x;
    bb->inf.y = m->pos.y - bb->sup.y;
    bb->inf.z = m->pos.z - bb->sup.z;
    bb->sup.x = m->pos.x + bb->sup.x;
    bb->sup.y = m->pos.y + bb->sup.y;
    bb->sup.z = m->pos.z + bb->sup.z;
    return;
  }
  bb->sup.x = c.x + h.x;
  bb->sup.y = h.y + c.y;
  bb->sup.z = h.z + c.z;
  bb->inf.x = -bb->sup.x;
  bb->inf.y = -bb->sup.y;
  bb->inf.z = -bb->sup.z;
}
