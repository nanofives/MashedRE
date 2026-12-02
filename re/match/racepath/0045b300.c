// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SLOT0038-6 0x0045b300: +0x38 slot target of the slot table 0x005f99c0 (census
   slot_table_classes.tsv, class A), no Ghidra function before this row (decomp_pc.py --create, transient).
   RwGlobals (DAT_007d3ff8) slot +0x20 called (8,0); walk 0x24-byte records from 0x0068d15c while the
   pointer is below 0x0068d1ec (4 records); when +0x14 == 1 and +0x08 != 0 call the objects at +0x00 and
   +0x04 through their own +0x48 slot with themselves as the argument; slot +0x20 called (8,1).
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
typedef struct Obj0045b300 { char pad[0x48]; void (*f48)(struct Obj0045b300 *); } Obj0045b300;
typedef struct Rec0045b300 { Obj0045b300 *f0; Obj0045b300 *f4; int f8; int fc; int f10; int f14;
  int f18; int f1c; int f20; } Rec0045b300;
typedef void (*RsFn)(int, int);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBALA(Rec0045b300, DAT_0068d15c, 4, 0x0068d15c);
// MATCH: 0x0045b300 FUN_0045b300
void FUN_0045b300(void)
{
  int i;

  (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,0);
  for (i = 0; i < 4; i++) {
    if (DAT_0068d15c[i].f14 == 1 && DAT_0068d15c[i].f8 != 0) {
      DAT_0068d15c[i].f0->f48(DAT_0068d15c[i].f0);
      DAT_0068d15c[i].f4->f48(DAT_0068d15c[i].f4);
    }
  }
  (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,1);
}
