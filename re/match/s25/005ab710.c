// FLAGS: /O2 /Ob1 /G5
// TOOLCHAIN rw9044
/* MATCH-S25 h3 0x005ab710: 44.9% raised to 100% byte-identical (RACE-TICK-SRC-005AB710, run 63, rw9044 /O2 /Ob1 /G5). Levers: param_3 copied to a local (st) at entry, so the default call keeps param_3 in ecx and the loop keeps st in ebx; switch (param_4) with the state-5 test written as if (state == 5) { state = 3; break; } before the callback (puts the wait block on the case-5 fall-through); the four 0x007dd608..614 stores in the original order; (x / 0x800 * 0x800) for the 2 KB alignment (shr/shl, the & form folds to and); piVar4[3] += before uVar3 +=; the 0x007dd624 list node read into its own local q and both q and piVar4 assigned in each arm of the 0x007dd608 test (the original keeps the node in eax and piVar4 in esi). */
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
typedef void (*S25_cb5)(undefined4, int, int, int, undefined4);
__declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void * hHandle, unsigned long dwMilliseconds);
__declspec(dllimport) int __stdcall ReleaseSemaphore(void * hSemaphore, long lReleaseCount, long * lpPreviousCount);
MGLOBAL(void *, DAT_007dd618, 0x007dd618);
MGLOBAL(int, DAT_007dd614, 0x007dd614);
MGLOBAL(int *, DAT_007dd608, 0x007dd608);
MGLOBAL(undefined4, DAT_007dd60c, 0x007dd60c);
MGLOBAL(uint, DAT_007dd610, 0x007dd610);
MGLOBAL(void *, DAT_007dd620, 0x007dd620);
MGLOBAL(int *, DAT_007dd624, 0x007dd624);
MGLOBAL(int *, DAT_007dd62c, 0x007dd62c);
MGLOBAL(void *, DAT_007dd61c, 0x007dd61c);
MGLOBAL(undefined1, DAT_007dce08, 0x007dce08);
void FUN_00550950(int p0, int p1, uint p2, int p3);
void FUN_005509b0(int p0, uint p1, int p2);
uint FUN_00550bc0(int p0);
int FUN_005ab980(int * p0);
// MATCH: 0x005ab710 FUN_005ab710
void FUN_005ab710(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int *piVar4;
  uint uVar5;
  int st;
  int *q;
  piVar4 = (int *)(param_5 + 4);
  st = param_3;
  switch (param_4) {
  case 1:
  case 5:
    break;
  case 2:
    piVar4[9] = param_2;
  default:
    if (piVar4[2] == 5) {
      piVar4[2] = 3;
      break;
    }
    (*(S25_cb5)piVar4[0xd])(param_1,param_2,param_3,param_4,piVar4[0xe]);
    return;
  }
  WaitForSingleObject(DAT_007dd618,0xffffffff);
  do {
    if (piVar4[2] == 4) {
      piVar4[2] = 3;
      if ((st != 4) && (param_2 == piVar4[0xb])) {
        if ((undefined1 *)piVar4[0xc] == &DAT_007dce08) {
          DAT_007dd614 = param_2;
          DAT_007dd608 = piVar4;
          DAT_007dd60c = param_1;
          DAT_007dd610 = piVar4[10];
        }
        else {
          piVar4[6] = piVar4[6] + param_2;
          piVar4[3] = piVar4[3] + param_2;
          piVar4[5] = piVar4[5] - param_2;
        }
        goto LAB_005ab7d2;
      }
    }
    else {
LAB_005ab7d2:
      uVar3 = piVar4[3];
      uVar5 = ((uint)(uVar3) / 0x800 * 0x800);
      if ((DAT_007dd608 == piVar4) && (DAT_007dd610 == uVar5)) {
        iVar1 = FUN_005ab980(piVar4);
        piVar4[3] = piVar4[3] + iVar1;
        uVar3 = uVar3 + iVar1;
        uVar5 = ((uint)(uVar3) / 0x800 * 0x800);
        st = 2;
      }
      if (piVar4[5] != 0) {
        if ((((piVar4[6] & 3U) == 0) && (uVar3 == uVar5)) && ((uint)piVar4[5] >= 0x800)) {
          uVar3 = ((uint)(piVar4[5]) / 0x800 * 0x800);
          piVar4[0xc] = piVar4[6];
          if (piVar4 == DAT_007dd608) {
            DAT_007dd608 = (int *)0x0;
            DAT_007dd60c = 0;
          }
        }
        else {
          DAT_007dd608 = (int *)0x0;
          DAT_007dd60c = 0;
          DAT_007dd610 = 0xffffffff;
          uVar3 = 0x800;
          piVar4[0xc] = (int)&DAT_007dce08;
        }
        uVar2 = FUN_00550bc0(piVar4[7]);
        if (uVar2 == uVar5) {
          piVar4[2] = 4;
          piVar4[10] = uVar5;
          piVar4[0xb] = uVar3;
          FUN_00550950(piVar4[0xc],1,uVar3,piVar4[7]);
        }
        else {
          piVar4[2] = 5;
          FUN_005509b0(piVar4[7],uVar5,0);
        }
        break;
      }
    }
    piVar4[2] = 1;
    (*(S25_cb5)piVar4[0xd])(piVar4[7],piVar4[4],st,param_4,piVar4[0xe]);
    piVar4 = (int *)0x0;
    WaitForSingleObject(DAT_007dd620,0xffffffff);
    q = DAT_007dd624;
    if (q != (int *)&DAT_007dd624) {
      piVar4 = DAT_007dd608;
      if ((piVar4 != (int *)0x0) && (*piVar4 != 0)) {
        q = piVar4;
      }
      else {
        piVar4 = q;
      }
      *(int *)q[1] = *q;
      *(int *)(*q + 4) = q[1];
      *q = 0;
      piVar4[2] = 3;
    }
    else {
      ReleaseSemaphore(DAT_007dd61c,1,(long *)0);
    }
    ReleaseSemaphore(DAT_007dd620,1,(long *)0);
    DAT_007dd62c = piVar4;
  } while (piVar4 != (int *)0x0);
  ReleaseSemaphore(DAT_007dd618,1,(long *)0);
  return;
}
