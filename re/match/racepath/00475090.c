// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-NOROW-A 0x00475090 (run 60): hand source from the original disassembly (239 B, 0x00475090..0x0047517f,
   flow_extent.py; Ghidra has no function there). /GS frame: cookie dword [0x00616038] xor the return address at
   0x00475093..0x004750a0, checked by the tail jmp to 0x004a2be9.
   Mechanical: allocates 0x10 bytes through [[0x007d3ff8]+0x108](0x10, 0) and zeroes its four dwords; allocates an 8-byte
   node through the same slot (size 8, 0), stores it to dwords 0 and 1 of the 0x10 block; sprintf 0x004a2b60(buf[64],
   "%s%.2d" @0x005cead8, arg0, 0) and 0x004c5c00(arg1, buf): a nonzero result goes to node+4 with node+0 = 0. Then from
   1 up: the same sprintf with the counter and 0x004c5c00; on 0 it stops, else a new 8-byte node is linked from the
   previous node's dword 0 and gets the result at +4, 0 at +0. Last node's dword 0 = block dword 0; block dword 2 = the
   counter at the stop. Returns the 0x10 block. Match levers: memset (intrinsic) for the zeroing (mov edx,ebx copy at
   0x004750b7), do/while(tex) with the work under if(tex) (the loop keeps its jmp back at 0x00475160, not rotated). */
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
typedef void *(*RwMallocFn_00475090)(uint size, int hint);
typedef struct Node_00475090 { struct Node_00475090 *next; int tex; } Node_00475090;
typedef struct { Node_00475090 *first; Node_00475090 *cur; int count; int pad; } Head_00475090;
MGLOBAL(char *, DAT_007d3ff8, 0x007d3ff8);
MGLOBALA(char, s_fmt_005cead8, 7, 0x005cead8);
void *memset(void *p, int c, unsigned int n);
#pragma intrinsic(memset)
#ifdef __cplusplus
extern "C" {
#endif
int FUN_004a2b60(char *buf, char *fmt, ...);
int FUN_004c5c00(int dict, char *name);
#ifdef __cplusplus
}
#endif

// MATCH: 0x00475090 FUN_00475090
Head_00475090 *FUN_00475090(char *name, int dict)
{
  char buf[64];
  Head_00475090 *head;
  Node_00475090 *node;
  int tex;
  int i;

  head = (Head_00475090 *)(*(RwMallocFn_00475090 *)(DAT_007d3ff8 + 0x108))(0x10, 0);
  memset(head, 0, sizeof(Head_00475090));
  head->first = (Node_00475090 *)(*(RwMallocFn_00475090 *)(DAT_007d3ff8 + 0x108))(8, 0);
  node = head->first;
  head->cur = head->first;
  FUN_004a2b60(buf, s_fmt_005cead8, name, 0);
  tex = FUN_004c5c00(dict, buf);
  if (tex != 0) {
    node->tex = tex;
    node->next = 0;
  }
  i = 1;
  do {
    FUN_004a2b60(buf, s_fmt_005cead8, name, i);
    tex = FUN_004c5c00(dict, buf);
    if (tex != 0) {
      node->next = (Node_00475090 *)(*(RwMallocFn_00475090 *)(DAT_007d3ff8 + 0x108))(8, 0);
      node = node->next;
      node->tex = tex;
      node->next = 0;
      i++;
    }
  } while (tex != 0);
  node->next = head->first;
  head->count = i;
  return head;
}
