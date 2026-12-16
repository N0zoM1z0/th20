"""Drop the address suffix from identifiers whose base name is free.
usage: scripts/repo-python scripts/semantic/drop_address_suffix.py [--dry-run] [--exclude REGEX]

An identifier `name_4217c0` becomes `name` when `name` is not used anywhere in
src (as a whole word) and no other suffixed identifier shares the base.
Sources are edited outside string literals and #include lines; the manifest
and ledgers are edited as whole words (decorated names delimit identifiers
with '?' and '@', so the rename is exact there too)."""
import re, sys
from pathlib import Path
Path('build/semantic').mkdir(parents=True, exist_ok=True)

dry = '--dry-run' in sys.argv
exclude = None
if '--exclude' in sys.argv:
    exclude = re.compile(sys.argv[sys.argv.index('--exclude') + 1])
SRC = [p for p in Path('src').iterdir() if p.suffix in ('.cpp', '.hpp', '.inc', '.inl')]
STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')
ID = re.compile(r'\b([a-z][a-z0-9]*(?:_[a-z0-9]+)*?)_(?:00)?([45][0-9a-f]{5})\b')
KEYWORDS = {'auto', 'bool', 'break', 'case', 'char', 'class', 'const', 'continue', 'default', 'delete',
            'do', 'double', 'else', 'enum', 'float', 'for', 'goto', 'if', 'int', 'long', 'new', 'operator',
            'private', 'public', 'register', 'return', 'short', 'signed', 'sizeof', 'static', 'struct',
            'switch', 'template', 'this', 'throw', 'try', 'typedef', 'union', 'unsigned', 'using', 'virtual',
            'void', 'volatile', 'while', 'value', 'index', 'data', 'size', 'count'}

texts = {p: p.read_text() for p in SRC}
code_words = set()
suffixed = {}
for p, t in texts.items():
    for line in t.split('\n'):
        if line.lstrip().startswith('#include'):
            continue
        line = STRING.sub('""', line)
        line = re.sub(r'//.*', '', line)
        code_words.update(re.findall(r'\b[A-Za-z_]\w*\b', line))
        for m in ID.finditer(line):
            name = m.group(0)
            if name.startswith('native_'):
                continue
            suffixed.setdefault(m.group(1), set()).add(name)
renames = {}
for base, names in suffixed.items():
    if len(names) != 1 or base in code_words or base in KEYWORDS or len(base) < 4:
        continue
    name = next(iter(names))
    if exclude and exclude.search(name):
        continue
    renames[name] = base
print(f'{len(renames)} renames; skipped bases: '
      f'{sum(1 for b, n in suffixed.items() if len(n) > 1 or b in code_words or b in KEYWORDS or len(b) < 4)}')
if dry:
    for a, b in sorted(renames.items()):
        print(f'  {a} -> {b}')
    sys.exit(0)
pattern = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(renames, key=len, reverse=True))))


def edit_code(text):
    out = []
    for line in text.split('\n'):
        if line.lstrip().startswith('#include'):
            out.append(line)
            continue
        pieces, last = [], 0
        for m in STRING.finditer(line):
            pieces.append(pattern.sub(lambda x: renames[x.group(1)], line[last:m.start()]))
            pieces.append(m.group(0))
            last = m.end()
        pieces.append(pattern.sub(lambda x: renames[x.group(1)], line[last:]))
        out.append(''.join(pieces))
    return '\n'.join(out)


for p, t in texts.items():
    u = edit_code(t)
    if u != t:
        p.write_text(u)
for path in [Path('config/match-units.toml')] + sorted(Path('config').glob('*.csv')):
    t = path.read_text()
    u = pattern.sub(lambda x: renames[x.group(1)], t)
    if u != t:
        path.write_text(u)
Path('build/semantic/suffix-renames.txt').write_text(''.join(f'{a} {b}\n' for a, b in sorted(renames.items())))
