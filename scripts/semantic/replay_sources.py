"""Per-object cold build + strict compare for a source list; continue past failures.
Objects run in parallel (JOBS env, default 6) with that many compiler slots.
usage: scripts/repo-python scripts/semantic/replay_sources.py SOURCES_FILE LOG"""
import os, subprocess, sys, tomllib, threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parents[1]
jobs = int(os.environ.get('JOBS', '6'))
env = dict(os.environ, TH20_COMPILER_SLOTS=str(jobs))
sources = set(Path(sys.argv[1]).read_text().split())
log = open(sys.argv[2], 'w', buffering=1)
lock = threading.Lock()
units = tomllib.loads((ROOT/'config/match-units.toml').read_text())['units']
units = {k: v for k, v in units.items() if v['source'] in sources}
subprocess.run([sys.executable, 'scripts/build.py', '--check'], cwd=ROOT, check=True, env=env)
groups = {}
for name, unit in units.items():
    groups.setdefault((unit['source'], unit['object'], tuple(unit['profile'])), []).append(name)
totals = {'ok': 0, 'bad': 0}


def run(item):
    (source, _, _), names = item
    out = []
    ok = bad = 0
    r = subprocess.run(['nice', '-n', '15', sys.executable, 'scripts/build.py', '--unit', names[0]],
                       cwd=ROOT, capture_output=True, text=True, env=env)
    if r.returncode:
        out.append(f'BUILD-FAIL {names[0]} {source}\n{r.stdout[-800:]}{r.stderr[-800:]}\n')
        bad = len(names)
    else:
        for name in names:
            r = subprocess.run([sys.executable, 'scripts/compare-coff-function.py', '--unit', name],
                               cwd=ROOT, capture_output=True, text=True, env=env)
            if r.returncode == 0:
                ok += 1; out.append(r.stdout)
            else:
                bad += 1; out.append(f'FAIL {name} {source}\n{r.stdout[-600:]}{r.stderr[-600:]}\n')
    with lock:
        log.write(''.join(out))
        totals['ok'] += ok; totals['bad'] += bad


with ThreadPoolExecutor(jobs) as pool:
    list(pool.map(run, groups.items()))
log.write(f'DONE ok={totals["ok"]} bad={totals["bad"]} objects={len(groups)}\n')
