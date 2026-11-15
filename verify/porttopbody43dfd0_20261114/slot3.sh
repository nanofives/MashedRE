#!/bin/bash
# run 48 slot 3 (inside test-slot): step 1 reruns on the fixed head build, then step 2 knob boots / self-tests, then the replay
# pair and the walk when the knob-ON boot exits 0. Every launch takes mashed_lock (arms.sh / b43_arms.sh / the walk wrapper).
LOCK=/c/Users/maria/Desktop/Proyectos/Mashed/.worktrees/orch-integration/re/orchestrator/mashed_lock.py
W43=/c/Users/maria/Desktop/Proyectos/Mashed/.worktrees/PORT-TOP-BODY-43DFD0
D43=D:/MashedWT/PORT-TOP-BODY-43DFD0_data
FR="MASHED_ORIG_TOP=1 MASHED_RWC_CORE=1 MASHED_RWC_FRAME=1 MASHED_RWC_FRAME_N=120"
echo "== step 1"
bash D:/MashedWT/RWC-FRAME-BOOT-AV_data/arms.sh vs vs_frameN_fix $FR
bash D:/MashedWT/RWC-FRAME-BOOT-AV_data/arms.sh ddk ddk_frameN_fix $FR
echo "== step 2 knob boots"
cd $W43
B=verify/porttopbody43dfd0_20261114/b43_arms.sh
bash $B knob vs vs_off2 120 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600
bash $B knob vs vs_on2 120 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0=1
bash $B knob ddk ddk_on2 120 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0=1
bash $B knob vs selftest_on2 120 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0_SELFTEST=1
bash $B knob ddk ddk_selftest_on2 120 MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 MASHED_PROV_43DFD0_SELFTEST=1
for L in vs_on2 ddk_on2; do grep -q "returned 0 after 600 frames" $D43/$L.log 2>/dev/null && echo "[$L] PASS" || echo "[$L] FAIL"; done
if ! grep -q "returned 0 after 600 frames" $D43/vs_on2.log 2>/dev/null || ! grep -q "returned 0 after 600 frames" $D43/ddk_on2.log 2>/dev/null; then
  for b in vs ddk; do
    if [ $b = ddk ]; then E=$W43/mashedmod/build/ddkobj/mashed_re_ddk.exe; M=$W43/mashedmod/build/ddkobj/mashed_re_ddk.map
    else E=$W43/mashedmod/build/mashed_re.exe; M=$W43/mashedmod/build/mashed_re.map; fi
    CATCH_TMO=90 py -3.12 $LOCK run --label PORT-TOP-BODY-43DFD0 -- py -3.12 verify/porttopbody43dfd0_20261114/catch_av.py $E $M \
      'D:\MashedWT\PORT-TOP-BODY-43DFD0_root' $D43/av_${b}_on2.json MASHED_WIN_POS=primary-bl MASHED_ORIG_TOP=1 MASHED_DET_FRAMES=600 \
      MASHED_PROV_43DFD0=1 > $D43/av_${b}_on2.out 2>&1
    echo "[catch $b] exit $?"; head -40 $D43/av_${b}_on2.out
  done
  echo "== knob-ON still faults: replay pair and walk not run"
  exit 0
fi
echo "== step 2 replay pair (object build)"
A4_RO_CKPT=0,1,17,18,299,301,600 bash $B ro ddk RO_ROIMG-b43off RO_B43IMG-b43on
echo "== step 2 walk (VS, OFF OFF ON ON)"
py -3.12 $LOCK run --label PORT-TOP-BODY-43DFD0 -- py -3.12 verify/porttopbody43dfd0_20261114/walk.py $W43/mashedmod/build/mashed_re.exe \
  $D43/walk 'D:\MashedWT\PORT-TOP-BODY-43DFD0_root' OFF OFF ON ON
echo "== slot 3 done $(date +%T)"
