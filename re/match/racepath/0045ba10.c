// FLAGS: /O2 /GS /Ob1
/* RACE-TICK-SRC-0045BA10 (run 61): 0x0045ba10 (140 B) from the listing 0x0045ba10..0x0045ba9b (odis.py). The record arrives in
   ESI: the caller 0x0045be90 calls it with no stack argument while its loop pointer (0x0088fbe0 + 0xb4*k, 0x0045beb2..0x0045bec8)
   is in ESI, and the byte-identical re/match/s10/0045be90.c declares it `void FUN_0045ba10(void)`. So this body takes ESI with one
   inline `mov` and is never C4 (a C frame around an __asm read, CLAUDE.md "match" route); it runs only as a PROVISIONAL body.
   Listing, in order:
     0x0045ba12  edi = [esi+0xb0]                 (kept across the clear)
     0x0045ba18  call 0x004b6520(esi, 0xb4)       (cdecl, add esp,8 at 0x0045ba6b)
     0x0045ba23  ebx = [esi+0xc]                  (read after the clear)
     0x0045ba2d..0x0045ba65  dword 0 to +0x10 +0x08 +0x04 +0x24 +0x20 +0x18 +0x38 +0x34 +0x30 +0x50 +0x48 +0x44 +0x64 +0x60
                 +0x58 +0x78 +0x74 +0x70
     0x0045ba68  eax = [esi+0x4c]                 (read after the clear and the zero stores)
     0x0045ba6e  ebx |= 0x20003; 0x0045ba70 [esi+0xb0] = edi; 0x0045ba76 eax |= 0x20003; 0x0045ba79 [esi+0xc] = ebx
     0x0045ba7c..0x0045ba8a  dword 0x3f800000 to +0x28 +0x14 +0x00 +0x68 +0x54 +0x40
     0x0045ba8d  [esi+0x4c] = eax;  0x0045ba90  [esi+0x8c] = 0x3e000000
   Floats are stored as their dword patterns, as the listing does (mov, no x87). */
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
void FUN_004b6520(void *p0, int p1);
#define D45BA10(p, off) (*(uint *)((uchar *)(p) + (off)))
// MATCH: 0x0045ba10 FUN_0045ba10
void FUN_0045ba10(void)
{
  uchar *p;
  uint keep;
  uint f0;
  uint f1;

  __asm mov p, esi
  keep = D45BA10(p, 0xb0);
  FUN_004b6520(p, 0xb4);
  f0 = D45BA10(p, 0xc);
  D45BA10(p, 0x10) = 0;
  D45BA10(p, 0x08) = 0;
  D45BA10(p, 0x04) = 0;
  D45BA10(p, 0x24) = 0;
  D45BA10(p, 0x20) = 0;
  D45BA10(p, 0x18) = 0;
  D45BA10(p, 0x38) = 0;
  D45BA10(p, 0x34) = 0;
  D45BA10(p, 0x30) = 0;
  D45BA10(p, 0x50) = 0;
  D45BA10(p, 0x48) = 0;
  D45BA10(p, 0x44) = 0;
  D45BA10(p, 0x64) = 0;
  D45BA10(p, 0x60) = 0;
  D45BA10(p, 0x58) = 0;
  D45BA10(p, 0x78) = 0;
  D45BA10(p, 0x74) = 0;
  D45BA10(p, 0x70) = 0;
  f1 = D45BA10(p, 0x4c);
  D45BA10(p, 0xb0) = keep;
  D45BA10(p, 0x0c) = f0 | 0x20003;
  D45BA10(p, 0x28) = 0x3f800000;
  D45BA10(p, 0x14) = 0x3f800000;
  D45BA10(p, 0x00) = 0x3f800000;
  D45BA10(p, 0x68) = 0x3f800000;
  D45BA10(p, 0x54) = 0x3f800000;
  D45BA10(p, 0x40) = 0x3f800000;
  D45BA10(p, 0x4c) = f1 | 0x20003;
  D45BA10(p, 0x8c) = 0x3e000000;
}
