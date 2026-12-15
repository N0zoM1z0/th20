"""Adopt compiler-produced decorated names for renamed symbols.
usage: scripts/repo-python scripts/semantic/sync_names.py COMPARE_LOG PATTERN...

After a rename the manifest can hold a decorated name whose back-references
or scope spelling differ from what MSVC now emits. For each comparison
failure whose expected name matches one of the regex PATTERNs (the renamed
classes), take the name the rebuilt object actually has. Only the symbol
label changes; manifest targets and addends are untouched, so the address
identity check still decides exactness."""
import re, sys
from pathlib import Path

log = Path(sys.argv[1]).read_text()
patterns = [re.compile(p) for p in sys.argv[2:]]
mapping = {}
for actual, expected in re.findall(r"actual='([^']*)' expected='([^']*)'", log):
    if any(p.search(expected) for p in patterns):
        mapping[expected] = actual
manifest = Path('config/match-units.toml')
text = manifest.read_text()
for old, new in mapping.items():
    text = text.replace(f'"{old}"', f'"{new}"')
manifest.write_text(text)
for path in sorted(Path('config').glob('*.csv')):
    t = path.read_text()
    u = t
    for old, new in mapping.items():
        u = u.replace(old, new)
    if u != t:
        path.write_text(u)
for old, new in mapping.items():
    print(f'{old}\n  -> {new}')
