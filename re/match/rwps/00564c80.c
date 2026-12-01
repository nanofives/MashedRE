// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-SRC-2 2026-12-01 0x00564c80: written from the disassembly and checked against it block by block;
   match.py --bytes BYTE-IDENTICAL (1179 B), relocheck OK. Inserts object id (param_2) with box param_3 into the grid at
   param_1 and returns param_1 (0x00564e7c, 0x00565112):
   - box record param_1 + id*0x20: +0x10..+0x18 = param_3[4..6] - m, +0..+8 = m + param_3[0..2], m = *(float *)(param_1+0xc014)
     (0x00564c8e..0x00564ced); calls 0x005646c0(param_1, box, id) (0x00564cf0);
   - copies the 8 dwords at param_1+0x7fe0 to cur (0x00564cf5..0x00564d07); when the six x87 compares 0x00564d14..0x00564d7f
     pass, oct = 0x00564310(sub, box, cur) (0x00564d8c) and, while oct != 0xffff: cur = sub, w = word param_1+0x9820 +
     (oct + lvl*10)*2 (0x00564dc1), bit 15 set ends the walk, else lvl = w, oct = 0x00564310(sub, box, cur) (0x00564dd5..0x00564ded);
   - oct == 0xffff (0x00564dfc..0x00564e84): pops a node from the free list word param_1+0x981a, keeps its id word bits 10..15
     and ors in id, links it at the head of the dword list param_1 + (lvl+0x79b)*0x14, writes oct&0x3f | lvl<<6 to
     param_1+0x8020+id*2;
   - else (0x00564e85..0x0056510b): pops a node, links it at the head of the word list w, writes the map word, and when
     0x005641b0(box, cur) != 0 (0x00564f1a) sets the node's bit 15, adds 0x400 to w unless bits 10..14 are 0x1f, and when
     bits 10..14 of w are above 3 and the cell free list word param_1+0xc00e is not 0x3ff: pops cell c, w = c, cell dword
     param_1+(c*5+0x2607)*4 = ((oct<<10)|lvl)<<10|0x3ff, the 8 words of c = 0x83ff (0x00564fd2 loop), and walks the old list:
     a node with bit 15 set goes through 0x00564310 / 0x00565120 / 0x005641b0 and then 0x005651b0 or clears its bit 15
     (0x0056502b..0x005650de), any other node through 0x00565160 with map word c<<6|0x3f (0x005650e0..0x005650f7).
   Node records are 4 bytes at param_1+0x881e (+0 id word: low 10 bits id, bit 15 flag; +2 next). Names are mechanical.
   Match levers (each measured with match.py): the box pointers are written as expressions (G_BOX), not variables (a pointer
   variable took a register the original gives to an integer); `|= 0x8000` / `&= 0x7fff` on the id word (the compiler narrows
   them to the byte ops at 0x00564f2e / 0x005650d2); the 8-word store is a do-while; base = c*10 after i = 0; the callees
   0x00565120 / 0x00565160 / 0x005651b0 take unsigned short arguments (the original pushes c unmasked at 0x00565082) and
   0x00564310 returns unsigned short with o an unsigned int (0x00565057 `mov bx, ax` + `and ebx, 0xffff`). The callees' own
   sources (re/match/rwps/005651b0.c, 00565120.c, re/match/rwl05/00565160.c, 00564310.c) declare those parameters / that
   return as unsigned int and mask inside: same cdecl stack slots and EAX, different declared width. */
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
#ifndef B5641B0_DEFINED
#define B5641B0_DEFINED
typedef struct { float x; float y; float z; float w; } V5641b0;
typedef struct { V5641b0 a; V5641b0 b; } B5641b0;
#endif
void FUN_005646c0(int param_1,B5641b0 *param_2,unsigned short param_3);
unsigned short FUN_00564310(float *param_1,float *param_2,float *param_3);
int FUN_005641b0(B5641b0 *param_1,B5641b0 *param_2);
void FUN_00565120(int param_1,unsigned short param_2,unsigned short param_3,unsigned short param_4);
void FUN_00565160(int param_1,unsigned short param_2,unsigned short param_3);
void FUN_005651b0(int param_1,unsigned short param_2,unsigned short param_3);
#define G_ID(p,i)   (*(unsigned short *)((p) + 0x881e + (i) * 4))
#define G_NEXT(p,i) (*(unsigned short *)((p) + 0x8820 + (i) * 4))
#define G_MAP(p,i)  (*(unsigned short *)((p) + 0x8020 + (i) * 2))
#define G_SLOT(p,i) (*(unsigned short *)((p) + 0x9820 + (i) * 2))
#define G_BOX(p,i)  ((B5641b0 *)((p) + (i) * 0x20))
// MATCH: 0x00564c80 FUN_00564c80
int FUN_00564c80(int p,unsigned short id,B5641b0 *b)
{
  B5641b0 cur;
  B5641b0 sub;
  unsigned short oct;
  unsigned short lvl;
  unsigned short w;
  unsigned short n;
  unsigned short *slot;
  unsigned short c;
  unsigned short list;
  unsigned short next;
  unsigned int o;
  unsigned short k;
  unsigned int base;
  int i;

  G_BOX(p,id)->b.x = b->b.x - *(float *)(p + 0xc014);
  G_BOX(p,id)->b.y = b->b.y - *(float *)(p + 0xc014);
  G_BOX(p,id)->b.z = b->b.z - *(float *)(p + 0xc014);
  G_BOX(p,id)->a.x = *(float *)(p + 0xc014) + b->a.x;
  G_BOX(p,id)->a.y = b->a.y + *(float *)(p + 0xc014);
  G_BOX(p,id)->a.z = b->a.z + *(float *)(p + 0xc014);
  FUN_005646c0(p,G_BOX(p,id),id);
  cur = *(B5641b0 *)(p + 0x7fe0);
  lvl = 0;
  oct = 0xffff;
  if (G_BOX(p,id)->b.x >= cur.b.x && G_BOX(p,id)->a.x <= cur.a.x &&
      G_BOX(p,id)->b.y >= cur.b.y && G_BOX(p,id)->a.y <= cur.a.y &&
      G_BOX(p,id)->b.z >= cur.b.z && G_BOX(p,id)->a.z <= cur.a.z &&
      (oct = (unsigned short)FUN_00564310((float *)&sub,(float *)G_BOX(p,id),(float *)&cur)) != 0xffff) {
    do {
      cur = sub;
      w = G_SLOT(p,oct + lvl * 10);
      if ((w & 0x8000) != 0) {
        break;
      }
      lvl = w;
      oct = (unsigned short)FUN_00564310((float *)&sub,(float *)G_BOX(p,id),(float *)&cur);
    } while (oct != 0xffff);
  }
  if (oct == 0xffff) {
    n = *(unsigned short *)(p + 0x981a);
    *(unsigned short *)(p + 0x981a) = G_NEXT(p,n);
    G_ID(p,n) = G_ID(p,n) & 0xfc00 | id;
    G_NEXT(p,n) = *(unsigned short *)(p + (lvl + 0x79b) * 0x14) & 0x3ff;
    *(unsigned int *)(p + (lvl + 0x79b) * 0x14) = *(unsigned int *)(p + (lvl + 0x79b) * 0x14) & 0xfffffc00 | n;
    G_MAP(p,id) = oct & 0x3f | lvl << 6;
    return p;
  }
  n = *(unsigned short *)(p + 0x981a);
  *(unsigned short *)(p + 0x981a) = G_NEXT(p,n);
  G_ID(p,n) = id;
  slot = &G_SLOT(p,oct + lvl * 10);
  G_NEXT(p,n) = *slot & 0x3ff;
  *slot = *slot & 0xfc00 | n;
  G_MAP(p,id) = oct & 0x3f | lvl << 6;
  if (FUN_005641b0(G_BOX(p,id),&cur) != 0) {
    G_ID(p,n) |= 0x8000;
    if ((*slot & 0x7c00) != 0x7c00) {
      *slot = *slot + 0x400;
    }
    if ((*slot & 0x7c00) > 0xc00) {
      c = *(unsigned short *)(p + 0xc00e);
      if (c != 0x3ff) {
        list = *slot & 0x3ff;
        *(unsigned short *)(p + 0xc00e) = *(unsigned short *)(p + (c * 5 + 0x2607) * 4);
        *slot = c;
        *(unsigned int *)(p + (c * 5 + 0x2607) * 4) = ((unsigned int)oct << 10 | lvl) << 10 | 0x3ff;
        i = 0;
        base = c * 10;
        do {
          G_SLOT(p,(unsigned short)i + base) = 0x83ff;
          i++;
        } while (i < 8);
        while (list != 0x3ff) {
          next = G_NEXT(p,list);
          k = G_ID(p,list) & 0x3ff;
          if ((G_ID(p,list) & 0x8000) != 0) {
            o = (unsigned short)FUN_00564310((float *)&sub,(float *)G_BOX(p,k),(float *)&cur);
            G_NEXT(p,list) = G_SLOT(p,(unsigned short)o + base) & 0x3ff;
            FUN_00565120(p,c,o,list);
            G_MAP(p,k) = o & 0x3f | c << 6;
            if (FUN_005641b0(G_BOX(p,k),&sub) != 0) {
              FUN_005651b0(p,c,o);
            }
            else {
              G_ID(p,list) &= 0x7fff;
            }
          }
          else {
            FUN_00565160(p,c,list);
            G_MAP(p,k) = c << 6 | 0x3f;
          }
          list = next;
        }
      }
    }
  }
  return p;
}
