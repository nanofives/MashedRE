// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SLOT0038-6 0x00453690: +0x38 slot target of the slot table 0x005f99c0 (census
   slot_table_classes.tsv, class A), no Ghidra function before this row (decomp_pc.py --create, transient).
   Loop 1: 4 records of 0x1c bytes at 0x00684e40 (esi 0x00684e50, jl 0x00684ec0): when +0x00 != 0 and the
   float at +0x08 > 0.0f (fcomp [0x005d757c] = 0x00000000, written as a literal) call the object at +0x10
   through its own +0x48 slot with itself as the argument. Loop 2: 32 records of 0x110 bytes at 0x00684eac
   (esi 0x00684ef0, jl 0x006870f0): when +0x00 != 0 call FUN_00474d60(+0x44, 1) (0x004536d2),
   FUN_004e6680(+0x44) (0x004536da), RwGlobals (DAT_007d3ff8) slot +0x20 (8,0), FUN_00489910(+0x54)
   (0x004536f0), slot +0x20 (8,1). Both loops are int-index loops (cl 9176 emits the biased pointer IV with jl).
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
typedef struct Obj00453690 { char pad[0x48]; void (*f48)(struct Obj00453690 *); } Obj00453690;
typedef struct RecA00453690 { int f0; int f4; float f8; int fc; Obj00453690 *f10; int f14; int f18; } RecA00453690;
typedef struct RecB00453690 { int f0; char pad4[0x40]; int f44; char pad48[0xc]; int f54;
  char pad58[0xb8]; } RecB00453690;
typedef void (*RsFn)(int, int);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBALA(RecA00453690, DAT_00684e40, 4, 0x00684e40);
MGLOBALA(RecB00453690, DAT_00684eac, 32, 0x00684eac);
void FUN_00474d60(int p0, int p1);
void FUN_004e6680(int p0);
void FUN_00489910(int p0);
// MATCH: 0x00453690 FUN_00453690
void FUN_00453690(void)
{
  int i;

  for (i = 0; i < 4; i++) {
    if (DAT_00684e40[i].f0 != 0 && DAT_00684e40[i].f8 > 0.0f) DAT_00684e40[i].f10->f48(DAT_00684e40[i].f10);
  }
  for (i = 0; i < 32; i++) {
    if (DAT_00684eac[i].f0 != 0) {
      FUN_00474d60(DAT_00684eac[i].f44, 1);
      FUN_004e6680(DAT_00684eac[i].f44);
      (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,0);
      FUN_00489910(DAT_00684eac[i].f54);
      (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,1);
    }
  }
}
