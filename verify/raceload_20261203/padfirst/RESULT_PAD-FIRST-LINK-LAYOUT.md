met: the untrapped original range below the B17 pad went from 0x00401000..0x00441FFF (65 pages) to none on the same head (clean object builds of 1bd70d44b / 4f44e463b), and the trap-1 RFWAD arm arms 0x00401000..0x005CBFFF (459 pages, no "partial" line)

# RESULT PAD-FIRST-LINK-LAYOUT (run 63, kickoff item 3)

state: 2026-12-03 13:36: layout change, clean builds, measurement and the pad-first arm a1 done; the control arm b1 needs a re-run on DISPLAY5 (rule 56). Branch orch/PAD-FIRST-LINK-LAYOUT, worker on claude3 (CLAUDE_CONFIG_DIR C:\Users\maria\.claude-account3).
The reboot at 12:41:25 interrupted the first build; everything below ran after it.

## 1. Change (object build only)

Files: `re/tools/ddkobj/ddkobj.py`, `re/tools/ddkobj/coffedit.py` (link script), plus this folder. Nothing under `mashedmod/`,
no `build.bat`, no `.rsp`, no bind state. `git diff 1bd70d44b 4f44e463b -- mashedmod` is empty.

- `padfirst_objs()` copies `build/obj/exe/exe_main.obj`, makes its `_g_b17_low_arena_pad` definition an undefined external,
  and links a generated `b17pad.obj` that defines the pad in its own section `.b17pad` (uninitialized, READ | WRITE,
  4096-aligned, no raw data, `coffedit.build_bss_obj`).
- Link order: link.exe always puts the code sections first. A section with only uninitialized data then goes right after them,
  before `.rdata` / `.data` (toy links: `.apad`, `.zpad`, `.$pad`, and a MASM CODE-class section all land after `.text`;
  `/MERGE:.text=<x>` keeps code first). So the pad cannot precede `.text` without merging `.text` into the pad section. That
  route was toy-tested too (`/MERGE:.text=.apad` puts the pad at 0x00011000 and code after it), but it makes the whole merged
  section RWX and needs a runtime re-protect. Not taken.
- After the link, `exe_layout()` reads the section table back into `build/ddkobj/padfirst_layout.json` and prints one
  `[ddkobj] layout:` line. The link fails with rc 5 when the pad starts above 0x00401000 (fail-closed), that is, once the code
  sections alone grow past 0x00401000. Headroom today: 0x8F000 bytes (585,728) of `.text` growth.
- `DDKOBJ_PADFIRST=0` links the old layout (A/B).
- Side effect: the pad is at offset 0 of exe_main.obj's `.bss` (size 0xA02E04), with 0x2E04 bytes of other statics after it,
  so the `.bss` is not shrunk. Its 10 MB stay unused inside `.data`, and the image ends 0xA00000 higher (0x011C573B ->
  0x01BC572F). Shrinking it would mean rewriting section-relative addends in exe_main.obj's code. Not done.

## 2. Measurement on the same head (clean builds, rule 45; `layout_compare.py` -> `LAYOUT_COMPARE.md`)

| | before: clean build of 1bd70d44b | after: clean build of 4f44e463b |
|---|---|---|
| object exe sha256 | f5d4efab0d4dbee0235005cc7ac1227158db496645ab9139f79c38d8c81a3d1e | bb445022ff575c2d09227800a9c9e0aaf14f8b3cc22ac12db0fdd04ec7f66227 |
| `.text` | 0x00011000..0x00371A1E | 0x00011000..0x00371A1E (same) |
| pad | 0x00441B00..0x00E41AFF in `.data` | 0x00372000..0x00D71FFF in `.b17pad` |
| untrapped original range below the pad | 0x00401000..0x00441FFF, 65 pages | none (pad starts 0x8F000 bytes below 0x00401000) |
| ddkobj IDENTICAL / DIFFERENT / not-in-map | 2777/2957 / 127 / 53 | 2777/2957 / 127 / 53 |
| refusals | 19 (14 / 1 / 4) | 19 (14 / 1 / 4) |
| DIFFERENT rva set, dual-body rvas | - | equal to before (0 only-before, 0 only-after) |
| units linked | 2789/3118 | 2789/3118 |
| rva-lint | NEW=0 | NEW=0 |

Build logs: D:/MashedWT/PAD-FIRST-LINK-LAYOUT_data/builds/clean_1bd70d44b.log, clean_4f44e463b.log.
DDK object bytes and the IDENTICAL count do not move (no finding under item 4 of the brief).

## 3. Default VS2022 exe: does its layout move? No.

The default build reads no changed file: the two edited files run only under `MASHED_DDKOBJ=1`, and nothing under
`mashedmod/` changed. In the two clean default exes, every section has the same VA and size, except `.reloc`, which is
4 bytes smaller after. `_g_b17_low_arena_pad` is at 0x004428A0 in both. The map symbol names and `.reloc` differ only
through the build folder path, because the two clean trees sit in folders named after their commits: anonymous-namespace
and lambda hashes, and `__FILE__` strings such as `D:\MashedWT\PAD-FIRST-LINK-LAYOUT_clean\<sha>`. The merge train's G-CTRL
/ B gates see an unchanged default build. The run 60 publish.sh rule does not apply: no build.bat or .rsp change.

## 4. Checks run

| check | result |
|---|---|
| default build (worktree, incremental) | OK, rva-lint NEW=0 |
| object build (worktree, incremental, not evidence) | link rc 0, layout line as section 2, IDENTICAL 2777/2957 |
| clean builds before / after (git archive, build.bat MASHED_DDKOBJ=1) | rc 0 both, section 2 |
| `ddkobj.py selftest` | OK, 0 failures |
| `porttop_bind.py selftest --applied` | PASS |
| knob boot + self-test = trap-1 RFWAD arms (MASHED_ORIG_TOP=1, MASHED_CODE_TRAP=1, ROAUDINIT knobs, MASHED_OT_RL_D110=1) | after a1: self-test 16647 checks 0 fails, code-trap self-test 7 of 7 PASS; before b1: same |
| menu walk | not run: no menu code changed |
| G-CTRL / B | not run in the worker (top-down row); default build inputs unchanged (section 3) |

## 5. Trap-kind check on the RFWAD arm (STOP REPORTS, not scores: each has the known OT_TIMER stop line)

Records: `arm_RO_RFWAD-a1.md` (after), `arm_RO_RFWAD-b1.md` (before, control), raw sha256 lists `RAW_SHA256_RO_RFWAD-*.txt`,
raw data D:/MashedWT/PAD-FIRST-LINK-LAYOUT_data/arms/. Root D:/MashedWT/PAD-FIRST-LINK-LAYOUT_root (original\ + mashed_image.bin).

| item | RO_RFWAD-a1 (4f44e463b, pad-first) | RO_RFWAD-b1 (1bd70d44b, control) |
|---|---|---|
| trap set-up | `armed: 0x00401000..0x005CBFFF (459 pages)`, no partial line | `partial: 0x00401000..0x00441FFF (65 pages) ... not trapped`, `armed: 0x00442000..0x005CBFFF (394 pages)` |
| execute self-test VA | 0x00401000 (the old untrapped head now traps) | 0x00442000 |
| execute-exe-data self-test | 0x01A7857C kind execute-exe-data ok | 0x0107857C kind execute-exe-data ok |
| stop | `[OT_TIMER] STOP: ... original 0x005B1260`, return 0x000840F9 | same line |
| race | tick 300, dn_warp 3, n 3339 | same |
| full-run ref1 compare (RO-REF-NAME_data/ref1, old board) | IDENTICAL-FOR-N 16 of 300, first NEW 0x67e800 at record 16 | same (display mismatch, not evidence) |
| anchor-aligned compare | 0 of 0 (no record after the anchor) | same |
| own-image data pages executable | no | no |
| placeholders on path | inventory pending (as run 62) | same |

Rule 56 display check (added by L0 at 13:27, after both arms had run). Values from each arm's checkpoint dumps (ticks 1, 150,
299 and 300 all agree), against the DISPLAY5 refs RO-REF-NEWBOARD_data/ref1 (ckpt201, tick 1: 0x12 / 0x400 / 0x780):

| run | window | 0x00911f80 | 0x00911f8c | 0x00616028 | 0x007d40b0 | verdict |
|---|---|---|---|---|---|---|
| RO_RFWAD-a1 | 13:15:41-13:19:08 | 0x12 | 0x3c | 0x280 | 0x780 | display values match DISPLAY5 (0x00911f80, 0x007d40b0) |
| RO_RFWAD-b1 | 13:19:08-13:25:24 | 0x302 | 0x3c | 0x280 | 0xf00 | display mismatch: re-run, not evidence |
| RO-REF-NAME ref1 (old board) | 2026-11-16 | 0x2b4 | 0x78 | 0x280 | 0xf00 | |

0x00616028 reads 0x280 on both exe arms (and on the old ref), against 0x400 on the new ref, so on the exe side it did not
follow the display in these two runs. That rule-56 triple therefore flags every exe run on 0x00616028 alone. I told L0.
Primary screen at 13:33: `\\.\DISPLAY1` 1536x864, so b1 was not re-run (rule 56: no launch).

What b1 still shows: its code-trap set-up lines (`partial` 65 pages / `armed` 394 pages) come from the exe layout before
any game code runs, and they match the static layout in section 2. Not evidence from b1: its ref1 compare line and the
a1-vs-b1 data compare (`fd_b1_vs_a1.md`: NEW blocks IDENTICAL-FOR-N 300 of 300, 7 blocks differing at every record with 0
non-pointer unmasked words, ckpt00 dword diff 2056 dwords, mostly heap pointer values). A b1 re-run on DISPLAY5 is needed
before "the layout moves pointer values only" can be claimed. Expected cause of the pointer moves: the image ends 0xA00000
higher (section 1). [UNCERTAIN] Test: re-run RO_RFWAD-b2 on DISPLAY5, then `detorig_firstdiv.py <b2> <a1>`: 0 non-pointer
words.

## 6. Notes for the train and later rows

- Merge order: no conflict with orch/RACE-BIND-63, BIND-ALIAS-EXISTING-118, LIB-ROUTE-166 or STANDIN-CLASS-25. None of them
  touches ddkobj.py / coffedit.py, and this row touches no bind state.
- Binds now grow `.text` toward 0x00401000 and `.rdata` / `.data` above the pad. When `.text` passes 0x00401000 (0x8F000
  bytes from now), the object build fails with rc 5 and names it. The next step then is the `/MERGE:.text=.b17pad` route
  (section 1) with a startup re-protect, or a smaller `.text`.
- UNCERTAIN_REGISTER line T2-STUDY-PADFIRST ("read from the layout, not tried") is answered by section 2: tried. The pad
  cannot precede `.text`, but it now starts below 0x00401000. The register file is not edited here, so the row merges in
  any order. The line can be closed citing this RESULT.
- Frida temp: 16 new frida-<hash> folders appeared 13:11-13:26. run_arms.py has no frida reference and one is older than
  my first arm (13:11:03 against 13:15:41), so they belong to another session (ORACLE-ALLOWED-SET-62 held the lock). I
  deleted 0.
