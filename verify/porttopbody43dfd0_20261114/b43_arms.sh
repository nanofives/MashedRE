#!/bin/bash
# PORT-TOP-BODY-43DFD0 arms (PREREG_PORT-TOP-BODY-43DFD0.md). Call under test-slot; every launch takes mashed_lock itself.
# Kills only PIDs the tools spawn. Private root D:/MashedWT/PORT-TOP-BODY-43DFD0_root, raw data in ..._data.
#   b43_arms.sh knob <vs|ddk> <label> <timeout_s> [KEY=VALUE ...]   one knob boot (verify/porttop_20261108/knob_boot.py)
#   b43_arms.sh ro <vs|ddk> <arm>...                                  RO_ arm (run_arms.py); A4_RO_CKPT / A4_RO_WATCH from the caller
#   b43_arms.sh orig <label> [detorig.py args...]                     original, the og1 recipe (oraclegate/og_arms.sh orig) on its root
cd "$(dirname "$0")/../.."
LOCK=/c/Users/maria/Desktop/Proyectos/Mashed/.worktrees/orch-integration/re/orchestrator/mashed_lock.py
ROOT='D:\MashedWT\PORT-TOP-BODY-43DFD0_root'
D=${B43D:-D:/MashedWT/PORT-TOP-BODY-43DFD0_data}   # run 49: B43D overrides the data folder
mkdir -p $D
K=$1
if [ "$K" = orig ]; then
  L=$2; shift 2
  RAW=0x00603400-0x00603800,0x00614400-0x00614800,0x00618000-0x00618400,0x006dcc00-0x006dd400,0x00773800-0x00773c00,0x007dd000-0x007dd400,0x007f0c00-0x007f1400
  rm -rf $D/$L
  MASHED_ROOT='D:\MashedWT\RO-ORACLE-GATE_root' py -3.12 $LOCK run --label PORT-TOP-BODY-43DFD0 --     py -3.12 re/frida/detorig.py --label $L --out $D/$L --clock tick --boot --q0 0x40000000 --tick-raw $RAW --timeout ${TMO:-400}       --tick-cap ${CAP:-600} --warp-tick 300 --warp-clock 300 --normalize re/frida/warp_normalize.tsv --load-sleep-ms 0 "$@" > $D/$L.log 2>&1
  echo "[$L] exit $? $(date +%T)"
  grep -E "warp at|race anchor|ticks |=== rc|exited|agent error|error|watch" $D/$L.log | cut -c1-300 | head -20
  exit 0
fi
B=$2; shift 2
if [ "$B" = ddk ]; then EXE="$(pwd -W)/mashedmod/build/ddkobj/mashed_re_ddk.exe"; else EXE="$(pwd -W)/mashedmod/build/mashed_re.exe"; fi
if [ "$K" = knob ]; then
  L=$1; T=$2; shift 2
  KNOB_EXE="$EXE" PORTTOP_OUT=$D py -3.12 $LOCK run --label PORT-TOP-BODY-43DFD0 -- \
    py -3.12 verify/porttop_20261108/knob_boot.py $L "$ROOT" $T MASHED_WIN_POS=primary-bl "$@" > $D/$L.out 2>&1
  echo "[$L] exit $? $(date +%T)"
  grep -E "spawned|exited|TIMEOUT" $D/$L.out | head -3
  grep -E "prov-43dfd0|MASHED_PROV_43DFD0|WinMain 0x00492370|RwRasterShowRaster|FRAME_N|FATAL" $D/$L.log 2>/dev/null | cut -c1-260 | head -40
elif [ "$K" = ro ]; then
  export A4_OUT=$D A4_ROOT=D:/MashedWT/PORT-TOP-BODY-43DFD0_root A4_EXE="$EXE"
  for a in "$@"; do
    py -3.12 $LOCK run --label PORT-TOP-BODY-43DFD0 -- py -3.12 verify/savelink_20261023/run_arms.py $a > $D/$a.out 2>&1
    echo "[$a] exit $? $(date +%T)"
    grep -E "\[TRACE\] (self-test|watch)|\[REPLAY\] self-test|prov-43dfd0\] (call|self-test)" D:/MashedWT/PORT-TOP-BODY-43DFD0_root/mashed_re.log | tail -8 | cut -c1-260
    cp D:/MashedWT/PORT-TOP-BODY-43DFD0_root/mashed_re.log $D/$a.log 2>/dev/null
  done
fi
