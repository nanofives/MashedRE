// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-RW (run 58, 2026-12-01): 0x00535700 rewritten from the raw g2s body (51.7% ddk, 49.4% rw9044) to
   BYTE-IDENTICAL under rw9044 (VC6 SP5 cl 12.00.8804 + c2 13.00.9044, L-131). The lever: each switch arm is one 8-byte
   struct copy (*out = ext->pair), not two int stores, which puts the struct-copy scratch in the original's register
   rotation (edx) and param_2 in ecx. Offsets: ext = *(DAT_007dc57c + param_1) + 0x48; mask at ext+0x58 (0x00535715),
   override at ext+0x54 (0x005357c0), pairs at ext+0x04..+0x48 by case (jump tables 0x005357f8 / 0x00535818,
   index bytes 0x0053582c). Verdict lines: verify/raceload_walls_20261201/RESULT_RACE-LOAD-WALLS-RW.md. */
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
typedef struct { int a; int b; } Pair535700;
typedef struct {
  int pad0;
  Pair535700 p1;   /* +0x04, case 1 */
  Pair535700 p8;   /* +0x0c, case 8 */
  Pair535700 p10;  /* +0x14, case 0x10 */
  Pair535700 p4;   /* +0x1c, case 4 */
  Pair535700 p2;   /* +0x24, case 2 */
  Pair535700 p40;  /* +0x2c, case 0x40 */
  Pair535700 p20;  /* +0x34, case 0x20 */
  Pair535700 p80;  /* +0x3c, case 0x80 */
  Pair535700 p100; /* +0x44, case 0x100 */
  int pad4c, pad50;
  int over;        /* +0x54 */
  uint mask;       /* +0x58 */
} Ext535700;
MGLOBAL(int, DAT_007dc57c, 0x007dc57c);
// MATCH: 0x00535700 FUN_00535700
int FUN_00535700(int param_1,int *param_2,uint param_3,int param_4)
{
  Ext535700 *e;
  Pair535700 *out;
  out = (Pair535700 *)param_2;
  e = (Ext535700 *)(*(int *)(DAT_007dc57c + param_1) + 0x48);
  if ((e->mask & param_3) == 0) {
    out->a = 0;
    out->b = 0;
    return 0;
  }
  switch(param_3) {
  case 1: *out = e->p1; break;
  case 2: *out = e->p2; break;
  case 4: *out = e->p4; break;
  case 8: *out = e->p8; break;
  case 0x10: *out = e->p10; break;
  case 0x20: *out = e->p20; break;
  case 0x40: *out = e->p40; break;
  case 0x80: *out = e->p80; break;
  case 0x100: *out = e->p100; break;
  }
  if (e->over != 0) {
    out->b = e->over;
  }
  if ((out->a != 0) && ((param_4 & 0x40000000) == 0x40000000)) {
    *(uint *)(*(int *)(DAT_007dc57c + param_1) + 0x3c) |= param_3 | param_4;
  }
  return 1;
}
