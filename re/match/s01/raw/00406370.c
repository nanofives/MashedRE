// FLAGS: /O2 /GS /Ob1
// TOOLCHAIN ddk
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10; typedef int code();
typedef unsigned char bool; typedef unsigned int WPARAM; typedef long LPARAM; typedef long LRESULT; typedef void *HWND;
typedef void *HINSTANCE; typedef void *HMODULE; typedef void *HANDLE; typedef int BOOL; typedef unsigned int UINT;
typedef unsigned long DWORD; typedef char *LPSTR; typedef const char *LPCSTR; typedef void *LPVOID; typedef unsigned short WORD;
typedef unsigned char BYTE; typedef long LONG; typedef void *HDC; typedef void *HMENU; typedef void *HICON;
typedef unsigned short wchar_t; typedef wchar_t *LPWSTR; typedef const wchar_t *LPCWSTR; typedef int INT_PTR;
typedef unsigned int UINT_PTR; typedef long LONG_PTR; typedef unsigned long ULONG_PTR; typedef long HRESULT;
typedef long double unkbyte10; typedef unsigned int uintptr_t; typedef unsigned int size_t;
#define true 1
#define false 0
#define CONCAT11(a,b) ((ushort)(((uint)(uchar)(a)<<8)|(uchar)(b)))
#define CONCAT12(a,b) ((uint)(((uint)(uchar)(a)<<16)|(ushort)(b)))
#define CONCAT13(a,b) ((uint)(((uint)(uchar)(a)<<24)|((uint)(b)&0xffffff)))
#define CONCAT21(a,b) ((uint)(((uint)(ushort)(a)<<8)|(uchar)(b)))
#define CONCAT22(a,b) ((uint)(((uint)(ushort)(a)<<16)|(ushort)(b)))
#define CONCAT31(a,b) ((uint)(((uint)(a)<<8)|(uchar)(b)))
#define CONCAT44(a,b) ((ulonglong)(((ulonglong)(uint)(a)<<32)|(uint)(b)))
#define SUB41(a,n) ((uchar)((uint)(a)>>((n)*8)))
#define SUB42(a,n) ((ushort)((uint)(a)>>((n)*8)))
#define SUB81(a,n) ((uchar)((ulonglong)(a)>>((n)*8)))
#define SUB84(a,n) ((uint)((ulonglong)(a)>>((n)*8)))
#define ZEXT14(a) ((uint)(uchar)(a))
#define ZEXT24(a) ((uint)(ushort)(a))
#define ZEXT48(a) ((ulonglong)(uint)(a))
#define SEXT14(a) ((int)(signed char)(a))
#define SEXT24(a) ((int)(short)(a))
#define SEXT48(a) ((longlong)(int)(a))

#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a49c (*(undefined4 *)0x0063a49cu)
#else
extern undefined4 DAT_0063a49c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a498 (*(undefined4 *)0x0063a498u)
#else
extern undefined4 DAT_0063a498;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a494 (*(undefined4 *)0x0063a494u)
#else
extern undefined4 DAT_0063a494;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4bc (*(undefined4 *)0x0063a4bcu)
#else
extern undefined4 DAT_0063a4bc;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4b8 (*(undefined4 *)0x0063a4b8u)
#else
extern undefined4 DAT_0063a4b8;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4b4 (*(undefined1 *)0x0063a4b4u)
#else
extern undefined1 DAT_0063a4b4;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4dc (*(undefined1 *)0x0063a4dcu)
#else
extern undefined1 DAT_0063a4dc;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4d8 (*(undefined1 *)0x0063a4d8u)
#else
extern undefined1 DAT_0063a4d8;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4d4 (*(undefined1 *)0x0063a4d4u)
#else
extern undefined1 DAT_0063a4d4;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4fc (*(undefined1 *)0x0063a4fcu)
#else
extern undefined1 DAT_0063a4fc;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4f8 (*(undefined1 *)0x0063a4f8u)
#else
extern undefined1 DAT_0063a4f8;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a4f4 (*(undefined1 *)0x0063a4f4u)
#else
extern undefined1 DAT_0063a4f4;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a51c (*(undefined1 *)0x0063a51cu)
#else
extern undefined1 DAT_0063a51c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a518 (*(undefined1 *)0x0063a518u)
#else
extern undefined1 DAT_0063a518;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a514 (*(undefined1 *)0x0063a514u)
#else
extern undefined1 DAT_0063a514;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a53c (*(undefined1 *)0x0063a53cu)
#else
extern undefined1 DAT_0063a53c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a538 (*(undefined1 *)0x0063a538u)
#else
extern undefined1 DAT_0063a538;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a534 (*(undefined1 *)0x0063a534u)
#else
extern undefined1 DAT_0063a534;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a55c (*(undefined1 *)0x0063a55cu)
#else
extern undefined1 DAT_0063a55c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a558 (*(undefined1 *)0x0063a558u)
#else
extern undefined1 DAT_0063a558;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a554 (*(undefined1 *)0x0063a554u)
#else
extern undefined1 DAT_0063a554;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a57c (*(undefined1 *)0x0063a57cu)
#else
extern undefined1 DAT_0063a57c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a578 (*(undefined1 *)0x0063a578u)
#else
extern undefined1 DAT_0063a578;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a574 (*(undefined1 *)0x0063a574u)
#else
extern undefined1 DAT_0063a574;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a59c (*(undefined1 *)0x0063a59cu)
#else
extern undefined1 DAT_0063a59c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a598 (*(undefined1 *)0x0063a598u)
#else
extern undefined1 DAT_0063a598;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a594 (*(undefined1 *)0x0063a594u)
#else
extern undefined1 DAT_0063a594;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a5bc (*(undefined1 *)0x0063a5bcu)
#else
extern undefined1 DAT_0063a5bc;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a5b8 (*(undefined1 *)0x0063a5b8u)
#else
extern undefined1 DAT_0063a5b8;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define DAT_0063a5b4 (*(undefined1 *)0x0063a5b4u)
#else
extern undefined1 DAT_0063a5b4;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a4b4 (*(int *)0x0063a4b4u)
#else
extern int _DAT_0063a4b4;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a4dc (*(int *)0x0063a4dcu)
#else
extern int _DAT_0063a4dc;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a4d8 (*(int *)0x0063a4d8u)
#else
extern int _DAT_0063a4d8;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a4d4 (*(int *)0x0063a4d4u)
#else
extern int _DAT_0063a4d4;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a4fc (*(int *)0x0063a4fcu)
#else
extern int _DAT_0063a4fc;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a4f8 (*(int *)0x0063a4f8u)
#else
extern int _DAT_0063a4f8;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a4f4 (*(int *)0x0063a4f4u)
#else
extern int _DAT_0063a4f4;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a51c (*(int *)0x0063a51cu)
#else
extern int _DAT_0063a51c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a518 (*(int *)0x0063a518u)
#else
extern int _DAT_0063a518;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a514 (*(int *)0x0063a514u)
#else
extern int _DAT_0063a514;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a53c (*(int *)0x0063a53cu)
#else
extern int _DAT_0063a53c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a538 (*(int *)0x0063a538u)
#else
extern int _DAT_0063a538;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a534 (*(int *)0x0063a534u)
#else
extern int _DAT_0063a534;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a55c (*(int *)0x0063a55cu)
#else
extern int _DAT_0063a55c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a558 (*(int *)0x0063a558u)
#else
extern int _DAT_0063a558;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a554 (*(int *)0x0063a554u)
#else
extern int _DAT_0063a554;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a57c (*(int *)0x0063a57cu)
#else
extern int _DAT_0063a57c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a578 (*(int *)0x0063a578u)
#else
extern int _DAT_0063a578;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a574 (*(int *)0x0063a574u)
#else
extern int _DAT_0063a574;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a59c (*(int *)0x0063a59cu)
#else
extern int _DAT_0063a59c;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a598 (*(int *)0x0063a598u)
#else
extern int _DAT_0063a598;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a594 (*(int *)0x0063a594u)
#else
extern int _DAT_0063a594;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a5bc (*(int *)0x0063a5bcu)
#else
extern int _DAT_0063a5bc;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a5b8 (*(int *)0x0063a5b8u)
#else
extern int _DAT_0063a5b8;
#endif
#ifdef MATCH_PORT   /* PORT-OT-RACE: the port reads it at its original address */
#define _DAT_0063a5b4 (*(int *)0x0063a5b4u)
#else
extern int _DAT_0063a5b4;
#endif
// MATCH: 0x00406370 FUN_00406370
/* [C2 2026-06-03] `void FUN_00406370(void)`. Body 0x00406370..0x00406408. Pure zero-init of
   subsystem B (10-slot array at 0x0063a490… */

void FUN_00406370(void)

{
  DAT_0063a49c = 0;
  DAT_0063a498 = 0;
  DAT_0063a494 = 0;
  DAT_0063a4bc = 0;
  DAT_0063a4b8 = 0;
  _DAT_0063a4b4 = 0;
  _DAT_0063a4dc = 0;
  _DAT_0063a4d8 = 0;
  _DAT_0063a4d4 = 0;
  _DAT_0063a4fc = 0;
  _DAT_0063a4f8 = 0;
  _DAT_0063a4f4 = 0;
  _DAT_0063a51c = 0;
  _DAT_0063a518 = 0;
  _DAT_0063a514 = 0;
  _DAT_0063a53c = 0;
  _DAT_0063a538 = 0;
  _DAT_0063a534 = 0;
  _DAT_0063a55c = 0;
  _DAT_0063a558 = 0;
  _DAT_0063a554 = 0;
  _DAT_0063a57c = 0;
  _DAT_0063a578 = 0;
  _DAT_0063a574 = 0;
  _DAT_0063a59c = 0;
  _DAT_0063a598 = 0;
  _DAT_0063a594 = 0;
  _DAT_0063a5bc = 0;
  _DAT_0063a5b8 = 0;
  _DAT_0063a5b4 = 0;
  return;
}

