// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SLOT0038-6 0x00454b30: +0x38 slot target of the slot table 0x005f99c0 (census
   slot_table_classes.tsv, class A), no Ghidra function before this row (decomp_pc.py --create, transient).
   RwGlobals (DAT_007d3ff8) slot +0x20 called (6,0); FUN_004770a0(&DAT_0088fec0) (0x00454b44); slot +0x20
   (6,1). Then 4 records of 0x18 bytes at 0x00688304 (esi 0x0068830c, jl 0x0068836c): when +0x00 == 2 an
   RGBA local is set to ff ff ff ff (bl = 0xff, 0x00454b5e) and its byte 3 to
   _ftol(FUN_004c3b30(1.0f - +0x08 * 0.5f) * 255.0f) (0.5f [0x005cc32c], 1.0f [0x005cc320], 255.0f [0x005cd04c],
   all written as literals; FUN_004a2c48 = _ftol), then FUN_004b5750(*(int *)DAT_007d3ff8, 0, 0, &rgba, 0)
   (0x00454bb3). What closed it: the product held in a named float local t (the original keeps x*0.5 on the
   x87 stack and pops it with fstp st(0) after the subtraction). Field names are offsets only. */
/* ---- MATCH-S09 preamble (same text in every re/match/s09 source; not part of any function body) ----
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
typedef struct RGBA00454b30 { unsigned char r, g, b, a; } RGBA00454b30;
typedef struct Rec00454b30 { int f0; int f4; float f8; int fc; int f10; int f14; } Rec00454b30;
typedef void (*RsFn)(int, int);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(undefined1, DAT_0088fec0, 0x0088fec0);
MGLOBALA(Rec00454b30, DAT_00688304, 4, 0x00688304);
void FUN_004770a0(void *p0);
float FUN_004c3b30(float p0);
void FUN_004b5750(int p0, int p1, int p2, RGBA00454b30 *p3, int p4);
// MATCH: 0x00454b30 FUN_00454b30
void FUN_00454b30(void)
{
  int i;
  RGBA00454b30 c;
  float t;

  (*(RsFn *)(DAT_007d3ff8 + 0x20))(6,0);
  FUN_004770a0(&DAT_0088fec0);
  (*(RsFn *)(DAT_007d3ff8 + 0x20))(6,1);
  for (i = 0; i < 4; i++) {
    if (DAT_00688304[i].f0 == 2) {
      c.r = 0xff;
      c.g = 0xff;
      c.b = 0xff;
      c.a = 0xff;
      t = DAT_00688304[i].f8 * 0.5f;
      c.a = (unsigned char)(FUN_004c3b30(1.0f - t) * 255.0f);
      FUN_004b5750(*(int *)DAT_007d3ff8, 0, 0, &c, 0);
    }
  }
}
