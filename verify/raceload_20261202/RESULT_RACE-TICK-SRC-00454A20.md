not met, stop moved 0x00454a20 -> 0x0045ba10; race ticks completed 0 (stop report RO_RFWA-u1 on e6b1724cf; the scored arm on the committed head b4eccb751, RO_RFWA-s62, is a stop report at 0x00454a20: race ticks 0, anchor-aligned 0 of 0, full-run IDENTICAL-FOR-N 16 of 300, _rand by the anchor 202).

# RESULT RACE-TICK-SRC-00454A20 (run 61, G1, race-path top-down row, part 1)

Worker claude-opus-5-5 high on claude3 (the RACE-TICK-SRC-00538D60 session). Branch `orch/RACE-TICK-SRC-00454A20` from
orch/integration b4eccb751 (drain 4), worktree `.worktrees\RACE-TICK-SRC-00538D60`, arm root `D:\MashedWT\RACE-TICK-SRC-00538D60_root`
(MASHED.exe b9977dab = ref1, mashed_image.bin 81CC7775...), data `D:\MashedWT\RACE-TICK-SRC-00454A20_data` (census) and
`D:\MashedWT\RACE-TICK-SRC-00538D60_data` (builds, arms). Part 2 (the six +0x38 functions) is row RACE-TICK-SRC-SLOT0038-6.

UNCERTAIN_REGISTER / VERDICTS hits (L-189): none for 0x00454a20, 0x0045be90's table targets or 0x0045ba10.

## 1. Scored arm on the committed head (rule 28/29)

RO_RFWA-s62, object build of b4eccb751 (IDENTICAL 2588/2733, DIFFERENT 93, B17 pad 0x0042E2C0; B16 thunks 3/3, chrome YES;
[B16] MapRange left 15 own-image pages at their section protection, 0 disagree): **own-image data pages executable: no**.
STOP REPORT: code trap "execute original 0x00454A20 slot 0x005F9A00 via call [edi]" (log line 656) after the RWC_CORE AV line.
Race ticks completed 0; anchor-aligned 0 of 0; full-run IDENTICAL-FOR-N 16 of 300; _rand by the anchor 202 (ref1 202); dn_warp 3.
Record: ticksrc538d60/arm_RO_RFWA-s62.md (53efb7438). No +0x38 target is reached.

## 2. RULE 26 census (template RESULT_RACE-LOAD-STOP-00563020.md sections 1-2)

0x0045be90 (listing 0x0045be90..0x0045becb): `mov edi,0x5f99c0` (0x0045be9d), `call [edi]` (0x0045bea2), `add edi,0x40`
(0x0045beaa), loop while i < [0x005f9bd8] (0x0045bead); then `call 0x0045ba10` over 0x0088fbe0 + 0xb4*k up to 0x0088feb0
(0x0045beb2..0x0045bec8). [0x005f9bd8] = 9 in the image, only read (18 READ references, no write). 9 records of 0x40 bytes; every
code pointer in them: 113 slots, 86 distinct targets (src_00454a20/slot_table.tsv). Patch-window check: 1053 references into
0x00452f70..0x0045b930 (complete), 0 into the first 5 bytes of a counted target (patchwin_check.txt). 0x0045b350 (1-byte RET, bound
C4 RwInitNullStub) carries no counter.

Census arm s1 on the original (ref1 recipe, slot_census_454a20.py): 85 counters, install 85 / 0 failed, race anchor N 3633,
dn_warp 108 (= ref1), 600 ticks, rc 0. Window anchor -> first race tick = counts at the 2nd entry of 0x004111c0 (tick 301) minus the
1st (N 3633). Classes (slot_table_classes.tsv, classify_454a20.py): **A 12, B 19, M 8, C 46**.
- A, +0 of 0x0045be90's loop: 0x00454a20 (thunk `jmp 0x004548a0`), 0x00455fd0 (`jmp 0x00455030`), 0x004584d0 (`jmp 0x00458360`),
  0x0045b920 (`jmp 0x0045b810`), 0x00454f70 (`jmp 0x00454e40`); each one 5-byte instruction (odis.py).
- A, +0x38 (2725 calls each, read through 0x0045b9b0): 0x00454130 (bound), 0x00455f50, 0x00457b70, 0x0045abb0, 0x0045b300,
  0x00454b30, 0x00453690 (no Ghidra function, no hooks row, no source): row RACE-TICK-SRC-SLOT0038-6.

## 3. Binding (part 1)

| rva | how | evidence |
|---|---|---|
| 0x00454a20 | bind from re/match/s09/00454a20.c (hooks C4 c4=match) | match.py --bytes BYTE-IDENTICAL 5 B, relocheck OK checked=1; extra_pre `#define thunk_FUN_004548a0 PortTop_Bound_00454a20` (the source names its body after the jump target, like rules.tsv:69/74); callee 0x004548a0 reuses Orig_004548a0 |
| 0x00455030 | new raceload root, bind re/match/s09/00455030.c (C4 c4=match) | Match/PortTop_00455030.cpp |
| 0x00455fd0 / 0x004584d0 / 0x0045b920 / 0x00454f70 | `alias` to the jump target's exe body: PortTop_Bound_00455030 / Orig_00458360 / Orig_0045b810 / Orig_00454e40 | no Ghidra function, so match.py refuses ("no Ghidra size"); a `jmp` thunk is the target body called by the same caller (precedent rules.tsv:75). 0x00458360 / 0x0045b810 / 0x00454e40 already have POWERUPINIT-C exe bodies; making them roots was refused ("existing wrapper of another closure") |

Slots now bound in CODEPTR_IMAGE.tsv (CP_IMG_FIX 135 -> 149): 0x005f9a00, 0x005f9a08, 0x005f9a3c, 0x005f9a40, 0x005f9a44, 0x005f9a48,
0x005f9a80, 0x005f9a88, 0x005f9b00, 0x005f9b08, 0x005f9b40, 0x005f9b44, 0x005f9b48. BINDINGS.tsv +6 rows via `bindings --rva`
(the unrestricted command would update 125 rows of other profiles, rule 14). Plan raceload 433/218/54 (head) -> 439/227/53; new named
stops under the new bodies 0x00457e10 / 0x00475ab0 / 0x00476710. 0x00476880 (new callee bind) is cpp-unclean (C2660: its source
declares FUN_00476710 with an empty list and calls it with 5 arguments) and binds as the C unit Match/PortTop_00476880.c.

## 4. Checks

| check | result |
|---|---|
| binder selftest --applied | PASS (raceload 439/227/53) |
| externs | 0 unguarded |
| object build e6b1724cf (MASHED_DDKOBJ=1, also links the VS2022 exe) | Build OK, IDENTICAL 2592/2739, DIFFERENT 93; newly DIFFERENT vs b4eccb751: none; B17 pad 0x0042F2C0 |
| build of 3e4b04e25 | FAILED (C2065 PortTop_Bound_00454a20, C2660 in 00476880.c): fixed in e6b1724cf; the SLOT0038-6 worker saw the same |
| arm RO_RFWA-u1 (trap-1, ROAUDINIT, e6b1724cf) | stop report: the record loop runs through all 9 records; stop 0x0045ba10 (race-load stop, caller 0x0045be90), race ticks 0, ref1 full-run IDENTICAL-FOR-N 16 of 300 (arm_RO_RFWA-u1.md) |
| frida-<hash> folders | 1 created by the census arm (18:52:21), deleted |

## 5. Next stop

0x0045ba10 (140 B, hooks C4 mapped, no re/match source, the record pointer comes in ESI: "ESI-implicit ptr" in hooks.csv; called by
0x0045be90 at 0x0045beb7 with ESI = 0x0088fbe0 + 0xb4*k). No run-61 row owns it. A C source needs the register convention of the
caller's static (the ddkobj refusal class externalized-static-register-convention): not started.
