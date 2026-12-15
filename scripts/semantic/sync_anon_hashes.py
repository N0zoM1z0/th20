"""Copy each object's anonymous-namespace hash into its units' manifest entries.
usage: scripts/repo-python scripts/semantic/sync_anon_hashes.py

MSVC names a translation unit's anonymous namespace `?A0x` plus a hash of
the source path, so renaming a source changes the decorated names of its
TU-local symbols. For every unit whose object (already rebuilt) holds one
such hash and whose manifest entry names a different one, the entry's
hash is replaced. Targets and addends do not change."""
import re
from pathlib import Path

manifest = Path('config/match-units.toml')
text = manifest.read_text()
blocks = re.split(r'(?m)^(?=\[units\.)', text)
mapping = {}
for block in blocks:
    m = re.search(r'(?m)^object = "([^"]+)"', block)
    if not m or '?A0x' not in block:
        continue
    obj = Path(m.group(1))
    if not obj.is_file():
        continue
    found = set(re.findall(rb'\?A0x[0-9a-f]{8}', obj.read_bytes()))
    if len(found) != 1:
        continue
    new = found.pop().decode()
    for h in set(re.findall(r'\?A0x[0-9a-f]{8}', block)) - {new}:
        mapping.setdefault(h, set()).add(new)
mapping = {old: news.pop() for old, news in mapping.items() if len(news) == 1}
for path in [manifest] + sorted(Path('config').glob('*.csv')):
    t = path.read_text()
    u = re.sub(r'\?A0x[0-9a-f]{8}', lambda m: mapping.get(m.group(0), m.group(0)), t)
    if u != t:
        path.write_text(u)
print(f'{len(mapping)} anonymous-namespace hashes replaced: {mapping}')
