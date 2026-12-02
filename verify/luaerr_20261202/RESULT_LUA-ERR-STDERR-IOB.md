Met, two fixes: (1) stdio route: on the object build the DDK Lua library's fprintf(stderr) reaches a UCRT stream and logs the text (was an AV in _lock_file on libucrt's 0x38-byte _iob); (2) B16 guard: StandaloneThunks_Install refuses a thunk inside the exe's own sections (below the B17 pad), one line each, a STOP line on the top-down knob path. The COURSE.LUA error it exposed on ec596257e, ``malformed number; last token read: `0.7' at line 75``, was the B16 thunk at 0x0042b8b0 overwriting libucrt's `__acrt_lconv_static_decimal`; with the guard the same layout parses COURSE.LUA (section 5). All arms here are stop reports, not scores (rule 29).

# RESULT LUA-ERR-STDERR-IOB (run 61, G1, top-down tool/CRT row; scope extended by L0 with the B16 guard)

Branch `orch/LUA-ERR-STDERR-IOB` on orch/integration 489af4f9e. Worktree `.worktrees\LUA-ERR-STDERR-IOB` (C:), arm root
`D:\MashedWT\LUA-ERR-STDERR-IOB_root` (private copy of original\ + mashed_image.bin), raw data
`D:\MashedWT\LUA-ERR-STDERR-IOB_data` (hashes `RAW_SHA256.txt`).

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

The fix (L0 added it to this row): section 5. Any other fixed-RVA write below the pad start has the same exposure
(UNCERTAIN_REGISTER, row LUA-ERR-STDERR-IOB).

## 4. (read-phase checks, ec596257e scratch builds)

| check | result |
|---|---|
| lua stdio lib transform, offline | 19 members, renamed `lstate.obj:_fprintf->_ddklua_fprintf` |
| object build of ec596257e + route (scratch `.worktrees\LUA-ERR-READ`, removed) | Build OK, ddkobj IDENTICAL 2555/2683 DIFFERENT 90 (= ddk_3) |
| arm RO_RFWA-l1 (read_1) | error text read, stop 0x004A332B, OT_TIMER self-test PASS 0/4195; stop report |
| arm RO_RFWA-l2 (read_2) | COURSE.LUA parses, stop 0x00412130; stop report |
| str2d offline probe | C locale: 1, user locale: 0 |

The shim's locale logging used for read_2 was dropped (02ed75129): it linked UCRT setlocale / localeconv, which moved the pad
and hid the overwrite.

## 5. B16 guard (`mashedmod/src/mashed_re/Compat/StandaloneRvaThunks.cpp`, commit 6adcdb506)

`StandaloneThunks_Install(rva, target)` first tests `[rva, rva+5)` against the exe image (`GetModuleHandleW(nullptr)`,
`SizeOfImage`) and `g_b17_low_arena_pad` (exe_main.cpp:296): inside the image and not wholly inside the pad = refused,
returns false, one `mashed_re.log` line `[B16] thunk 0x... -> ... refused: inside the exe's own sections (B17 pad starts ...)`,
prefixed `[ORIG_TOP]` and ending `; STOP: a call of this RVA would run exe data (fail-closed)` when MASHED_ORIG_TOP=1.
`StandaloneThunks_RefusedCount()` counts them. No section moved; exe_main.cpp unchanged (its B16 line already prints
`thunks=N/6` and the per-thunk flags).

Evidence (`arm_extracts_guard.txt`):

| bar | arm / build | result |
|---|---|---|
| (a) ddk_3 layout repro | `repro_g.exe` = ec596257e + route + guard, object build in `.worktrees\LUA-ERR-READ2` (pad 0x0042C240, 0x0042b8b0 = `___acrt_lconv_static_decimal`, ddkobj IDENTICAL 2555/2683 DIFFERENT 90 = ddk_3), arm RO_RFWA-g1 (RFWA, trap 1, ROAUDINIT knobs) | lines 291-292: `[ORIG_TOP] [B16] thunk 0x0042B8B0 ... refused ... STOP` and `0x0042B8C0` the same; B16 `thunks=4/6 (b8b0=0 b8c0=0 ...)`; COURSE.LUA parses (no `[ddklua]` line); the load runs to the stop 0x00412130 (caller 0x00412190), as the read_2 control. Stop report |
| (b) default exe unchanged | `row_vs.exe` = default VS2022 build of 6adcdb506, `knob_boot.py def_vs1` (no knobs, 45 s) | pad 0x00429FA0, `thunks=6/6`, no `refused` line, `B17-SUMMARY reached-main-loop chrome=YES thunks=6/6` |
| (c) both builds | `MASHED_NO_DEPLOY=1 MASHED_DDKOBJ=1 mashedmoduild.bat` on 6adcdb506 | Build OK (exe, object build, asi) |
| (c) ddkobj check | same build | IDENTICAL 2572/2716, DIFFERENT 91, not-in-map 53: the DIFFERENT list equals the 489af4f9e head's (run61_drain1.log line 131): no newly DIFFERENT unit |
| (c) trap-1 knob boot | `row_ddk.exe`, arm RO_RFWA-k1 (RFWA, trap 1, ROAUDINIT knobs) | 0 refused, `thunks=6/6`; self-tests PASS: portstate 0/8, OT_CODEPTR 0/393, code-trap 0/6, REPLAY init 0/76, OT_AUDIOINIT 0/12, RWC_CORE 0/11 x2, OT_TIMER 0/4195; stop 0x00538D60 (caller 0x00538c80), the head's known stop. Stop report |
| (c) binder selftest | `porttop_bind.py selftest --applied` | PASS, 0 FAIL lines (`binder_selftest_applied.txt`) |
| merge bar: clean-archive build | `publish_dry_build.py 31c26c545` = the build half of publish.sh (git archive with archive_paths.txt, MASHED_MATCH_MAIN, MASHED_NO_DEPLOY=1, build.bat), no stage, no deploy (publish.sh has no dry mode and deploying is shipping) | Build OK, mashed_re.exe present (`publish_dry.log`) |

Latent same-class hits on the 489af4f9e object build (`b16_targets_489af4f9e.txt`): the pad starts at 0x0042A200 (default
exe 0x00429FA0); all six B16 targets (0x0042b8b0, 0x0042b8c0, 0x0042d5a0, 0x00472c60, 0x00472f40, 0x004730b0) are in the pad:
0 hits. The margin to 0x0042b8b0 is 0x16B0 bytes; the ec596257e stack crossed it.

## 6. Not done / open

- G-CTRL / B / 12 captures: not run (top-down row rule). The default exe's code changed (the guard), so the train's default
  gates decide; the guard refuses nothing on the default layout (bar b).
- `ldo.obj` legacy `__iob` and other fixed-RVA writes below the pad: UNCERTAIN_REGISTER, two rows LUA-ERR-STDERR-IOB.
- Frida: not used. frida-<hash> folders: 17 before, 2 new after (14:58:15 and 14:59:14, the 538D60 worker's lock window,
  not this row's arms); none deleted.
- Scratch worktree `.worktrees\LUA-ERR-READ2` (ec596257e + uncommitted fixes) to be removed with diag.py wt-remove.
