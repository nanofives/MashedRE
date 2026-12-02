// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* RACE-LOAD-STOP-00563020 0x0055c580 (70 B, .rdata table 0x005e4f50 type word 2 at +0x00, slot 0x005e4f5c): from the listing 0x0055c580..0x0055c5c5. Constants 0x005ccac0 = 0x3ecccccd (0.4), 0x005e4f94 = 0x40860a92 (4.1887903). Field name mechanical (+0x4c); out a +0x00..+0x18, out b +0x00..+0x08; float return in st0. Called 24 times in the ref1 race load (census arm s1, verify/raceload_20261201/RESULT_RACE-LOAD-STOP-00563020.md). */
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
typedef struct { char pad[0x4c]; float margin; } Shape;
// MATCH: 0x0055c580 FUN_0055c580
float FUN_0055c580(Shape *s, float *a, float *b)
{
  float m, mm;
  b[0] = b[1] = b[2] = 0.0f;
  a[3] = 0.0f;
  a[4] = 0.0f;
  a[5] = 0.0f;
  a[6] = 1.0f;
  m = s->margin;
  mm = m * m;
  a[2] = a[1] = a[0] = 0.4f * mm;
  return mm * m * 4.1887903f;
}
