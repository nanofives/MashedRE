# RO_RFWAW-w1 (RACE-BIND-62): DIAGNOSTIC WATCH ARM, not a score

exe D:/MashedWT/RACE-BIND-62_data/exes/ddk_clean_cf2be3c04.exe, clean build of cf2be3c04, sha256 6bd98b0e252e5a1c2792ad560158fc671c58eede2f0f13caec2b3c8c5aee9d17
stack RFWAW = RFWA + MASHED_REPLAY_TRACE_WATCH=0x0063dc48,0x0063def4,0x0063e1a0,0x0063e44c (exe-side DR0..DR3 write watch, main thread, from tick 0)
log line 84: [ORIG_TOP] [TRACE] watch armed (rc 0) on main thread 16180: 4 slot(s) 0x0063DC48 0x0063DEF4 0x0063E1A0 0x0063E44C, dr7 0xDDDD0055, from tick 0
meta.json watch: {'va': ['0x63dc48', '0x63def4', '0x63e1a0', '0x63e44c'], 'armed': True, 'thread': 16180, 'threads': 'main only', 'from_tick': 0, 'hits': 0}
run end: 652:[RWC_CORE] AV at 0007B560 (exe+0x6B560) read 00000080; eax 00000000 ecx 00000000 edx 005F2728 ebx 00000000 esi 00000000 edi 0000001E esp 0156FDD4 (the same AV as RO_RFWA-m1, after the race anchor and the first race frame)
0x0040d110: 626:[ORIG_TOP] rva 0x0040d110: stand-in (PORT-OT-RACE) 320 B, 11 callees (0x0040cea0 and 0x00420420 C2), first call arg 00000000 (PORT-OT-RACE)

Result: 0 writes to the four PSlot[i].ent pointers in the whole run (boot, race load, anchor, first race frame, render frame).
Writer in the sources: re/match/s05/00420420.c:199-202 (s = &DAT_0063d9e0[param_1]; s->ent = ent; PSlot stride 0x2ac, ent at +0x268,
so 0x0063d9e0 + 0x268 = 0x0063dc48), the C4 0x00420420, a callee of 0x0040d110 (bulk plan). On RFWA 0x0040d110 runs as the PORT-OT-RACE stand-in.
