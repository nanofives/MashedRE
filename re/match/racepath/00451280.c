// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A 0x00451280 (run 60): hand source from the original disassembly (re/tools/match/odis.py) and
   decomp_pc.py --create (Ghidra has no function there: the only reference is the TRAINING per-track hook record, slot 0
   at .data 0x005f340c, table 0x005f33f8). 302 B, 0x00451280..0x004513ae.
   Mechanical: calls 0x004511c0(p), 0x0048bd90(0), stores 0x00475090("water" @0x005ce2d0, [p+0x105d0]) to 0x0088ff90,
   calls 0x00489dc0(0, 0x0040bb30("smoke" @0x005cca08)); then for i in 0..[p+0x10008]-1: copies the 12-byte record at
   p+0x2030+i*0x40, subtracts [0x005cc32c] (0x3f000000 = 0.5f) from its second float and calls
   0x00489ce0(n, &rec, 0x3a83126f, &c, &b), n counting up once i > 3 (cmp esi,3 / jle at 0x00451361);
   then stores [p+0x10618] to 0x0088ff8c, calls 0x00558ca0(0x00623df0, that value), and calls 0x004758f0([p+0x1013c])
   when [0x00636ad4] != 0. The initial values of the three local vectors are the dwords stored at 0x004512b2..0x004512f2. */
/* ---- MATCH-S07 preamble (same text in every re/match/s07 source; not part of any function body) ----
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
typedef struct { float x, y, z; } V3_00451280;
MGLOBAL(int, DAT_0088ff90, 0x0088ff90);
MGLOBAL(int, DAT_0088ff8c, 0x0088ff8c);
MGLOBAL(int, DAT_00636ad4, 0x00636ad4);
MGLOBAL(float, DAT_005cc32c, 0x005cc32c);
MGLOBALA(char, s_water_005ce2d0, 6, 0x005ce2d0);
MGLOBALA(char, s_smoke_005cca08, 6, 0x005cca08);
MGLOBALA(int, DAT_00623df0, 1, 0x00623df0);
#ifdef __cplusplus
extern "C" {
#endif
void FUN_004511c0(int p0);
void FUN_0048bd90(int p0);
int FUN_00475090(char *p0, int p1);
int FUN_0040bb30(char *p0);
void FUN_00489dc0(int p0, int p1);
void FUN_00489ce0(int p0, V3_00451280 *p1, float p2, V3_00451280 *p3, V3_00451280 *p4);
void FUN_00558ca0(int *p0, int p1);
void FUN_004758f0(int p0);
#ifdef __cplusplus
}
#endif

// MATCH: 0x00451280 FUN_00451280
void FUN_00451280(int param_1)
{
  V3_00451280 pos;
  V3_00451280 b;
  V3_00451280 c;
  int n;
  int i;
  V3_00451280 *rec;

  FUN_004511c0(param_1);
  FUN_0048bd90(0);
  DAT_0088ff90 = FUN_00475090(s_water_005ce2d0, *(int *)(param_1 + 0x105d0));
  pos.x = -46.74f;
  pos.y = 0.747f;
  pos.z = -70.071f;
  c.x = -0.0075f;
  c.y = 0.015f;
  c.z = -0.0075f;
  b.x = 0.0075f;
  b.y = 0.04f;
  b.z = 0.0075f;
  FUN_00489dc0(0, FUN_0040bb30(s_smoke_005cca08));
  n = 0;
  i = 0;
  if (0 < *(int *)(param_1 + 0x10008)) {
    rec = (V3_00451280 *)(param_1 + 0x2030);
    do {
      pos = *rec;
      pos.y = pos.y - DAT_005cc32c;
      FUN_00489ce0(n, &pos, 0.001f, &c, &b);
      if (3 < i) {
        n = n + 1;
      }
      i = i + 1;
      rec = (V3_00451280 *)((char *)rec + 0x40);
    } while (i < *(int *)(param_1 + 0x10008));
  }
  DAT_0088ff8c = *(int *)(param_1 + 0x10618);
  FUN_00558ca0(DAT_00623df0, DAT_0088ff8c);
  if (DAT_00636ad4 != 0) {
    FUN_004758f0(*(int *)(param_1 + 0x1013c));
  }
}
