// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-CRT 2026-12-01: rewritten from the disassembly (0x00574a20..0x00574ab3). The raw body below called a Ghidra pseudo-intrinsic cpuid_Version_info (no such function) and an unresolved strncmp; strncmp is 0x004a3a90, CPUID leaf 1 is inline asm as in the original. */
/* MATCH-RWL06 h1 0x00574a20: 48.1% (regs 48.1%), class c. inline cpuid asm, no intrinsic in DDK. Tried: extern cpuid_Version_info stand-in. cxx:ok. */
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
MGLOBAL(int, DAT_007dc8d4, 0x007dc8d4);
MGLOBALA(char, s_AuthenticAMD_00618438, 13, 0x00618438);
MGLOBALA(char, s_GenuineIntel_00618448, 13, 0x00618448);
int FUN_00574920(char *vendor);                           /* CPUID leaf 0 vendor string, 0 on a fault */
int FUN_005749b0(void);
int FUN_004a3a90(const char *a, const char *b, unsigned int n);   /* strncmp */
// MATCH: 0x00574a20 FUN_00574a20
int FUN_00574a20(void)
{
  unsigned int feat;
  char vendor[12];
  int ok;
  int r;

  ok = 1;
  if (FUN_00574920(vendor) == 0) goto fail;
  if (FUN_004a3a90(vendor, s_GenuineIntel_00618448, 0xc) != 0 &&   /* 0x00618448 */
      FUN_004a3a90(vendor, s_AuthenticAMD_00618438, 0xc) != 0) {   /* 0x00618438 */
    ok = 0;
  }
  feat = 0;
  __asm {                                               /* 0x00574a75..0x00574a84: CPUID leaf 1, EDX bit 25 (SSE) */
    mov eax, 1
    push ebx
    cpuid
    pop ebx
    and edx, 0x2000000
    mov feat, edx
  }
  if (feat == 0) {
    ok = 0;
  }
  r = FUN_005749b0();
  if (r == 0) {
fail:
    DAT_007dc8d4 = 0;
    return 0;
  }
  DAT_007dc8d4 = ok;
  return r;
}
