// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-CRT-2 2026-12-01: 100% BYTE-IDENTICAL under rw9044 (also ddk: see RESULT). Was 51.4%. Typed arena (cursor at
   +8) and a 16-byte header {buckets, nbuckets, count, entries}; the esi/edi swap went away once the cursor is aligned
   and stored before h is taken from it (0x00568d2c..0x00568d47). */
/* MATCH-RWL06 h3 0x00568d20: best 51.4% (regs 87.1%, ops 92.9%), class (b). double align (+0x1f) found; original keeps param_1 in esi and the new record in edi, ours swaps them; loop index forms and declaration order tried. */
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
typedef struct Arena8d20 { int f0; int f4; unsigned int cur; } Arena8d20;          /* cur at +8 */
typedef struct Hash8d20 { unsigned int *buckets; unsigned int nbuckets; unsigned int count; void *entries; } Hash8d20;
void FUN_00564100(void *dst, int val, unsigned int size);
#define ALIGN16(x) (((x) + 0xf) & ~0xfU)
// MATCH: 0x00568d20 FUN_00568d20
Hash8d20 *FUN_00568d20(Arena8d20 *ar, unsigned int n)
{
  Hash8d20 *h;
  unsigned int i;

  ar->cur = ALIGN16(ar->cur);
  h = (Hash8d20 *)ar->cur;
  ar->cur = ALIGN16(ar->cur + sizeof(Hash8d20));
  h->entries = (void *)ar->cur;
  FUN_00564100((void *)ar->cur, 0, n * 0x28);
  ar->cur = ALIGN16(ar->cur + n * 0x28);
  h->count = n;
  h->nbuckets = 1;
  while (n >>= 1) {
    h->nbuckets <<= 1;
  }
  ar->cur = ALIGN16(ar->cur);
  h->buckets = (unsigned int *)ar->cur;
  FUN_00564100((void *)ar->cur, 0, h->nbuckets * 4);
  ar->cur = ALIGN16(ar->cur + h->nbuckets * 4);
  for (i = 0; i < h->nbuckets; i++) {
    h->buckets[i] = 0;
  }
  return h;
}
