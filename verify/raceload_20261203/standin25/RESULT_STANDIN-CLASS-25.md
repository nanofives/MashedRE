# RESULT STANDIN-CLASS-25 (run 63, DRAFT, not met)

state: stopped at 12:35 local on the reboot coordinator's notice (token-leak reboot pending). Worktree
.worktrees\STANDIN-CLASS-25 (locked, "STANDIN-CLASS-25 run 63 live"), branch orch/STANDIN-CLASS-25 cut from 1bd70d44b.
Ledger row set to working. Nothing bound, nothing built, no arm, no frida folders made. Resume at step 1 below.

not met: no stand-in replaced yet; placeholders on path unchanged (41 RFWAD / 42 RFWA).

## Input
List: verify/raceload_20261203/placeholders/PLACEHOLDERS_followup.tsv section C @ b785429ad (on main = 1bd70d44b).

## Census so far (from that TSV, not yet re-checked on this head)
| class | rva | state per TSV | planned route (rule 40) |
|---|---|---|---|
| boot | 0x00496e40 | c4=match, unbound | bind matched body (+ DirectInput closure) |
| boot | 0x00495350 | c4=match, unbound | bind matched body |
| boot | 0x00403640 | c4=match, unbound | bind matched body |
| boot | 0x00428390 | bound, hand addition after it | drop HandTop_InitFrontendAssets (Pieces.cpp:132) |
| boot | 0x004924f0 | c4=match, unbound | bind matched body |
| boot | 0x004960e0 | c4=match, unbound | bind matched body |
| boot | 0x0047b9b0 | bound body linked, hand Lua runner used | switch PortTop_0045bae0.cpp:78 to the bound body |
| piz FS | 0x004b6540, 0x00495280, 0x004952f0, 0x004b68f0 | c4=match, unbound | bind; read REPLAY-RWFS-DEVICE-ROUTE first and fold what fits |
| RW core | 0x004dd140 | c4=match, unbound | bind import thunk (RwCore_004c7a70.cpp:33) |
| RW core | 0x005cb2a0 15.6%, 0x004ccef0 0.0%, 0x004dcf90 2.4%, 0x004dcff0 7.0%, 0x004dd050 4.8%, 0x004dd0b0 1.7% | source below 90% | list only (L-124 brief: not raised in this row) |
| RW core | 0x004cca80, 0x004ccf00, 0x004cfdd0, 0x005cb404 | no source | list only |
| hand menu | 0x0043dfd0 | PROVISIONAL 17.7% | list only (L-168) |
| hand menu | 0x00496530 | bound; caller 0x004967e0 PROVISIONAL 98.8% | selector MatchS15_00492d20.cpp:12 to linked body, rebind stop 0x004957a0, drop PortTop_00492370.cpp:294 |
| hand menu | hand session | no original counterpart | drop call PortTop_00492370.cpp:295 on ORIG_TOP |

Out of scope (brief item 4): printf 0x004a2cbd, acos 0x004a3384 (LIB-ROUTE-166).

## Next steps on resume
1. Re-check each row on the head: hooks.csv c4 note, re/match source path, match.py --bytes + relocheck for each source to bind.
2. Bind class by class with porttop_bind.py data rows (rules.tsv of an owned profile, regenerate), one commit per function,
   push each commit. Both builds + ddkobj check + selftest --applied before each binding commit (not before the reboot).
3. Knob boot, self-test, ddkobj numbers against IDENTICAL 2777/2957, DIFFERENT 127, refusals 19.
