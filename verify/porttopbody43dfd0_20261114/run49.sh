#!/bin/bash
# PORT-TOP-BODY-43DFD0-AV run 49 batch. Call under test-slot (outside); every launch takes mashed_lock itself (inside).
# Kills only PIDs the tools spawn. Raw data: D:/MashedWT/PORT-TOP-BODY-43DFD0_data/r49.
#   run49.sh [legs]   legs = any of: self frame ro orig walk frameT origi (default: the first five, in that order)
cd "$(dirname "$0")/../.."
export B43D=D:/MashedWT/PORT-TOP-BODY-43DFD0_data/r49
mkdir -p $B43D
S=verify/porttopbody43dfd0_20261114/b43_arms.sh
LOCK=/c/Users/maria/Desktop/Proyectos/Mashed/.worktrees/orch-integration/re/orchestrator/mashed_lock.py
LEGS="${*:-self frame ro orig walk}"
FR="MASHED_ORIG_TOP=1 MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1 MASHED_RWC_FRAME_N=120"
for leg in $LEGS; do
  echo "=== leg $leg $(date +%T)"
  case $leg in
    self)   # (0) L-165 (a): the self-test after MainLoopInit, both builds
      bash $S knob vs selftest49 300 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0_SELFTEST=1
      bash $S knob ddk ddk_selftest49 300 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0_SELFTEST=1 ;;
    frame)  # (1) frame route, knob off and on, both builds
      bash $S knob vs vs_frameN49 300 $FR
      bash $S knob vs vs_b43N49 300 $FR MASHED_PROV_43DFD0=1
      bash $S knob ddk ddk_frameN49 300 $FR
      bash $S knob ddk ddk_b43N49 300 $FR MASHED_PROV_43DFD0=1 ;;
    ro)     # (2) replay pair, object build, write watch on 0x0067f0b8
      A4_RO_CKPT=0,1,16,17,18,299,301,600 A4_RO_WATCH=0x0067f0b8 bash $S ro ddk RO_ROIMG-b43off RO_B43IMG-b43on ;;
    orig)   # (2) the original on the og1 recipe with the same write watch
      bash $S orig og1w49 --ckpt-ticks 0,1,16,17,18,299,301,600 --watch 0x0067f0b8 ;;
    frameT) # (1b) frame route with MASHED_OT_TIMER=1 (0x00493480 writes DAT_007f1004; 0.000000 without it)
      bash $S knob vs vs_frameNT49 300 $FR MASHED_OT_TIMER=1
      bash $S knob vs vs_b43NT49 300 $FR MASHED_OT_TIMER=1 MASHED_PROV_43DFD0=1
      bash $S knob ddk ddk_frameNT49 300 $FR MASHED_OT_TIMER=1
      bash $S knob ddk ddk_b43NT49 300 $FR MASHED_OT_TIMER=1 MASHED_PROV_43DFD0=1 ;;
    origi)  # (2b) the og1 recipe with the watch armed at the PE entry (--watch-from install), so ticks before the warp count
      bash $S orig og1wi49 --ckpt-ticks 0,1,16,17,18,299,301,600 --watch 0x0067f0b8 --watch-from install ;;
    count)  # (1c) frame route + OT timer + knob: Frida call counts of the bound callees 0x0043d2a0 / 0x004325c0 (from the body)
      for b in vs ddk; do
        if [ $b = ddk ]; then X=mashedmod/build/ddkobj/mashed_re_ddk; else X=mashedmod/build/mashed_re; fi
        CATCH_TMO=60 CATCH_COUNT=_Prov_0043d2a0,_MenuAnimTickTwin,_ProvBody_0043dfd0 CATCH_CALLER=_ProvBody_0043dfd0 \
          py -3.12 $LOCK run --label PORT-TOP-BODY-43DFD0 -- py -3.12 verify/porttopbody43dfd0_20261114/catch_av.py \
          "$(pwd -W)/$X.exe" $X.map 'D:\MashedWT\PORT-TOP-BODY-43DFD0_root' $B43D/count_${b}_b43NT49.json \
          MASHED_WIN_POS=primary-bl $FR MASHED_OT_TIMER=1 MASHED_PROV_43DFD0=1 > $B43D/count_${b}_b43NT49.out 2>&1
        echo "[count_$b] exit $? $(date +%T)"; grep -E "^counts|detached|^exit" $B43D/count_${b}_b43NT49.out
      done ;;
    walk)   # (3) menu walk, the OT timer on (OFFT/ONT) so DAT_007f1004 advances
      WALK_TMO=300 py -3.12 $LOCK run --label PORT-TOP-BODY-43DFD0 -- \
        py -3.12 verify/porttopbody43dfd0_20261114/walk.py "$(pwd -W)/mashedmod/build/mashed_re.exe" $B43D/walk49 \
        'D:\MashedWT\PORT-TOP-BODY-43DFD0_root' OFFT OFFT ONT ONT ;;
  esac
done
echo "=== done $(date +%T)"
