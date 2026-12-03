# T2-CONTROLLED-ORIGINAL-STUDY: run race_run_states.py on an older commit (binding rate per run).
# Extracts only the inputs race_run_states.py reads (git archive into a temp dir), then runs it there.
#   py -3.12 verify/t2_study_20261203/race_run_states_at.py <rev> <out tsv>
import os, subprocess, sys, tarfile, tempfile, io

rev, out = sys.argv[1], os.path.abspath(sys.argv[2])
here = os.path.dirname(os.path.abspath(__file__))
paths = ['re/console/pc_funcs.csv', 'hooks.csv', 're/match', 're/tools/bind/state', 're/coverage/reach.tsv']
tmp = tempfile.mkdtemp(prefix='t2study_')
data = subprocess.run(['git', 'archive', '--format=tar', rev] + paths, capture_output=True, check=True).stdout
tarfile.open(fileobj=io.BytesIO(data)).extractall(tmp)
subprocess.run([sys.executable, os.path.join(here, 'race_run_states.py'), tmp, out], check=True)
print('rev', rev, 'tmp', tmp)
