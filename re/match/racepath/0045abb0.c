// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SLOT0038-6 0x0045abb0: +0x38 slot target of the slot table 0x005f99c0 (census
   slot_table_classes.tsv, class A), no Ghidra function before this row (decomp_pc.py --create, transient).
   RwGlobals (DAT_007d3ff8) slot +0x20 called (8,0) at 0x0045abba; 4 records of 0x68 bytes based at 0x0068bb60,
   walked from the last down (esi 0x0068bd10 / 0x0068bd24, compare 0x0068bb70 / 0x0068bb84): +0x10 != 0 is
   passed to FUN_00489910 (0x0045abd0); slot +0x20 called (8,1) at 0x0045abea; second walk: +0x00 != 0 calls
   the object at +0x24 through its own +0x48 slot with itself as the argument (0x0045ac05).
   The loops are written with the compare on the field address (&p->f10 / &p->f24), the 0x00456c30 shape.
   Field names are offsets only. */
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
typedef struct Obj0045abb0 { char pad[0x48]; void (*f48)(struct Obj0045abb0 *); } Obj0045abb0;
typedef struct Rec0045abb0 { int f0; int f4; int f8; int fc; int f10; int f14; int f18; int f1c; int f20;
  Obj0045abb0 *f24; char pad28[0x40]; } Rec0045abb0;
typedef void (*RsFn)(int, int);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBALA(Rec0045abb0, DAT_0068bb60, 4, 0x0068bb60);
void FUN_00489910(int p0);
// MATCH: 0x0045abb0 FUN_0045abb0
void FUN_0045abb0(void)
{
  Rec0045abb0 *p;

  (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,0);
  p = DAT_0068bb60 + 4;
  do {
    p--;
    if (p->f10 != 0) FUN_00489910(p->f10);
  } while (&p->f10 != &DAT_0068bb60[0].f10);
  (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,1);
  p = DAT_0068bb60 + 4;
  do {
    p--;
    if (p->f0 != 0) p->f24->f48(p->f24);
  } while (&p->f24 != &DAT_0068bb60[0].f24);
}
