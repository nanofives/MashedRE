// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x005641b0: written from the disassembly. Two 16-byte-stride vectors per
   box (+0x00 and +0x10). t.b = param_2->b * 0.6f + param_2->a * 0.39999998f and t.a = param_2->a * 0.6f +
   param_2->b * 0.39999998f (0x005641bd..0x0056425b; the constants are the .rdata words 0x005cc318 = 0x3f19999a and
   0x005e5418 = 0x3ecccccc, written as literals); returns 1 when the three hi bits (param_1->b > t.b,
   0x0056425f..0x005642a8) OR the three lo bits (t.a > param_1->a, 0x005642aa..0x005642ee) give 7 (0x00564300..0x00564308). */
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
typedef struct { float x; float y; float z; float w; } V5641b0;
typedef struct { V5641b0 a; V5641b0 b; } B5641b0;
// MATCH: 0x005641b0 FUN_005641b0
int FUN_005641b0(B5641b0 *param_1,B5641b0 *param_2)
{
  B5641b0 t;

  t.b.x = param_2->b.x * 0.6f;
  t.b.y = param_2->b.y * 0.6f;
  t.b.z = param_2->b.z * 0.6f;
  t.b.x += param_2->a.x * 0.39999998f;
  t.b.y += param_2->a.y * 0.39999998f;
  t.b.z += param_2->a.z * 0.39999998f;
  t.a.x = param_2->a.x * 0.6f;
  t.a.y = param_2->a.y * 0.6f;
  t.a.z = param_2->a.z * 0.6f;
  t.a.x += param_2->b.x * 0.39999998f;
  t.a.y += param_2->b.y * 0.39999998f;
  t.a.z += param_2->b.z * 0.39999998f;
  return (((param_1->b.x > t.b.x) + ((param_1->b.y > t.b.y) + (param_1->b.z > t.b.z) * 2) * 2) | ((t.a.x > param_1->a.x) + ((t.a.y > param_1->a.y) + (t.a.z > param_1->a.z) * 2) * 2)) == 7;
}
