# RO-AUDIOINIT-45D460-REACH-7: write re/match/s28/005c7700.c (preamble copied from re/match/s28/005c78c0.c).
src = open('re/match/s28/005c78c0.c', encoding='utf-8').read()
pre = src[src.index('/* ---- MATCH-S11 preamble'):src.index('/* ---- end preamble ---- */') + len('/* ---- end preamble ---- */')]
body = '''
/* RO-AUDIOINIT-45D460-REACH-7 (2026-12-01): new source from the listing of MASHED.exe.unpatched 0x005c7700..0x005c770d
   (14 B; no Ghidra function, no hooks.csv row, no source before this row; verify/roaudinit_20261201/listing_005c7700.txt).
   Its address is stored in .data at 0x006350fc and 0x00635eec (file dwords, records of the 0x006350cc shape). The port
   calls it from PortTop_Bound_005a6d90+0x21 (entry fn of the table 0x005a6d90 walks). Body: EAX = param_1 (0x005c7700),
   EDX = param_3 (0x005c7704), ECX = [param_1+0x3c] (0x005c7708), [param_3] = ECX (0x005c770b), ret with EAX = param_1
   (0x005c770d). cdecl. */

// MATCH: 0x005c7700 FUN_005c7700
int FUN_005c7700(int param_1, undefined4 param_2, undefined4 *param_3)
{
  *param_3 = *(undefined4 *)(param_1 + 0x3c);
  return param_1;
}
'''
out = '// FLAGS: /O2 /Ob1 /G5\n/* MATCH-S28 0x005c7700: RO-AUDIOINIT-45D460-REACH-7, see below. */\n' + pre + body
open('re/match/s28/005c7700.c', 'w', encoding='utf-8', newline='\n').write(out)
print('ok')
