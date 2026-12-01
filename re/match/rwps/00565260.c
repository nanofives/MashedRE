// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x00565260: written from the disassembly and checked against it line by line;
   NOT byte-identical (match.py 25.3%, block layout and the k computation differ), equiv.py NOT-PROVEN, listed in
   PROVISIONAL.tsv. Removes object param_2 from the grid at param_1:
   - calls 0x00563f60(*(param_1+0xc010), param_2 & 0xffff) (0x0056527f);
   - map word w = *(u16 *)(param_1+0x8020+id*2) (0x00565284): k = w & 0x3f, c = w >> 6 (0x00565292..0x0056529a);
   - k == 0x3f (or 0xffff, 0x005652a7): unlinks id from the list headed by the low 10 bits of the dword
     param_1 + (c*5+0x2607)*4 (0x005652b1..0x00565360); else from the list headed by the low 10 bits of the word
     param_1+0x9820+(k+c*10)*2 (0x00565384..0x00565434) and, when the unlinked node's bit 15 is set (0x00565437),
     decrements bits 10..14 of that word or, when they are 0x1f, recounts them (0x00565441..0x00565493; the count
     loop at 0x0056546a never advances its node index, as in the original);
   - pushes the node on the free list at param_1+0x981a (0x0056549f..0x005654a9);
   - when c != 0 and that cell's list is empty and its 8 words have bit 15 set and empty lists (0x005654b0..0x00565510),
     writes 0x83ff to the parent word and pushes c on the cell free list at param_1+0xc00e (0x00565512..0x0056553c).
   Node records are 4 bytes at param_1+0x881e (+0 id word: low 10 bits id, bit 15 flag; +2 next). Names are mechanical. */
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
void FUN_00563f60(int a,unsigned int b);
#define ND_ID(p,i)   (*(unsigned short *)((p) + 0x881e + (i) * 4))
#define ND_NEXT(p,i) (*(unsigned short *)((p) + 0x8820 + (i) * 4))
// MATCH: 0x00565260 FUN_00565260
void FUN_00565260(int p,unsigned short id)
{
  unsigned short w;
  unsigned short k;
  unsigned short c;
  unsigned int *cell;
  unsigned short *slot;
  unsigned short *pp;
  unsigned short *fn;
  unsigned short f;
  unsigned short v;
  unsigned short i;
  int n;
  int j;
  unsigned int d;

  FUN_00563f60(*(int *)(p + 0xc010),id);
  w = *(unsigned short *)(p + 0x8020 + id * 2);
  k = w & 0x3f;
  c = w >> 6;
  if (k == 0x3f || k == 0xffff) {
    unsigned short cur;
    cell = (unsigned int *)(p + (c * 5 + 0x2607) * 4);
    pp = &cur;
    cur = (unsigned short)(*cell & 0x3ff);
    while ((ND_ID(p,cur) & 0x3ff) != id && cur != 0x3ff) {
      pp = &ND_NEXT(p,cur);
      cur = ND_NEXT(p,cur);
    }
    f = *pp;
    fn = &ND_NEXT(p,f);
    if (pp == &cur) {
      *cell = *cell & 0xfffffc00 | *fn;
    }
    else {
      *pp = *fn;
    }
  }
  else {
    unsigned short cur;
    slot = (unsigned short *)(p + 0x9820 + (k + c * 10) * 2);
    pp = &cur;
    cur = *slot & 0x3ff;
    while ((ND_ID(p,cur) & 0x3ff) != id && cur != 0x3ff) {
      pp = &ND_NEXT(p,cur);
      cur = ND_NEXT(p,cur);
    }
    f = *pp;
    fn = &ND_NEXT(p,f);
    if (pp == &cur) {
      *slot = *slot & 0xfc00 | *fn;
    }
    else {
      *pp = *fn;
    }
    if ((ND_ID(p,f) & 0x8000) != 0) {
      v = *slot;
      if ((v & 0x7c00) != 0x7c00) {
        v = v - 0x400;
      }
      else {
        n = 0;
        i = v & 0x3ff;
        while (i != 0x3ff && n < 0x1f) {
          if ((ND_ID(p,i) & 0x8000) != 0) {
            n = n + 1;
          }
        }
        v = v & 0x83ff | (n << 10);
      }
      *slot = v;
    }
  }
  *fn = *(unsigned short *)(p + 0x981a);
  *(unsigned short *)(p + 0x981a) = f;
  if (c != 0) {
    cell = (unsigned int *)(p + (c * 5 + 0x2607) * 4);
    if ((*(unsigned short *)cell & 0x3ff) == 0x3ff) {
      for (j = 0; j < 8; j++) {
        if ((*(unsigned short *)(p + 0x9820 + (c * 10 + j) * 2) & 0x8000) == 0) {
          return;
        }
        if ((*(unsigned short *)(p + 0x9820 + ((unsigned short)j + c * 10) * 2) & 0x3ff) != 0x3ff) {
          return;
        }
      }
      d = *cell;
      *(unsigned short *)(p + 0x9820 + ((d >> 0x14 & 7) + (d >> 10 & 0x3ff) * 10) * 2) = 0x83ff;
      *cell = *(unsigned short *)(p + 0xc00e);
      *(unsigned short *)(p + 0xc00e) = c;
    }
  }
}
