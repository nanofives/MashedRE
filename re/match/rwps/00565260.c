// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC 2026-12-01 0x00565260, rewritten by RACE-LOAD-WALLS-PHYS-SRC-2 2026-12-01 from the disassembly:
   NOT byte-identical (match.py 29.5%, was 25.3%; 185/190 ins). Matched now: the k / c computation 0x00565284..0x005652a7
   (c computed before k; k an unsigned int holding (unsigned short)(w & 0x3f), so the first compare is the 32-bit
   0x0056529e and the second the 16-bit 0x005652a7), and the unlink searches walk only through pp (the head copy is the
   one memory local, 0x005652d5 / 0x005653b1). Residue: the DDK build places the k == 0x3f block after the function tail
   instead of falling into it at 0x005652b1, and the frame slots differ. equiv.py NOT-PROVEN, first difference at
   orig 0x00565384 (was the entry), listed in PROVISIONAL.tsv. Removes object param_2 from the grid at param_1:
   - calls 0x00563f60(*(param_1+0xc010), param_2 & 0xffff) (0x0056527f);
   - map word w = *(u16 *)(param_1+0x8020+id*2) (0x00565284): k = w & 0x3f, c = w >> 6 (0x00565292..0x0056529a);
   - k == 0x3f (or 0xffff, 0x005652a7): unlinks id from the list headed by the low 10 bits of the dword
     param_1 + (c*5+0x2607)*4 (0x005652b1..0x00565360); else from the list headed by the low 10 bits of the word
     param_1+0x9820+(k+c*10)*2 (0x00565384..0x00565434) and, when the unlinked node's bit 15 is set (0x00565437),
     decrements bits 10..14 of that word or, when they are 0x1f, recounts them (0x00565441..0x00565493; the count
     loop at 0x0056546a never advances its node index, as in the original: the original tests i != 0x3ff once at
     0x00565464 and then loops on n < 0x1f alone);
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
#define G_ID(p,i)   (*(unsigned short *)((p) + 0x881e + (i) * 4))
#define G_NEXT(p,i) (*(unsigned short *)((p) + 0x8820 + (i) * 4))
#define G_MAP(p,i)  (*(unsigned short *)((p) + 0x8020 + (i) * 2))
#define G_SLOT(p,i) (*(unsigned short *)((p) + 0x9820 + (i) * 2))
// MATCH: 0x00565260 FUN_00565260
void FUN_00565260(int p,unsigned short id)
{
  unsigned short w;
  unsigned int k;
  unsigned short c;
  unsigned short f;
  unsigned short head;
  unsigned short head2;
  unsigned short *pp;
  unsigned int *cellp;
  unsigned short *slot;
  unsigned short *fn;
  unsigned short v;
  unsigned short i;
  int n;
  int j;
  unsigned int d;

  FUN_00563f60(*(int *)(p + 0xc010),id);
  w = G_MAP(p,id);
  c = w >> 6;
  k = (unsigned short)(w & 0x3f);
  if (k == 0x3f || (unsigned short)k == 0xffff) {
    cellp = (unsigned int *)(p + (c * 5 + 0x2607) * 4);
    head = *(unsigned short *)cellp & 0x3ff;
    pp = &head;
    while ((G_ID(p,*pp) & 0x3ff) != id && *pp != 0x3ff) {
      pp = &G_NEXT(p,*pp);
    }
    f = *pp;
    fn = &G_NEXT(p,f);
    if (pp == &head) {
      *cellp = *cellp & 0xfffffc00 | *fn;
    }
    else {
      *pp = *fn;
    }
  }
  else {
    slot = &G_SLOT(p,k + c * 10);
    head2 = *slot & 0x3ff;
    pp = &head2;
    while ((G_ID(p,*pp) & 0x3ff) != id && *pp != 0x3ff) {
      pp = &G_NEXT(p,*pp);
    }
    f = *pp;
    fn = &G_NEXT(p,f);
    if (pp == &head2) {
      *slot = *slot & 0xfc00 | *fn;
    }
    else {
      *pp = *fn;
    }
    if ((G_ID(p,f) & 0x8000) != 0) {
      v = *slot;
      if ((v & 0x7c00) != 0x7c00) {
        v = v - 0x400;
      }
      else {
        n = 0;
        i = v & 0x3ff;
        while (i != 0x3ff && n < 0x1f) {
          if ((G_ID(p,i) & 0x8000) != 0) {
            n++;
          }
        }
        v = v & 0x83ff | n << 10;
      }
      *slot = v;
    }
  }
  *fn = *(unsigned short *)(p + 0x981a);
  *(unsigned short *)(p + 0x981a) = f;
  if (c != 0) {
    cellp = (unsigned int *)(p + (c * 5 + 0x2607) * 4);
    if ((*(unsigned short *)cellp & 0x3ff) == 0x3ff) {
      for (j = 0; j < 8; j++) {
        if ((G_SLOT(p,c * 10 + j) & 0x8000) == 0) {
          return;
        }
        if ((G_SLOT(p,(unsigned short)j + c * 10) & 0x3ff) != 0x3ff) {
          return;
        }
      }
      d = *cellp;
      G_SLOT(p,(d >> 0x14 & 7) + (d >> 10 & 0x3ff) * 10) = 0x83ff;
      *cellp = *(unsigned short *)(p + 0xc00e);
      *(unsigned short *)(p + 0xc00e) = c;
    }
  }
}
