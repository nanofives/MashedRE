"""RO-AUDIOINIT-45D460-REACH-8: catch the first access violation of a knob-on audio boot (catch_av8.py, Frida) on the VS2022
exe, with the knob set of audiotick_stops_arms.py vs_init_audio + this lineage's extra knobs. Run inside test-slot ->
mashed_lock.py run. usage: py -3.12 av_driver8.py <label> [vs|ddk]"""
import os, subprocess, sys
WT = r'C:\Users\maria\Desktop\Proyectos\Mashed\.worktrees\RO-AUDIOINIT-45D460-REACH-8'
ROOT = 'D:/MashedWT/RO-AUDIOINIT-45D460-REACH-8_root'
KNOBS = ['MASHED_WIN_POS=primary-bl', 'MASHED_DET_FRAMES=600', 'MASHED_ORIG_TOP=1', 'MASHED_OT_TIMER=1',
         'MASHED_PORTSTATE_IMAGE=1', 'MASHED_CODE_TRAP=1', 'MASHED_OT_CODEPTR=1', 'MASHED_OT_AUDIOTHREAD_STANDIN=1',
         'MASHED_ORIG_TOP_RWMOD=1', 'MASHED_OT_AUDIOINIT=1', 'MASHED_OT_AUDIOTICK=1']
label = sys.argv[1]
which = sys.argv[2] if len(sys.argv) > 2 else 'vs'
exe = os.path.join(WT, r'mashedmod\build\mashed_re.exe') if which == 'vs' else \
    os.path.join(WT, r'mashedmod\build\ddkobj\mashed_re_ddk.exe')
sys.exit(subprocess.call([sys.executable, 'verify/roaudinit_20261201/catch_av8.py', label, exe, ROOT, '40'] + KNOBS, cwd=WT))
