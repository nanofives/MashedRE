# run ref1 (REF-REFRESH-ON-NEW-BOARD)

0x00911f80 at tick 1: 0x12
display: {"note": "driver started before the display probe existed; snapshot display_ref1_ref2.json (same boot)", "taken": "2026-12-03 13:06:10", "boot": {"LastBootUpTime": "2026-12-03 12:41:25", "from_GetTickCount64": "2026-12-03 12:41:25"}, "display": {"desktop_monitors": ["Monitor gen\u201arico que no es PnP | DISPLAY\\DEFAULT_MONITOR\\1&28A6823A&0&UID256 | OK", "Monitor PnP gen\u201arico | DISPLAY\\PHL04C3\\5&88E4EAE&0&UID37120 | OK"], "video": ["USB Mobile Monitor Virtual Display | 1920x1080@60Hz bpp=32 | OK", "NVIDIA GeForce RTX 3070 | x@Hz bpp= | OK"], "pnp_monitors": ["Generic Monitor | DISPLAY\\DEFAULT_MONITOR\\1&28A6823A&0&UID256 | OK", "Generic Monitor (Philips FTV) | DISPLAY\\PHL04C3\\5&8
dir D:/MashedWT/RO-REF-NEWBOARD_data/ref1
root D:\MashedWT\RO-REF-FIXED-LOAD_root
harness head 77e3e6eba3f8aabb3e5d57ee343ad6673923bed6
Windows boot: LastBootUpTime 2026-12-03 12:41:25 (GetTickCount64: 2026-12-03 12:41:25)
wall 2026-12-03 13:01:15 -> 2026-12-03 13:06:16  rc 0
root hashes unchanged by the run: True
MASHED.exe b9977dab70607720cf58bc7832937c203b1e0b33ff5896da586baf56aa79fe87  gamesave.bin bd18788182b2343e5203eb983fddd8bd947a5f3385e9fcaa46a152a9ec002a70
race {"kind": "race", "n": 3632, "dn_warp": 108, "tick": 300, "frames_7f101c": 0, "clk_7f0ff0": 0, "clk_7f0ff4": 0, "pins": {"ptd": "0x43a05c0", "holdrand_before": 3467666810, "rw_ring": "0x43aef30", "rw_cursors_before": [70971196, 70971184], "norm": {"at": "anchor", "rows": 299, "changed": 3, "sample": [["7f0ff0", 50], ["636ac4", 1120927744], ["67d974", 1094682732]]}}, "witness": [["468980", 217], ["4
bootlen {"kind": "bootlen", "n": 234, "tgt": 12, "qpc": 222, "tick": 1, "rw_polls": 93, "rw_waits": 2, "fs_polls": 0, "fs_waits": 0}
lock before: HELD 'mashed_machine' pid=13700 alive=True label=ORACLE-ALLOWED-SET-62 since=2026-12-03T13:00:14  (C:\Users\maria\AppData\Local\Temp\mashed_machine.lock)
argv: py -3.12 re/frida/detorig.py --label ref1 --out D:/MashedWT/RO-REF-NEWBOARD_data/ref1 --clock tick --boot --q0 0x40000000 --tick-raw 0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x0068bc00-0x0068c000,0x006dcc00-0x006dd400,0x00773800-0x00773c00,0x00773c00-0x00774000,0x007dd000-0x007dd400,0x007f0c00-0x007f1400,0x00911c00-0x00912000,0x00912800-0x00912c00 --timeout 600 --tick-cap 600 --warp-tick 300 --warp-clock 300 --normalize re/frida/warp_normalize.tsv --load-sleep-ms 0 --boot-sleep-ms 0 --call-log-boot --call-log --read-wait --read-wait-rtfs --ckpt-ticks 0,1,17,18,299,301,600

log key lines:
    bootlen at tick 1: N=234 qpc=222 tgt=12
    warp at N=3524 pins={'ptd': '0x43a05c0', 'holdrand_before': 1, 'rw_ring': '0x43aef30', 'rw_cursors_before': [70971196, 70971184], 'warpClock': {'k': 300, 'q': '1123741924'}, 'timer': {'v': 337122577, 'before': [338067077, 335366109, 48932, 112689, 111755]}, 'norm': {'at': 'warp', 'rows': 299, 'cha
    race anchor N=3632 dn_warp=108 frames=0 clk=0/0 witness=[['468980', 217], ['470670', 81]]
  === rc=0 ckpts=22
