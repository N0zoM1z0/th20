"""Rename distinctive identifiers as whole words in src and the ledgers.
usage: scripts/repo-python scripts/semantic/rename_words.py TSV [--src-only]

TSV rows are `scope  old  new` (header `scope` is skipped). Use it only for
names unique across the repository (address-suffixed or `native_` names):
every whole-word occurrence outside #include lines is replaced in src, and in
config/match-units.toml and config/*.csv (decorated names delimit identifiers
with `?` and `@`, so the replacement is exact there)."""
import re, sys
from pathlib import Path

rows = [l.split('\t') for l in Path(sys.argv[1]).read_text().splitlines() if l.strip()]
mapping = {r[1].strip(): r[2].strip() for r in rows if r[0] not in ('scope', 'class')}
pat = re.compile(r'\b(%s)\b' % '|'.join(sorted(map(re.escape, mapping), key=len, reverse=True)))
files = [p for p in Path('src').iterdir() if p.suffix in ('.cpp', '.hpp', '.inc', '.inl')]
if '--src-only' not in sys.argv:
    files += [Path('config/match-units.toml')] + sorted(Path('config').glob('*.csv'))
for p in files:
    t = p.read_text()
    lines = t.split('\n')
    u = '\n'.join(l if l.lstrip().startswith('#include') else pat.sub(lambda m: mapping[m.group(1)], l)
                  for l in lines)
    if u != t:
        p.write_text(u)
        print(p)
