#!/usr/bin/env bash
# RWC-NULL-DESTROY-GUARD original-side runs. test-slot outside, mashed_lock inside (WORKER_RULES).
# usage: bash verify/rwcnulldestroy_20261116/run_census.sh <tag> [call0_rva]
set -u
TAG=$1; CALL0=${2:-}
O=C:/Users/maria/Desktop/Proyectos/Mashed/.worktrees/orch-integration
D=D:/MashedWT/RWC-NULL-DESTROY-GUARD_data
test-slot py -3.12 $O/re/orchestrator/mashed_lock.py run --label RWC-NULL-DESTROY-GUARD -- \
  py -3.12 verify/rwcnulldestroy_20261116/orig_destroy_census.py \
  'D:\MashedWT\RWC-NULL-DESTROY-GUARD_root\original\MASHED.exe' $D/census_$TAG.txt 25 $CALL0
