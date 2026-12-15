"""Rename source files and update every reference to them.
usage: scripts/repo-python scripts/semantic/rename_files.py MAP.tsv

MAP rows are `old_stem  new_stem` (lines starting with # are ignored). Each
src/old_stem.* file becomes src/new_stem.* with git mv (an existing target
is an error), `#include "old_stem.ext"` lines in src follow, and
`src/old_stem.ext` paths in config/match-units.toml and config/*.csv are
rewritten. Object paths are left alone: they name build products, not
sources. Anonymous-namespace symbols of a renamed source get a new
`?A0x........` hash; sync them after the rebuild with sync_anon_hashes.py."""
import re, subprocess, sys
from pathlib import Path

rows = [l.split('\t') for l in Path(sys.argv[1]).read_text().splitlines()
        if l.strip() and not l.startswith('#')]
moves = {}
for old, new in rows:
    for p in sorted(Path('src').glob(old + '.*')):
        if p.name.split('.', 1)[0] != old:
            continue
        ext = p.name.split('.', 1)[1]
        target = Path('src') / f'{new}.{ext}'
        if target.exists() or target.name in moves.values():
            sys.exit(f'target exists: {target}')
        moves[p.name] = target.name
for old, new in moves.items():
    subprocess.run(['git', 'mv', f'src/{old}', f'src/{new}'], check=True)
pattern = re.compile(r'(#include\s+")(%s)(")' % '|'.join(map(re.escape, moves)))
for p in Path('src').iterdir():
    if p.suffix not in ('.cpp', '.hpp', '.inc', '.inl'):
        continue
    t = p.read_text()
    u = pattern.sub(lambda m: m.group(1) + moves[m.group(2)] + m.group(3), t)
    if u != t:
        p.write_text(u)
path_pattern = re.compile(r'src/(%s)\b' % '|'.join(map(re.escape, moves)))
for p in [Path('config/match-units.toml')] + sorted(Path('config').glob('*.csv')):
    t = p.read_text()
    u = path_pattern.sub(lambda m: 'src/' + moves[m.group(1)], t)
    if u != t:
        p.write_text(u)
print(f'{len(moves)} files renamed')
