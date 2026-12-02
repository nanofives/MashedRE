// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-00484360 (run 61) 0x00484360: atomic render callback that 0x004844a0 installs with
   FUN_004e5820(world, FUN_00484360) (re/match/racepath/004844a0.c). Transcribed from the disassembly of
   0x00484360..0x00484494 (309 B, ret at 0x00484494). Census: class A, 24 calls in the race window
   (verify/raceload_20261202/census_norow/RESULT_RACE-TICK-CENSUS-NOROW-WEAK.md @ aa1257f50).
   0x00484280 takes its item in ECX (mov ecx,edi at 0x00484472): cl 13.00.9176 gives that register convention
   to a same-TU static callee, so its body is written `static` above (text of re/match/s14/00484280.c, which
   is 100% byte-identical; no MATCH line here, it is scored there). The indirect call at 0x00484392 is slot
   +0xe8 of DAT_007d3ff8 with two cdecl arguments (FUN_0055dec0(geometry), 0x005ceb8c), popped together with
   the following calls by the add esp,0x2c at 0x004843ec.
   Layout lever: the first form `if (FUN_0047c270(v) || FUN_0047c2d0(...)) { append; return; }` scored 84.0%
   (c2 sank the append block 0x0048441e..0x00484438 to the end); a join variable `vis` (or the append written
   once per test) keeps it inline after `je 0x00484439` as in the original. The count test `> 0` gives the jbe
   at 0x004843f7. 309 B whole symbol BYTE-IDENTICAL (verify/raceload_20261202/src_00484360/match_bytes.txt). */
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
typedef void (*ItemFn)(void *item);
typedef void (*RwSlotFn)(int a, void *b);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBAL(char, DAT_005ceb8c, 0x005ceb8c);
MGLOBAL(char, DAT_0066d728, 0x0066d728);
MGLOBAL(int, DAT_006cfc88, 0x006cfc88);
MGLOBAL(int, DAT_006cf06c, 0x006cf06c);
MGLOBALA(int, DAT_006cf888, 0x100, 0x006cf888);
MGLOBAL(int, DAT_006cfc90, 0x006cfc90);
MGLOBAL(int, DAT_006cfca0, 0x006cfca0);
MGLOBAL(int, DAT_006cf068, 0x006cf068);
MGLOBAL(int, DAT_006cfc8c, 0x006cfc8c);
MGLOBAL(int, DAT_006cf880, 0x006cf880);
MGLOBALA(void *, DAT_006cf078, 0x202, 0x006cf078);
MGLOBAL(int, DAT_006cfc98, 0x006cfc98);
MGLOBAL(int, DAT_006cfc9c, 0x006cfc9c);
MGLOBAL(ItemFn, DAT_006cf070, 0x006cf070);
int   FUN_00543dc0(int atomic, int index);
float FUN_00543e00(int geom, int index);
int   FUN_0055dec0(void *p);
int   FUN_00550bc0(int geom);
int   FUN_0047c270(float *sphere);
int   FUN_0047c2d0(int box);
void  FUN_004292d0(void *L, void *out);
void  FUN_004292c0(void *L, int v);

/* 0x00484280 (scored in re/match/s14/00484280.c): here so cl gives the call at 0x00484474 the ECX convention */
static void FUN_00484280(void *item)
{
  DAT_006cf078[DAT_006cf880] = item;
  DAT_006cf880++;
  if (DAT_006cfc98 == 0 && DAT_006cfc9c == 0) {
    DAT_006cf070(item);
  }
}

// MATCH: 0x00484360 FUN_00484360
int FUN_00484360(int atomic)
{
  int geom;
  float v[4];

  geom = FUN_00543dc0(atomic, 0);
  (*(RwSlotFn *)(DAT_007d3ff8 + 0xe8))(FUN_0055dec0((void *)geom), &DAT_005ceb8c);
  FUN_00550bc0(geom);
  DAT_006cfc88 += *(unsigned short *)(atomic + 0x84);
  DAT_006cf06c++;
  v[0] = FUN_00543e00(geom, 0);
  v[1] = FUN_00543e00(geom, 1);
  v[2] = FUN_00543e00(geom, 2);
  v[3] = FUN_00543e00(geom, 3);
  if (*(unsigned short *)(atomic + 0x84) > 0) {
    int vis = FUN_0047c270(v);
    if (!vis) vis = FUN_0047c2d0(atomic + 0x60);
    if (vis) {
      DAT_006cf888[DAT_006cfc90] = atomic;
      DAT_006cfc90++;
      return atomic;
    }
    if (FUN_0055dec0(&DAT_0066d728) == 1) {
      FUN_004292d0(&DAT_0066d728, &DAT_006cfca0);
      FUN_004292c0(&DAT_0066d728, 0);
    }
    if (DAT_006cfca0 != 0) return atomic;
    FUN_00484280((void *)atomic);
    DAT_006cf068 += *(unsigned short *)(atomic + 0x84);
  }
  DAT_006cfc8c++;
  return atomic;
}
