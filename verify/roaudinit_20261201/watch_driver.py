"""RO-AUDIOINIT-45D460-REACH-7: the --watch-write leg, one watch_slot.py boot per fn slot of the 0x006350cc record family
(VS2022 exe, the vs_init_audio knob set of audiotick_stops_arms.py plus REACH-3's ARMS_EXTRA). Run inside test-slot ->
mashed_lock.py run. usage: py -3.12 watch_driver.py"""
import os, subprocess, sys
WT = r'C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RO-AUDIOINIT-45D460-REACH-7'
ROOT = 'D:/MashedWT/RO-AUDIOINIT-45D460-REACH-7_root'
KNOBS = ['MASHED_WIN_POS=primary-bl', 'MASHED_DET_FRAMES=600', 'MASHED_ORIG_TOP=1', 'MASHED_OT_TIMER=1',
         'MASHED_PORTSTATE_IMAGE=1', 'MASHED_CODE_TRAP=1', 'MASHED_OT_CODEPTR=1', 'MASHED_OT_AUDIOTHREAD_STANDIN=1',
         'MASHED_ORIG_TOP_RWMOD=1', 'MASHED_OT_AUDIOINIT=1', 'MASHED_OT_AUDIOTICK=1']
rc_all = 0
for slot in ('0x006350cc', '0x00636024', '0x006350fc', '0x00635eec'):
    rc = subprocess.call([sys.executable, 'verify/roaudinit_20261201/watch_slot.py', 'vs_' + slot[2:],
                          os.path.join(WT, r'mashedmod\build\mashed_re.exe'), ROOT, '40', slot] + KNOBS, cwd=WT)
    print('[watch] %s rc=%d' % (slot, rc), flush=True)
    rc_all |= rc
sys.exit(rc_all)
