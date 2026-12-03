// FLAGS: /O2 /Ob1 /G5
/* MATCH-RWL01 0x004cca80 (RWCORE-HAND-3-AFTER-ANCHOR, 2026-12-03): new source from the listing 0x004cca80..0x004ccb9d (286 B,
   pc_funcs.csv; hooks.csv C1, no re/match source before this row). Free-list entry allocator: installed at 0x007d3fe0 by
   RwEngineInit 0x004c32b0. Record r: +0 entry size, +4 entries per block, +8 bitmap bytes, +0xc alignment, +0x10 block list
   (next, prev). Block: +0 next, +4 prev, +8 bitmap.
   43.6% (match.py --bytes, regs 68.2%, ops 79.1%; relocheck BAD only by the code shift). Byte value held as uint (uchar gave a
   different register assignment, 30.7%); the new block size goes through the local 'left' (43.6% against 40.9% inline).
   PROVISIONAL (re/match/PROVISIONAL.tsv, the differing instructions listed there); in-situ ref1 replay IDENTICAL-FOR-N 600 of 600
   with the body executed (verify/rwcorehand_20261203/RESULT_RWCORE-HAND-3-AFTER-ANCHOR.md). Not C4. */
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
typedef struct FLLink_004cca80 {
  struct FLLink_004cca80 *next;
  struct FLLink_004cca80 *prev;
} FLLink_004cca80;
typedef struct {
  uint entrySize;
  uint entriesPerBlock;
  uint heapSize;
  uint alignment;
  FLLink_004cca80 blockList;
} FreeList_004cca80;
typedef void *(*fpMalloc_004cca80)(uint size, uint hint);
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
void *memset(void *d, int c, unsigned int n);
#pragma intrinsic(memset)

// MATCH: 0x004cca80 FUN_004cca80
void *FUN_004cca80(FreeList_004cca80 *fl, uint hint)
{
  FLLink_004cca80 *blk;
  uint heapSize;
  uint i;
  uint bit;
  uint left;
  uint b;
  uchar *nb;
  void *result;

  result = 0;
  blk = (&fl->blockList)->next;
  heapSize = fl->heapSize;
  while (blk != (&fl->blockList) && !result) {
    left = fl->entriesPerBlock;
    for (i = 0; i < heapSize && !result; i++) {
      b = ((uchar *)blk)[8 + i];
      if (b == 0xff) {
        left -= 8;
      } else {
      for (bit = 0; bit < 8 && left > 0; bit++, left--) {
        if (!(b & (0x80 >> bit))) {
          ((uchar *)blk)[8 + i] = b | (0x80 >> bit);
          result = (void *)((((uint)blk + fl->alignment + heapSize + 7) & ~(fl->alignment - 1)) +
                            (bit + i * 8) * fl->entrySize);
          break;
        }
      }
      }
    }
    blk = blk->next;
  }

  if (!result) {
    left = fl->entriesPerBlock * fl->entrySize + fl->alignment;
    nb = (uchar *)(*(fpMalloc_004cca80 *)(DAT_007d3ff8 + 0x108))(left + heapSize + 7, hint);
    if (!nb) {
      return 0;
    }
    memset(nb + 8, 0, heapSize);
    ((FLLink_004cca80 *)nb)->prev = (&fl->blockList);
    ((FLLink_004cca80 *)nb)->next = (&fl->blockList)->next;
    (&fl->blockList)->next->prev = (FLLink_004cca80 *)nb;
    (&fl->blockList)->next = (FLLink_004cca80 *)nb;
    nb[8] = 0x80;
    result = (void *)(((uint)nb + fl->alignment + heapSize + 7) & ~(fl->alignment - 1));
  }
  return result;
}
