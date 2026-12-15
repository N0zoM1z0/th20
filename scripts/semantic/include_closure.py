"""usage: scripts/repo-python scripts/semantic/include_closure.py HEADER.hpp... > sources.txt
Manifest sources whose captured receipt headers (or include graph, when no
receipt exists) contain any of the given headers."""
import json, re, sys, tomllib
from pathlib import Path
heads = [h.split('/')[-1] for h in sys.argv[1:]]
units = tomllib.loads(Path('config/match-units.toml').read_text())['units']
objs = {}
for u in units.values(): objs.setdefault(u['object'], set()).add(u['source'])
inc = {}
def incs(p):
    if p in inc: return inc[p]
    inc[p] = set()
    try: t = Path(p).read_text(errors='ignore')
    except OSError: return inc[p]
    for h in re.findall(r'#\s*include\s*"([^"]+)"', t):
        for c in (Path(p).parent / h, Path('src') / h):
            if c.exists(): inc[p].add(str(c)); break
    out = set(inc[p])
    for q in list(inc[p]): out |= incs(q)
    inc[p] = out; return out
hit = set()
for o, srcs in objs.items():
    r = Path(o).with_suffix('.receipt.json')
    if r.exists():
        if any(k.split('/')[-1] in heads for k in json.loads(r.read_text())['headers']): hit |= srcs
    else:
        for s in srcs:
            if any(x.split('/')[-1] in heads for x in incs(s)): hit.add(s)
print('\n'.join(sorted(hit)))
