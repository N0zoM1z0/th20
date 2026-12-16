"""Compare every manifest unit (objects must already be built). JOBS env.
usage: scripts/repo-python scripts/semantic/compare_all_units.py LOG"""
import os, subprocess, sys, tomllib
from concurrent.futures import ThreadPoolExecutor
units = tomllib.load(open('config/match-units.toml', 'rb'))['units']
def run(name):
    r = subprocess.run([sys.executable, 'scripts/compare-coff-function.py', '--unit', name], capture_output=True, text=True)
    return name, r.returncode, (r.stdout + r.stderr)[-500:]
bad = []
with ThreadPoolExecutor(int(os.environ.get('JOBS', '12'))) as pool:
    for name, code, out in pool.map(run, units):
        if code: bad.append((name, out))
with open(sys.argv[1], 'w') as log:
    for name, out in bad: log.write(f'FAIL {name}\n{out}\n')
    log.write(f'DONE ok={len(units)-len(bad)} bad={len(bad)}\n')
