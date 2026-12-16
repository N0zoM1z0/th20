"""Fold method-only view types into their real owner class.
usage: scripts/repo-python scripts/semantic/fold_view.py VIEW=OWNER ...

For each pair: move the view's member function declarations into OWNER's class
body (data members of the view are dropped: the view overlays the owner), delete
the view definition, remove casts of receivers to the view, rename VIEW::
definitions to OWNER::, and rename the view in the manifest and ledgers
(including the struct/class type code of OWNER)."""
import re, sys
from pathlib import Path

pairs = [a.split('=', 1) for a in sys.argv[1:]]
SRC = [p for p in Path('src').iterdir() if p.suffix in ('.cpp', '.hpp', '.inc', '.inl')]


def find_block(text, pattern):
    m = re.search(pattern, text)
    if not m:
        return None
    depth, i = 1, m.end()
    while depth:
        depth += text[i] == '{'
        depth -= text[i] == '}'
        i += 1
    end = i
    if text[end:end + 1] == ';':
        end += 1
    if text[end:end + 1] == '\n':
        end += 1
    return m.start(), m.end(), i - 1, end   # start, body start, closing brace, end


def strip_cast(text, view, owner_is_ptr_target=True):
    # _cast<VIEW*>(expr) / _cast<const VIEW*>(expr) / _cast<VIEW&>(expr)
    out, pos = [], 0
    pat = re.compile(r'(?:static|reinterpret)_cast<\s*(?:const\s+)?%s\s*([*&])\s*>\(' % view)
    while True:
        m = pat.search(text, pos)
        if not m:
            out.append(text[pos:])
            return ''.join(out)
        depth, i = 1, m.end()
        while depth:
            depth += text[i] == '('
            depth -= text[i] == ')'
            i += 1
        expr = text[m.end():i - 1].strip()
        simple = re.fullmatch(r'[A-Za-z_][\w.\->\[\]()]*', expr) is not None
        out.append(text[pos:m.start()])
        out.append(expr if simple else f'({expr})')
        pos = i


kinds = {}
for view, owner in pairs:
    # Collect and remove the view definition.
    decls = None
    for p in SRC:
        t = p.read_text()
        blk = find_block(t, r'(?m)^[ \t]*(?:struct|class) %s\b[^;{]*\{' % view)
        if blk:
            s0, b0, close, end = blk
            body = t[b0:close]
            # keep function declarations and their comments; drop data members
            kept = []
            for stmt in re.findall(r'(?:[ \t]*//[^\n]*\n)*[^;{}]*\([^;{}]*\)[^;{}]*;', body):
                kept.append(stmt.rstrip())
            decls = (decls or []) + kept
            p.write_text(t[:s0] + t[end:])
    if decls is None:
        print(f'no definition for {view}'); continue
    # Insert declarations into the owner.
    for p in SRC:
        t = p.read_text()
        blk = find_block(t, r'(?m)^[ \t]*(?:struct|class) %s\b[^;{(]*\{' % owner)
        if blk:
            kinds[owner] = 'U' if re.match(r'\s*struct', t[blk[0]:blk[1]]) else 'V'
            unique = []
            for d in decls:
                if d.strip() and d.strip() not in [u.strip() for u in unique]:
                    unique.append(d)
            insert = '\n'.join('    ' + d.strip().replace('\n', '\n    ') if not d.startswith('    ') else d for d in unique)
            insert = re.sub(r'\n[ \t]+', '\n        ', insert)
            t = t[:blk[2]] + insert + '\n' + t[blk[2]:]
            p.write_text(t)
            break
    else:
        print(f'owner {owner} not found'); continue
    for p in SRC:
        t = p.read_text()
        o = t
        t = strip_cast(t, view)
        t = re.sub(r'\b%s::' % view, f'{owner}::', t)
        t = '\n'.join(l if l.lstrip().startswith('#include') else re.sub(r'\b%s\b' % view, owner, l)
                      for l in t.split('\n'))
        if t != o:
            p.write_text(t)

# Ledgers.
for path in [Path('config/match-units.toml')] + sorted(Path('config').glob('*.csv')):
    t = path.read_text()
    u = t
    for view, owner in pairs:
        u = re.sub(r'(?:(?<=[@?VU0-9])|(?<=\?\?[A-Z])|(?<=\?\?_[A-Z]))%s(?=@(?:[0-9]+@|(?:[A-Za-z_]\w*@)*th20@@))' % view, owner, u)
        u = re.sub(r'(?<=th20::)%s\b' % view, owner, u)
        u = re.sub(r'\b%s\b' % view, owner, u)
        k = kinds.get(owner, 'V')
        u = re.sub(r'[UV]%s@' % owner, f'{k}{owner}@', u)
    if u != t:
        path.write_text(u)
        print(path, sum(1 for a, b in zip(t.split('\n'), u.split('\n')) if a != b))
