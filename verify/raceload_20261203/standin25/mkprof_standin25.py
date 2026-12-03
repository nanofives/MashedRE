"""STANDIN-CLASS-25 (run 63): write state/standin25/profile.json from the gates profile (data only, rule 1).

Roots = the c4=match boot pieces and piz FS pieces of PLACEHOLDERS_followup.md section C @ b785429ad. Full closure
(no roots_only_reason): a matched callee binds, a callee with no body is a named stop. One-shot helper, kept as record.
"""
import json
import pathlib

here = pathlib.Path(__file__).resolve().parents[3] / 're' / 'tools' / 'bind' / 'state'
p = json.loads((here / 'gates' / 'profile.json').read_text(encoding='utf-8'))
TAG = 'STANDIN-CLASS-25'
p['_doc'] = ('Profile standin25 (STANDIN-CLASS-25, run 63, 2026-12-03): the c4=match bodies of the pre-anchor hand stand-ins '
             '(boot pieces and piz FS, verify/raceload_20261203/placeholders/PLACEHOLDERS_followup.md section C @ b785429ad). '
             'Roots in roots.txt, full closure. The bound bodies run only where Match/PortTop_00402750_Pieces.cpp (and the other '
             'callers) select them; the hand stand-ins stay the default.')
p['selftest_order'] = 7
p['own_mark'] = '// STANDIN-CLASS-25 (2026-12-03): exe-only port body'
p['own_tag'] = TAG
p['bindings_tag'] = TAG
p.pop('roots_only_reason', None)
p.pop('_c_emit', None)
p.pop('_static_stop', None)
p['stop_prefix'] = 'PortTop_SCStop_'
p['stop_file'] = 'Match/PortTop_StandinStops.cpp'
subst = []
for a, b in p['stops_subst']:
    b = (b.replace('BIND-GATES-ALLKNOBS', TAG).replace('MASHED_OT_GT_STOPS', 'MASHED_OT_SC_STOPS')
          .replace('PortTop_GT_StopHits', 'PortTop_SC_StopHits').replace('PortTop_GTStop_', 'PortTop_SCStop_')
          .replace('all-knobs gate roots', 'stand-in roots').replace('gate-root stop', 'stand-in root stop')
          .replace('--profile gates', '--profile standin25'))
    subst.append([a, b])
p['stops_subst'] = subst
p['hdr'] = [
    '%(mark)s of rva 0x%(rva)s = %(src)s',
    '// (%(ev)s). Reached on the exe only under MASHED_ORIG_TOP, where the caller selects the matched body over its hand',
    '// stand-in (re/tools/bind/porttop_bind.py --profile standin25). Callees bind to exe bodies by name; a callee with no',
    '// matched or admitted body is a named stop (Match/PortTop_StandinStops.cpp).',
]
p['allow_text'] = ('%(step)s (L-111 (a), L-126), %(date)s: the matched body runs only on MASHED_ORIG_TOP where its caller '
                   'selects it over the hand stand-in (%(tool)s); deleted at the ORIG_TOP flip. Evidence: %(evidence)s.')
p['allow_default'] = {'step': TAG, 'date': '2026-12-03',
                      'evidence': 'verify/raceload_20261203/standin25/RESULT_STANDIN-CLASS-25.md',
                      'tool': 're/tools/bind/porttop_bind.py --profile standin25'}
out = here / 'standin25'
out.mkdir(exist_ok=True)
(out / 'profile.json').write_text(json.dumps(p, indent=2) + '\n', encoding='utf-8')
print('wrote', out / 'profile.json')
