/* LUA-ERR-STDERR-IOB (run 61): stdio route for the XP DDK Lua library on the object build. OBJECT BUILD ONLY: compiled and
** linked by re/tools/ddkobj/ddkobj.py (do_link, lua_stdio_lib); not in exe_sources.rsp, so mashed_re.exe never contains it.
**
** Fault it removes. lua_4_0_ddk.lib lstate.obj errormessage (deps/lua-4.0/src/lstate.c:36) does fprintf(stderr, ...). The DDK
** headers spell stderr `(&_iob[2])` with the legacy 0x20-byte FILE, so the call passes `__iob + 0x40`. In the object build
** `__iob` resolves to libucrt _file.obj, whose entries are __crt_stdio_stream_data (0x38 bytes: the 0x20 FILE part plus a
** CRITICAL_SECTION), so `__iob + 0x40` lies inside entry 1 and UCRT _lock_file faults on it: every Lua error became an AV.
**
** Route. ddkobj.py renames lstate.obj's external `_fprintf` to `_ddklua_fprintf` in a link-time copy of the library (the code
** bytes are unchanged, only the symbol the call relocation names). This function maps a legacy stream `__iob + 0x20*k`
** (k = 0..2) to the UCRT stream __acrt_iob_func(k), passes any other FILE* through, and writes the text of stdout / stderr
** writes to mashed_re.log (a /SUBSYSTEM:WINDOWS exe has no stderr handle) and OutputDebugString. */
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>

int __cdecl ddklua_fprintf(void* stream, const char* fmt, ...)
{
    char buf[2048];
    va_list ap;
    int n, idx = -1;
    FILE* f = (FILE*)stream;
    const char* base = (const char*)__acrt_iob_func(0);   /* == &_iob[0]._public_file (libucrt _file.obj) */
    const ptrdiff_t off = (const char*)stream - base;

    va_start(ap, fmt);
    n = _vsnprintf(buf, sizeof(buf) - 1, fmt, ap);
    va_end(ap);
    buf[sizeof(buf) - 1] = '\0';
    if (n < 0) n = (int)strlen(buf);

    if (off >= 0 && off < 3 * 0x20 && (off % 0x20) == 0) {
        idx = (int)(off / 0x20);
        f = __acrt_iob_func((unsigned)idx);
    }
    if (idx == 1 || idx == 2) {
        FILE* lf = fopen("mashed_re.log", "a");
        if (lf) {
            fprintf(lf, "[ddklua] %s: %s%s", idx == 2 ? "stderr" : "stdout", buf,
                    (n > 0 && buf[n - 1] == '\n') ? "" : "\n");
            {   /* the CRT state the DDK Lua lexer depends on (luaO_str2d: strtod + the legacy isspace data) */
                const char* lc = setlocale(LC_ALL, NULL);
                const struct lconv* cv = localeconv();
                fprintf(lf, "[ddklua] crt: LC_ALL \"%s\" decimal_point \"%s\" __mb_cur_max %d _pctype %p "
                        "strtod(\"0.7\") %.17g threadlocale %d\n", lc ? lc : "(null)", cv ? cv->decimal_point : "(null)",
                        ___mb_cur_max_func(), (const void*)__pctype_func(), strtod("0.7", NULL), _configthreadlocale(0));
            }
            if (getenv("MASHED_DDKLUA_DIAG")) {   /* harness only: the format's first vararg and the stack's code words */
                const unsigned* sp = (const unsigned*)&fmt;
                const unsigned char* a1 = (const unsigned char*)sp[1];
                const HMODULE me = GetModuleHandleA(NULL);
                const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)((const char*)me + ((const IMAGE_DOS_HEADER*)me)->e_lfanew);
                const unsigned lo = (unsigned)me, hi = lo + nt->OptionalHeader.SizeOfImage;
                int k;
                fprintf(lf, "[ddklua] diag: image 0x%08X..0x%08X fmt %p arg1 %p", lo, hi, (const void*)fmt, (const void*)a1);
                if (!IsBadReadPtr(a1 - 32, 64)) {
                    fprintf(lf, " bytes[-32..+32]:");
                    for (k = -32; k < 32; ++k) fprintf(lf, "%s%02X", k == 0 ? " |" : " ", a1[k]);
                }
                fprintf(lf, "\n[ddklua] diag: stack words in image (offset from &fmt: value):");
                for (k = 0; k < 256; ++k) {
                    if (IsBadReadPtr(sp + k, 4)) break;
                    if (sp[k] >= lo && sp[k] < hi) fprintf(lf, " +%03X:%08X", k * 4, sp[k]);
                }
                fprintf(lf, "\n");
            }
            fclose(lf);
        }
        OutputDebugStringA(buf);
    }
    fputs(buf, f);
    return n;
}
