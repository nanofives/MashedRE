Met on both layouts: the exe reaches 0x0042b8b0 / 0x0042b8c0 / 0x0042d5a0 through no address and installs no thunk there; default gates equal the reference (G-CTRL 8284be46/67931834/31fe043e, B 1d5bf4f9 x3) on the combined tree (stack bec7f83df + fix) and on the head layout (459b2fc6f + fix); chrome=YES, thunks 3/3 installed and 0 refused on the default and knob paths of both; the B16 refusal is classed by section, live page protection, DEP and a probe the code trap must name; MapRange keeps the exe's own pages at their section protection on the armed path

# RESULT B16-GUARD-SECTION-CLASS (run 61, G1, default-path row; scope set by L0 in three messages)

Worker claude-opus-5-5 high on claude3. Branch `orch/B16-GUARD-SECTION-CLASS` on the run-61 bind stack
orch/RACE-TICK-SRC-00538D60 @ bec7f83df (= orch/integration 459b2fc6f + the stack, lead's instruction), commits 841d8a609,
062472ae7, this RESULT. Second branch for the head-layout bar: `orch/B16-GUARD-SECTION-CLASS-HEAD` = 459b2fc6f + the same two
commits cherry-picked (c4e6280f1, c80fd9610). Worktree `.worktrees\B16-GUARD-SECTION-CLASS` (C:), arm root
`D:\MashedWT\B16-GUARD-SECTION-CLASS_root` (original\ from the main checkout + mashed_image.bin sha256 81CC7775...), raw data
`D:\MashedWT\B16-GUARD-SECTION-CLASS_data` (hashes: RAW_SHA256.txt). Helper scripts committed beside this file.

## 1. What changed and why

Drain 3 pass 2 bounced the stack: the default exe's B17 pad moved to 0x0042C060, above 0x0042b8b0, so LUA-ERR-STDERR-IOB's B16
guard refused the thunks 0x0042B8B0 / 0x0042B8C0 on the default path ("thunks=4/6", chrome=NO, gates moved). Before the guard
those two thunks wrote into the exe's own .data.

- **Priority 1 (default path).** Every exe-compiled caller that reached 0x0042b8b0 / 0x0042b8c0 by address now calls
  `Standalone_ScreenWidth` / `Standalone_ScreenHeight` directly (the thunks' own targets, so the values are the same: 800 / 600),
  through `Compat/ScreenDimRoute.h` (`MASHED_FN_0042B8B0` etc.: our symbol under MASHED_STANDALONE, the original address in the
  .asi, where it is MASHED.exe's code). exe_main installs no thunk at those RVAs.
  **0x0042d5a0 joined the change** (one line to the lead): on the combined object build the image grew 0x2000 with this row's
  CodeTrap / thunk code (B17 pad 0x0042C2C0 on the stack's object build, 0x0042E2C0 here), so the credits no-op thunk at
  0x0042d5a0 was refused next (arm RO_RFWA-c1: "thunks=3/4", chrome=NO). Its two exe callers now call
  `Standalone_CreditsNoOp` directly and its thunk is gone. Thunks left: 0x00472f40, 0x004730b0, 0x00472c60 (3/3), all
  inside the pad on every layout built here.
- **Priority 2 (armed knob path only; not optional per L0's third message).**
  - `StandaloneRvaThunks.cpp` LogRefused: a refused target gets the INFO line "B16 REFUSED <rva> in <section>" only when the
    section holding its 5 bytes has no IMAGE_SCN_MEM_EXECUTE, VirtualQuery shows no execute bit on its pages, DEP is on, the
    trap is armed, and one deliberate call through `CodeTrap_ProbeExecute` is reported by the handler as kind
    `execute-exe-data` naming exactly that RVA; any other case keeps the STOP line and prints which condition failed. The
    default path's line gains the section name only.
  - `StandaloneRvaThunks.cpp` MapRange: on the armed path the exe's own pages below the B17 pad keep their section protection
    (it used to make every committed page outside the trap range PAGE_EXECUTE_READWRITE, our .data and .rdata included: the
    fail-open hole), and one line counts the pages kept and how many disagree with their section. The unarmed (default)
    branch is unchanged.
  - `CodeTrap.cpp`: kind `execute-exe-data` (a DEP execute fault inside a non-executable section of this exe) in the handler,
    reported like `execute` (trap line, exit in mode 1); `CodeTrap_ProbeExecute` (registers the handler at the head of the
    chain for the probe only and returns from the probe call itself, so RwCore_Veh, which logs the first AV as an "AV at"
    line, never sees the deliberate fault); one more self-test check (a call into a .data word reports execute-exe-data with
    that VA; probed only with DEP on and the page not executable).
- `scripts/b17_measure.ps1`: its regex read `thunks=(\d+)/6`; now `/\d+`.

Diffstat bec7f83df..062472ae7: 18 files, 292 insertions, 35 deletions. Hand-path files (frozen until T4, L0 condition 1:
defect fix, minimal; each change is the include line plus the by-address operands, nothing else):
`Frontend/BucketMixed_t3.cpp` 5 (+3 -2), `Frontend/DrawQuadPrimitives.cpp` 5 (+3 -2), `Frontend/MenuLeaves_af1.cpp` 5 (+3 -2),
`Frontend/MenuSpriteDispatch.cpp` 7 (+4 -3, the third operand is 0x0042d5a0). Match TUs: `MatchS11_00472c60 / 00472dc0 /
00472f40 / 004730b0 / 00473540 / 004736c0.cpp` 5 each, `MatchS07_0042e3a0.cpp` 3. Compat: `ScreenDimRoute.h` (new, 21),
`StandaloneRvaThunks.cpp` 150, `.h` 4, `CodeTrap.cpp` 75, `.h` 6. `exe_main.cpp` 14. `scripts/b17_measure.ps1` 2.

## 2. Callers (L0 condition 2 of the second message)

Source survey (src_survey.py) at 459b2fc6f, uses outside comments:

| file | in mashed_re.exe | before | after |
|---|---|---|---|
| Frontend/BucketMixed_t3.cpp:149,152 | yes | by address | direct |
| Frontend/DrawQuadPrimitives.cpp:62,63 (`_TextSpriteScaled`) | yes | by address | direct |
| Frontend/MenuLeaves_af1.cpp:53,54 | yes | by address | direct |
| Frontend/MenuSpriteDispatch.cpp:32,36,74 (`_MenuSpriteDispatchA`) | yes | by address | direct |
| Match/MatchS11_{00472c60,00472dc0,00472f40,004730b0,00473540,004736c0}.cpp forwarders `_Call0042b8b0/c0` | yes | by address | direct |
| Match/MatchS07_0042e3a0.cpp:29 (MenuChromeShellA's forwarder to 0x0042d5a0) | yes | by address | direct |
| exe_main.cpp:10533-10536 install list | yes | thunks t1, t2, t3 | removed |
| Frontend/LogoOverlayTwin.cpp, MenuMixed.cpp, ProgressBarSetA.cpp, SpriteCluster.cpp, HUD/TextCluster.cpp (asm) | no (.asi only) | by address | unchanged: in the .asi the address is MASHED.exe's code |
| Match/MatchS07_0042b8b0.cpp / _0042b8c0.cpp `RH_ScopedInstall` (AutoRegister_ScreenWidthGet / HeightGet), Frontend/MenuMixed.cpp:361 | registry data | - | unchanged: the exe never calls HookSystem::InstallAll (only dll_main.cpp does) |

No top-down plan uses a body that holds one of the old by-address calls: renderframe reuses RwCore_00472c60 / _00472f40 /
_004730b0 (RwCore wrappers map FUN_0042b8b0 to ScreenWidthGet), the other planned rvas bind matched sources. No row needed.
The original image holds no dword equal to either getter RVA in a non-code section (no pointer table to them).

Exe-level scan (rel32_scan.py: E8 / E9 rel32 to the three RVAs and every 4-byte occurrence of them in executable sections,
named from the map) on all four final exes: **0 call or jump rel32**. Remaining hits, none a call: the two registry
constructors (`push 0x42b8b0` / `push 0x42b8c0` as Register arguments), `_RwCoreMissing_0042d5a0` (`push 0x42d5a0` as the
RwCore_Stop code), and in vs_c2 only a 4-byte pattern inside libucrt `___acrt_initialize_multibyte`'s instruction stream.
Tables: scan_vs_c2.tsv, scan_ddk_c2.tsv, scan_vs_h.tsv, scan_ddk_h.tsv. The same scan before the change (ddk build of
371c74265) listed `_TextSpriteScaled`, `_MenuSpriteDispatchA`, `_MatchS11_004736c0_Call0042b8b0/c0`, the install list.

## 3. Bar (a): sections, NX, the info / STOP choice

pefacts.txt (all five exes, base 0x00010000, DllCharacteristics 0x8100: NX_COMPAT 1, TERMINAL_SERVER_AWARE):
0x0042b8b0, 0x0042b8c0, 0x0042d5a0 lie in `.data` (characteristics 0xC0000040: INITIALIZED_DATA, READ, WRITE, no
MEM_EXECUTE) on every exe built here, like 0x00472c60 / 0x00472f40 / 0x004730b0 (the B17 pad array is itself in .data).
B17 pad starts: combined default 0x0042C060, combined object 0x0042E2C0, head default 0x0042B020, head object 0x0042D280,
stack object (bec7f83df, no fix) 0x0042C2C0.

The choice follows the characteristics, shown live: RO_RFWA-c1 (object build of 841d8a609, the only build whose layout still
refused a thunk) logged
`[code-trap] B16 probe 0x0042D5A0: handler at head 1, resumed 1, seh 0, kind execute-exe-data va 0x0042D5A0` and
`[ORIG_TOP] [B16] INFO: B16 REFUSED 0x0042D5A0 in .data (characteristics 0xC0000040, no MEM_EXECUTE; page protect 0x4; DEP on;
NX_COMPAT 1; a probe call faulted and the code trap named it: execute-exe-data 0x0042D5A0)` (arm_lines.md). No STOP line, no
"AV at" line from the probe. The STOP branch was not exercised on a real refusal (no executable target exists on these layouts);
its conditions are the negation in code (StandaloneRvaThunks.cpp LogRefused).

## 4. Results by layout

| check | combined (bec7f83df + fix, 062472ae7) | head (459b2fc6f + fix, c80fd9610) |
|---|---|---|
| VS2022 build | OK (rva-lint NEW=0) | OK (rva-lint NEW=0) |
| object build + ddkobj check | IDENTICAL 2588/2733, DIFFERENT 93: the same set as the stack (bec7f83df), no newly DIFFERENT unit | IDENTICAL 2588/2732, DIFFERENT 92: the same set as the drain-3 head (run61_drain3.log:36) |
| default gates (H_DEF, B_DEF_K0/K1/K26, gates.tsv) | **8284be46/67931834/31fe043e, 1d5bf4f9 x3 = reference** | **8284be46/67931834/31fe043e, 1d5bf4f9 x3 = reference** |
| default path: thunks / chrome / refusals | thunks=3/3, chrome=YES, 0 `[B16]` lines | thunks=3/3, chrome=YES, 0 `[B16]` lines |
| knob trap-1 RO_RFWA (object build): thunks / chrome / refusals | thunks=3/3, chrome=YES, 0 refused | thunks=3/3, chrome=YES, 0 refused |
| code-trap self-test | PASS 0 of 7 (exe-data: page 0x4, DEP 1, kind execute-exe-data) | PASS 0 of 7 |
| MapRange own pages (armed) | 15 kept at their section protection, 0 disagree | 14 kept, 0 disagree |
| arm end and "AV at" lines | code trap at 0x00454A20 (`call [edi]`, slot 0x005F9A00, PortTop_Bound_0045be90+0x14) with one `[RWC_CORE] AV at 00454A20` line: the **same** end and the same single AV line as the stack's own object build without the fix (RO_RFWA-s0, ddk_stack_bec7f83df.exe sha256 0ce16bf7...) | race-load stop 0x00559ee0 (caller 0x0047d080), 0 "AV at" lines: the same end and lines as the s61 arm (arm_RO_RFWA-s61.md @ 97c06121b) |
| binder selftest --applied | PASS | PASS |
| publish_dry_build.py (clean archive, no stage / deploy) | build.bat rc 0, mashed_re.exe present | build.bat rc 0 |
| G-CTRL / B in the train | not run here (the train decides) | - |

The 0x00454A20 trap on the combined object build is the stack's (s0 baseline), not this row's; vs the s61 arm the stack's
later merges move the end from 0x00559ee0 to it. Arm evidence lines: arm_lines.md (raw log hashes in it and RAW_SHA256.txt).

## 5. Checks not run / open

- No scored arm (none was asked; every knob arm here ends in a stop or a trap, so each is a stop report under rule 29).
- Frida: this row ran no Frida harness; 77 frida-<hash> folders appeared in %LOCALAPPDATA%\Temp during the row, none from it,
  none deleted.
- The three thunks left (0x00472f40 / 0x004730b0 / 0x00472c60) sit ~0x44000 above today's pad starts; the same refusal (now an
  INFO line with a named probe on a .data target) returns if the image ever grows past them. Their by-address exe callers
  (MenuSpriteDispatch.cpp, MatchS07_0042e3a0.cpp forwarders) are the same pattern; not changed here (out of scope).
