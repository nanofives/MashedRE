// FLAGS: /O2 /Ob1 /G5
/* RACE-LOAD-WALLS-PHYS-CRT 2026-12-01: rewritten from the disassembly (0x00574920..0x0057497d): __try around an inline-asm CPUID. The raw body below called a Ghidra pseudo-intrinsic cpuid_basic_info (no such function). A body that is only inline __asm inside a C frame is not C4 by match (re/CONFIDENCE.md, SimGolf G26). */
/* MATCH-RWL06 h3 0x00574920: best 12.5% (regs 25.0%, ops 37.5%), class (c). C++ EH frame plus inline cpuid; needs __asm/try which the brief forbids; cpuid_basic_info stands in for the asm. */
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
// MATCH: 0x00574920 FUN_00574920
int FUN_00574920(char *vendor)
{
  __try {                                                 /* SEH frame: scope table 0x005e5948, handler 0x004ac660 */
    __asm {                                               /* 0x0057494d..0x0057495e: CPUID leaf 0 vendor string */
      mov eax, 0
      push ebx
      cpuid
      mov eax, vendor
      mov [eax], ebx
      pop ebx
      mov [eax + 4], edx
      mov [eax + 8], ecx
    }
  } __except (1) {
    return 0;
  }
  return 1;
}
