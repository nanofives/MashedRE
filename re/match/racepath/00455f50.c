// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-SLOT0038-6 0x00455f50: +0x38 slot target of the slot table 0x005f99c0 (slot 0x005f9a38,
   census slot_table_classes.tsv, class A), no Ghidra function before this row (decomp_pc.py --create).
   NOT CLOSED: 86.4% (regs 88.6%), 115 B against 119 B. When FUN_0040e350() == 6 (0x00455f55): one loop walks
   two tables from the last record down, 5 records each: A = 0x2c-byte records at 0x006885ec (edi 0x006886cc),
   B = 0x6c-byte records at 0x00688400 (esi 0x00688630, jne 0x00688414). A: +0x00 != 0 calls the object at
   +0x04 through its own +0x48 slot (0x00455f76). B: +0x00 != 0 -> (+0x10 != 0 -> object at +0x14 through its
   +0x48 slot, 0x00455f91), RwGlobals (DAT_007d3ff8) slot +0x20 (8,0), FUN_00489c30(+0x18) (0x00455fa7),
   slot +0x20 (8,1). Residual: the original loads edi before esi (0x00455f5c / 0x00455f61) and pads the B
   test at 0x00455f80 to 16 bytes with lea esp,[esp] (0x00455f7c), which cl emits for a loop head; ours
   loads esi first and has no pad. Tried: init order swap, decrement order swap, index loop i = 4..0,
   top-tested while, continue form, Ghidra int* form, do{}while(0) around either test, while(..){..break;},
   permuter 4 rounds / walk 60 (515 compiles, no gain). equiv.py: NOT-PROVEN indirect-call-esp-reset (the
   pad lea esp,[esp] reads as an ESP restore). Field names are offsets only. */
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
typedef struct Obj00455f50 { char pad[0x48]; void (*f48)(struct Obj00455f50 *); } Obj00455f50;
typedef struct RecA00455f50 { int f0; Obj00455f50 *f4; char pad8[0x24]; } RecA00455f50;
typedef struct RecB00455f50 { int f0; int f4; int f8; int fc; int f10; Obj00455f50 *f14; int f18;
  char pad1c[0x50]; } RecB00455f50;
typedef void (*RsFn)(int, int);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
MGLOBALA(RecA00455f50, DAT_006885ec, 5, 0x006885ec);
MGLOBALA(RecB00455f50, DAT_00688400, 5, 0x00688400);
int FUN_0040e350(void);
void FUN_00489c30(int p0);
// MATCH: 0x00455f50 FUN_00455f50
void FUN_00455f50(void)
{
  RecA00455f50 *a;
  RecB00455f50 *b;

  if (FUN_0040e350() == 6) {
    b = DAT_00688400 + 5;
    a = DAT_006885ec + 5;
    do {
      a--;
      b--;
      if (a->f0 != 0) a->f4->f48(a->f4);
      if (b->f0 != 0) {
        if (b->f10 != 0) b->f14->f48(b->f14);
        (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,0);
        FUN_00489c30(b->f18);
        (*(RsFn *)(DAT_007d3ff8 + 0x20))(8,1);
      }
    } while (&b->f14 != &DAT_00688400[0].f14);
  }
}
