"""Re-check listed units: rebuild objects with stale headers, then compare.
usage: scripts/repo-python scripts/semantic/recheck_units.py UNITS_FILE LOG  (JOBS env)"""
import os, subprocess, sys, tomllib
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, 'scripts')
from project import load_toml
units = load_toml('config/match-units.toml')['units']
names = open(sys.argv[1]).read().split()
jobs = int(os.environ.get('JOBS', '12'))
env = dict(os.environ, TH20_COMPILER_SLOTS=str(jobs))
groups = {}
for n in names: groups.setdefault(units[n]['object'], []).append(n)
def cmp(n): return subprocess.run([sys.executable, 'scripts/compare-coff-function.py', '--unit', n], capture_output=True, text=True, env=env)
def run(item):
    obj, ns = item
    first = cmp(ns[0])
    if any(k in first.stdout + first.stderr for k in ('included header changed', 'source changed', 'stale or incompatible', 'No such file')):
        b = subprocess.run(['nice', '-n', '15', sys.executable, 'scripts/build.py', '--unit', ns[0]], capture_output=True, text=True, env=env)
        if b.returncode: return [(n, 'BUILD ' + (b.stdout + b.stderr)[-400:]) for n in ns]
    out = []
    for n in ns:
        r = cmp(n)
        if r.returncode: out.append((n, (r.stdout + r.stderr)[-400:]))
    return out
bad = []
with ThreadPoolExecutor(jobs) as pool:
    for res in pool.map(run, groups.items()): bad += res
with open(sys.argv[2], 'w') as log:
    for n, o in bad: log.write(f'FAIL {n}\n{o}\n')
    log.write(f'DONE ok={len(names)-len(bad)} bad={len(bad)}\n')
