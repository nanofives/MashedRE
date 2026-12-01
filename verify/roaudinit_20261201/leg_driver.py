"""RO-AUDIOINIT-45D460-REACH-7: round-4 legs in one lock hold: trace_tab.py on the VS2022 exe (call counts of the bodies this
row bound, the 0x005a6d90 table entries, counts at the STOP's ExitProcess), then watch_driver.py (the --watch-write leg).
Run inside test-slot -> mashed_lock.py run. usage: py -3.12 leg_driver.py"""
import os, subprocess, sys
WT = r'C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RO-AUDIOINIT-45D460-REACH-7'
ROOT = 'D:/MashedWT/RO-AUDIOINIT-45D460-REACH-7_root'
KNOBS = ['MASHED_WIN_POS=primary-bl', 'MASHED_DET_FRAMES=600', 'MASHED_ORIG_TOP=1', 'MASHED_OT_TIMER=1',
         'MASHED_PORTSTATE_IMAGE=1', 'MASHED_CODE_TRAP=1', 'MASHED_OT_CODEPTR=1', 'MASHED_OT_AUDIOTHREAD_STANDIN=1',
         'MASHED_ORIG_TOP_RWMOD=1', 'MASHED_OT_AUDIOINIT=1', 'MASHED_OT_AUDIOTICK=1']
SYMS = ('PortTop_Bound_005c70d0,PortTop_Bound_005c6b60,PortTop_Bound_005c7700,PortTop_Bound_005bb800,'
        'PortTop_Bound_005bb750,PortTop_Bound_005c8050,PortTop_Bound_005c78c0,PortTop_Bound_00466b50')
rc = subprocess.call([sys.executable, 'verify/roaudinit_20261201/trace_tab.py', 'vs4',
                      os.path.join(WT, r'mashedmod\build\mashed_re.exe'), os.path.join(WT, r'mashedmod\build\mashed_re.map'),
                      ROOT, '40', SYMS] + KNOBS, cwd=WT)
print('[legs] trace rc=%d' % rc, flush=True)
rc |= subprocess.call([sys.executable, 'verify/roaudinit_20261201/watch_driver.py'], cwd=WT)
print('[legs] watch done', flush=True)
sys.exit(rc)
