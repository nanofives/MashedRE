answered (L0 order: name the 0x0063d800 writer first): stack residue, third case. The record-302 difference in block 0x0063d800 is
four matrix pad words m[7] that FUN_00420870 copies with `rep movsd` (0x00420b40) from a source matrix whose pad already holds a stack
leftover; the writer is not 0x00538d60. No match work started (run 63, L0 / parent order).

# RESULT RACE-TICK-SRC-00538D60, writer of block 0x0063d800 (run 63, stack worker, orch/RACE-BIND-63)

Worker claude-opus-5-5 high on claude3. Row note: `roadmap.ps1 claim RACE-TICK-SRC-00538D60` was REFUSED (the id is 'merged', run 61
owner cmx6bp9ih0505mk1dfjym9gt0); work recorded here under that name, L0 to open a new id if wanted.
Method and harness as verify/equivadmit407_20261203/RESULT_EQUIV-ADMIT-407BE0-DIVERGES.md (ORACLE's run_orig.py copy, own root
D:/MashedWT/EQUIV-ADMIT-407BE0_root, data D:/MashedWT/EQUIV-ADMIT-407BE0_data/orig, body = ORACLE's bodies_phaseB_59c339a8d.json entry
0x00538d60 = re/match/rwl03/00538d60.c 21.1% under ddk), every run launched with \\.\DISPLAY5 1920x1080 the only screen (rule 56a).

## 1. The dword

db3 (body 0x00538d60 installed) / dk3 (control), dumps at ticks 301..304: `detorig_firstdiv.py dk3 db3 --masks '' --tick 303` (record
302): block 0x0063d800 differs in 4 dwords, all 0x00000000 at record 301 on both sides; at record 302 0x00000000 (control) and
0x001af880 (body, a stack address); record 303 the same (fd_dk3_db3_t303.md / _t304.md in verify/equivadmit407_20261203/):
0x0063d8fc, 0x0063d93c, 0x0063d97c, 0x0063d9bc (stride 0x40). Static referrers: none (no absolute-operand reference).

## 2. Writer and call chain

db4 / dk4, write watch on 0x0063d8fc and 0x0063d93c from install (--watch-stack 8): in both runs the writes at ticks 302 and 303 come
from pc 0x00420b40, return chain 0x0040dad5 -> 0x0040fc7a -> 0x00411292 (tick 302) / 0x004112b2 (tick 303) -> 0x00492d8a -> 0x004922b8
-> 0x004923de. 0x00420b40 is in FUN_00420870 (re/console/pc_funcs.csv 0x00420870..0x00420c39). Listing (capstone on
MASHED.exe.unpatched): 0x00420b2d mov edi,[esp+0x10]; 0x00420b31 mov esi,[esp+0x38]; 0x00420b35 lea edi,[edi+0x63d8e0];
0x00420b3b mov ecx,0x10; 0x00420b40 rep movsd: a 16-dword (64-byte) copy from the pointer at [esp+0x38] to 0x0063d8e0 + [esp+0x10].
The differing dwords are 0x0063d8e0 + k*0x40 + 0x1c (k = 0..3), i.e. word 7 of each copied 64-byte record (pad m[7] if the records are
RwMatrix, [UNCERTAIN]: read from the layout, the copy size and the m[7] offset only).

## 3. Residue or computation

Stack residue carried by a whole-record copy: the writer is the same instruction in both runs and copies its source verbatim, and the
stored value 0x001af880 is a stack address (the main-thread stack is at 0x001af***: esp 0x001afdac at the write). So the source matrix
already held the leftover in its word 7; FUN_00420870 does not compute it. [UNCERTAIN] which matrix [esp+0x38] points to and who filled
its pad (test: write-watch the source pad from a run with --watch-stack, or read [esp+0x38] at 0x00420b31).

## 4. Writer is not 0x00538d60

0x00538d60 is on none of the watched chains (0x0040dad5 / 0x0040fc7a / 0x00411292 / 0x00492d8a). Its effect reaches 0x0063d800 only
through the leftover the copied matrix carries, the same path as its record-301 car-record pads (verify/equivadmit407_20261203 section 4,
corrected by ORACLE: car record +0x928 / +0x968 copies by FUN_0046d4d0).

## Port side

Not watched: on the port (RO_RFWAD-x5, clean b3c397cc6) the race stops at the race-load stop of 0x00538D60 in race tick 1 (record 300),
before record 302, so the port never reaches this write.

## Checks run

| run | what | result |
|---|---|---|
| db3 / dk3 | dumps 301..304, DISPLAY5 only, prov install 2 sites 0 failed | rc 0 both; 4 dwords at record 302 |
| db4 / dk4 | write watch 0x0063d8fc, 0x0063d93c | pc 0x00420b40 (FUN_00420870 rep movsd) both runs, ticks 302 / 303 |
