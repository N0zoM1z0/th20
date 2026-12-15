"""Apply class-scoped member renames from TSV proposals.
usage: scripts/repo-python scripts/semantic/apply_names.py TSV... [--dry-run]

Rows are `class  old  new  rung  evidence`. A name declared in exactly one
class body anywhere in src (and not otherwise declared) is replaced as a
whole word everywhere outside string literals and #include lines. A name
declared in several classes is renamed only in the owner's declaration and
listed in build/semantic/scoped-renames.tsv for the compile-error-driven
pass (scripts/semantic/fix_member_errors.py). Methods are renamed in the
manifest and ledgers through their decorated and qualified names."""
import csv, re, sys
from pathlib import Path
Path('build/semantic').mkdir(parents=True, exist_ok=True)

dry = '--dry-run' in sys.argv
tsvs = [a for a in sys.argv[1:] if a != '--dry-run']
SRC = [p for p in Path('src').iterdir() if p.suffix in ('.cpp', '.hpp', '.inc', '.inl')]
STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')
texts = {p: p.read_text() for p in SRC}


def class_bodies():
    out = {}
    for p, t in texts.items():
        for m in re.finditer(r'(?m)^[ \t]*(?:class|struct|union)\s+(\w+)[^;{(]*\{', t):
            depth, i = 1, m.end()
            while depth and i < len(t):
                depth += t[i] == '{'
                depth -= t[i] == '}'
                i += 1
            out.setdefault(m.group(1), []).append((p, m.end(), i - 1))
    return out


bodies = class_bodies()
declared_in = {}
for cls, spans in bodies.items():
    for p, a, b in spans:
        for w in set(re.findall(r'\b[A-Za-z_]\w*\b', texts[p][a:b])):
            declared_in.setdefault(w, set()).add(cls)

rows = []
for tsv in tsvs:
    with open(tsv) as f:
        for r in csv.reader(f, delimiter='\t'):
            if len(r) < 3 or r[0] == 'class':
                continue
            rows.append((r[0].strip(), r[1].strip().removesuffix('()'), r[2].strip().removesuffix('()')))

olds = {(c, o) for c, o, n in rows}
deferred = [(c, o, n) for c, o, n in rows if (c, n) in olds]
rows = [r for r in rows if r not in deferred]
Path('build/semantic/deferred.tsv').write_text(''.join(f'{c}\t{o}\t{n}\n' for c, o, n in deferred))
print(f'{len(deferred)} rows deferred to a later round (their new name is renamed away first)')
global_renames, scoped = {}, []
for cls, old, new in rows:
    if cls not in bodies:
        print(f'skip: class {cls} not found ({old})')
        continue
    owners = declared_in.get(old, set())
    if cls not in owners:
        print(f'skip: {old} not declared in {cls}')
        continue
    clash = declared_in.get(new, set())
    if cls in clash:
        print(f'skip: {new} already declared in {cls}')
        continue
    if owners == {cls}:
        if old in global_renames and global_renames[old] != new:
            print(f'skip: conflicting proposals for {old}')
            continue
        global_renames[old] = new
    else:
        scoped.append((cls, old, new))

print(f'{len(global_renames)} global, {len(scoped)} scoped renames')
if dry:
    sys.exit(0)


def edit_code(text, mapping):
    if not mapping:
        return text
    pat = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(mapping, key=len, reverse=True))))
    out = []
    for line in text.split('\n'):
        if line.lstrip().startswith('#include'):
            out.append(line)
            continue
        pieces, last = [], 0
        for m in STRING.finditer(line):
            pieces.append(pat.sub(lambda x: mapping[x.group(1)], line[last:m.start()]))
            pieces.append(m.group(0))
            last = m.end()
        pieces.append(pat.sub(lambda x: mapping[x.group(1)], line[last:]))
        out.append(''.join(pieces))
    return '\n'.join(out)


for p in SRC:
    t = texts[p]
    u = edit_code(t, global_renames)
    texts[p] = u
# Scoped: rename only inside the owner's class body declarations.
for cls, old, new in scoped:
    for p, a, b in class_bodies()[cls] if False else bodies[cls]:
        pass
for cls, old, new in scoped:
    for p in SRC:
        t = texts[p]
        for m in re.finditer(r'(?m)^[ \t]*(?:class|struct|union)\s+%s\b[^;{(]*\{' % cls, t):
            depth, i = 1, m.end()
            while depth and i < len(t):
                depth += t[i] == '{'
                depth -= t[i] == '}'
                i += 1
            body = re.sub(r'\b%s\b' % old, new, t[m.end():i - 1])
            t = t[:m.end()] + body + t[i - 1:]
        texts[p] = t
for p in SRC:
    if texts[p] != p.read_text():
        p.write_text(texts[p])

# Ledgers: methods appear as ?old@Class@ and Class::old.
renames_all = [(c, o, n) for c, o, n in rows if (o in global_renames and global_renames[o] == n) or (c, o, n) in scoped]
for path in [Path('config/match-units.toml')] + sorted(Path('config').glob('*.csv')):
    t = path.read_text()
    u = t
    for cls, old, new in renames_all:
        u = re.sub(r'(?<=[?@])%s(?=@%s@)' % (re.escape(old), re.escape(cls)), new, u)
        u = re.sub(r'\b%s::%s\b' % (re.escape(cls), re.escape(old)), f'{cls}::{new}', u)
    if u != t:
        path.write_text(u)
Path('build/semantic/scoped-renames.tsv').write_text(''.join(f'{c}\t{o}\t{n}\n' for c, o, n in scoped))
