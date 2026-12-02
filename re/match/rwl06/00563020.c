// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* RACE-LOAD-STOP-00563020 0x00563020 (107 B, .rdata table 0x005e5330 slot +0x14 at 0x005e5344): from the listing 0x00563020..0x0056308a. Constants 0x005e537c = 0x3f2bbadc, 0x005cc9d8 = 0x3daaaaab, 0x005cc564 = 0x3e800000 (0.25), 0x005cc32c = 0x3f000000 (0.5), 0x005ce2f4 = 0x40490fdb. Field names mechanical (+0x40, +0x4c; out a +0x00..+0x18, out b +0x00..+0x08); float return in st0. 94.1% rw9044: residue = the original stores a[0] with fld st(0) + fstp where cl emits fst (same stored value); tried chained, named float / double / long double temp, CSE, comma, restrict and pointer forms (all 94.1%). Called twice in the ref1 race load (census arm s1). */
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
typedef struct { char pad[0x40]; float r; float b, c; float margin; } Shape;
// MATCH: 0x00563020 FUN_00563020
float FUN_00563020(Shape *s, float *a, float *b)
{
  float m = s->margin;
  float r = s->r;
  float h = (r + m * 0.67082f) * 2.0f;
  float mm;
  a[3] = 0.0f;
  a[4] = 0.0f;
  a[5] = 0.0f;
  a[6] = 1.0f;
  mm = m * m;
  a[1] = a[0] = h * h * 0.083333336f + mm * 0.25f;
  a[2] = mm * 0.5f;
  b[0] = b[1] = b[2] = 0.0f;
  return h * m * m * 3.1415927f;
}
