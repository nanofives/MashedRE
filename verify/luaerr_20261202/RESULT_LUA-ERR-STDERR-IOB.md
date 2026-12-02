# RESULT LUA-ERR-STDERR-IOB (run 61, G1, top-down tool/CRT row)

Error text read. The COURSE.LUA error of the stack's object build is `error: malformed number;` /
``  last token read: `0.7' at line 75 in string "?"``. Cause: the B16 standalone RVA thunk at 0x0042b8b0
(`exe_main.cpp:10533`, `StandaloneThunks_Install`, `Compat/StandaloneRvaThunks.cpp:52`) writes `E9 rel32` over UCRT's
`__acrt_lconv_static_decimal` (the "." decimal point), because on the object build the exe's own sections now reach past
0x0042b8b0 (B17 pad start 0x0042C240 on ddk_3; 0x0042AFE0 on the default exe). Not a Lua or COURSE.LUA bug, not U-9677.
No scored arm: both arms here are stop reports (rule 29).

## 1. The stdio fault and the route (this row's fix)

- DDK `lstate.obj` errormessage (`mashedmod/deps/lua-4.0/src/lstate.c:36`) does `fprintf(stderr, ...)`; the DDK headers
  spell stderr `(&_iob[2])` with the legacy 0x20-byte FILE, so it passes `__iob + 0x40`. In the object build `__iob` is
  libucrt `_file.obj` (read_1.map), an array of 0x38-byte `__crt_stdio_stream_data`, so `__iob + 0x40` is inside entry 1 and
  UCRT `_lock_file` faults on it. Every Lua error was an AV (exit 0xC0000005 on ddk_3, arms RO_RFWA-t3 / t3b).
- Fix (object build only; mashed_re.exe unchanged): `re/tools/ddkobj/ddkobj.py` `lua_stdio_lib()` links a copy of
  `lua_4_0_ddk.lib` in which every member's external `_fprintf` is renamed `_ddklua_fprintf` (only `lstate.obj` has one;
  no code byte changes, the call's relocation names a new symbol), defined by `mashedmod/src/mashed_re/Match/PortTop_DdkLuaStdio.c`:
  it maps `__iob + 0x20*k` (k = 0..2) to `__acrt_iob_func(k)`, passes any other FILE* through, and writes stdout / stderr text
  to `mashed_re.log` with the CRT locale state the Lua lexer depends on. `MASHED_DDKLUA_DIAG=1` adds the first vararg's
  bytes and the stack's image words (harness only).
- Still on the legacy `__iob`: `ldo.obj` (lua_dofile with a NULL file name: `stdin` / `freopen`). The game path does not
  reach it on this arm; not routed. [UNCERTAIN] whether any game Lua call passes a NULL file name; test: grep the arm logs
  for a `[ddklua]` line or an AV in `lua_dofile`.

## 2. Reading the error (stack build, scratch worktree)

The 538D60 worktree was rebuilding during this row (its build dir moved to 0cffd5736 mid-read), so the read used a
detached scratch worktree `.worktrees\LUA-ERR-READ` at ec596257e with this branch's fix applied uncommitted, built with
`MASHED_NO_DEPLOY=1 MASHED_DDKOBJ=1 mashedmod\build.bat` (Build OK). ddkobj check: IDENTICAL 2555/2683, DIFFERENT 90,
not-in-map 38, the same numbers as ddk_3 (`ddkobj_summary_read1.json`). Exe `read_1.exe`.

Arm RO_RFWA-l1 (`run_arms.py RO_RFWA-l1`, stack RFWA = ROLOADRWCA + RACEFRAME + RENDERFRAME, `MASHED_CODE_TRAP=1`,
`MASHED_OT_AUDIOINIT` / `_AUDIOTHREAD_STANDIN` / `_AUDIOTICK` on, private root `D:\MashedWT\LUA-ERR-STDERR-IOB_root`,
test-slot outside, mashed_lock inside): no AV; log lines 509-512 (`arm_extracts.txt`):

```
[ORIG_TOP] cfglog: Searching piz for COURSE.LUA
[ddklua] stderr: error: malformed number;
  last token read: `0.7' at line 75 in string "?"
```

then `Unable to find .txd / .bsp in piz` and the race-load stop at 0x004A332B (callers 0x00478200 0x00490e50). Stop
report, not a score.

## 3. Cause

1. Lua 4.0 `luaO_str2d` (`lobject.c:68`, DDK disassembly in this RESULT's session: `call _strtod`, then the legacy
   `isspace` on `___mb_cur_max` / `__pctype`) returns 0 for "0.7" when the CRT decimal point is not ".".
   Offline probe (`str2d_probe.c`, `str2d_probe_out.txt`): the same DDK objects linked against the same libucrt give
   `luaO_str2d("0.7") = 1` in the C locale and `= 0` under `Spanish_Spain.1252` (where "0,7" parses). The exe calls no
   `setlocale` (read_1.map: no `_setlocale`; no source hit).
2. B17 region map of the arm (`arm_extracts.txt`): `B17-GRAN .text getters (0x0042b8b0/c0, credits 0x0042d5a0)` and
   `Milestone B16: standalone RVA thunks ... thunks=6/6 (b8b0=1 b8c0=1 ...)`. `StandaloneThunks_Install(0x0042b8b0, ...)`
   and `(0x0042b8c0, ...)` (`exe_main.cpp:10533-10534`) write `E9 rel32` at those addresses.
3. `map_0042b8b0.txt`: on read_1 and on ddk_3 (and ddk_4) 0x0042b8b0 = `___acrt_lconv_static_decimal`, 0x0042b8b4 =
   `___acrt_lconv_static_W_decimal`, 0x0042b8b8 = `___acrt_initial_multibyte_data` (libucrt), and `_g_b17_low_arena_pad`
   starts at 0x0042C240. On the default exe the pad starts at 0x0042AFE0, so the thunks land in the zero pad, as
   `exe_main.cpp:293-295` intends. The object build's sections grew past 0x0042b8c5 (the brief's ".rdata/.data +0x1000",
   pad 0x0042B240 -> 0x0042C240), so the thunks overwrite the exe's own UCRT data: the decimal point becomes 0xE9.
4. Control: read_2.exe (same tree, the shim grown by the locale logging, which also links UCRT `localeconv`/`setlocale`)
   moves the pad to 0x00433260 and 0x0042b8b0 onto a qhull string literal (`$SG16735`, qhull io.obj). Arm RO_RFWA-l2:
   COURSE.LUA parses (no `[ddklua]` line) and the load runs on to the next stop, 0x00412130 (caller 0x00412190). The thunks
   still corrupt exe data there (a qhull format string); it is harmless by layout only.
5. U-9677 (cross-process piz collision) is ruled out: both arm roots (`D:\MashedWT\RACE-TICK-SRC-00538D60_root`,
   `D:\MashedWT\LUA-ERR-STDERR-IOB_root`) are private copies, no junction (`dir /AL`), TOASTART 206 MB each; the error is a
   lexer error on readable text, not a NULL handle.

Fix direction (not this row: exe_main.cpp / StandaloneRvaThunks.cpp, for the lead): refuse a thunk whose 5 bytes lie below
`g_b17_low_arena_pad` (inside the exe's own sections), and skip or relocate the B16 installs on the top-down path, or keep the
object build's sections below 0x0042b8b0. Any other fixed-RVA write below the pad start has the same exposure.

## 4. Checks run

| check | result |
|---|---|
| lua stdio lib transform, offline (`relink_stack.py` path) | 19 members, renamed `lstate.obj:_fprintf->_ddklua_fprintf` |
| object build of ec596257e + fix (scratch) | Build OK, link rc 0, ddkobj IDENTICAL 2555/2683 DIFFERENT 90 (= ddk_3) |
| arm RO_RFWA-l1 (read_1) | error text read, stop 0x004A332B, OT_TIMER self-test PASS 0/4195; stop report |
| arm RO_RFWA-l2 (read_2) | COURSE.LUA parses, stop 0x00412130; stop report |
| str2d offline probe | C: 1, user locale: 0 |

Not yet run on this branch (rebased on 489af4f9e): both builds, ddkobj check, knob boot, self-test, binder selftest
--applied. Raw: `RAW_SHA256.txt` (exes, arm logs under `D:\MashedWT\LUA-ERR-STDERR-IOB_data`). Frida: not used
(17 frida-<hash> folders before, none created by this row).
