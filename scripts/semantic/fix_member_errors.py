"""Finish class-scoped member renames by following compiler errors.
usage: scripts/repo-python scripts/semantic/fix_member_errors.py SCOPED_TSV [JOBS]

For every source mentioning an old name, compile it (unit sources through
build.py, others with the game profile) and read the full diagnostics.
Errors that a renamed member is not a member of its class, is undeclared
inside one of the class's member functions, or is an illegal member
initializer are fixed by renaming the word on the reported line. Repeats
until no such error remains or nothing changes."""
import importlib.util, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, 'scripts')
from project import load_toml

rows = [l.split('\t') for l in Path(sys.argv[1]).read_text().splitlines() if l.strip()]
jobs = int(sys.argv[2]) if len(sys.argv) > 2 else 12
by_old = {}
for cls, old, new in rows:
    by_old.setdefault(old, []).append((cls, new))
spec = importlib.util.spec_from_file_location('bg', 'scripts/build-game.py')
bg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bg)
units = load_toml('config/match-units.toml')['units']
first_unit = {}
for name, u in units.items():
    first_unit.setdefault(u['source'], name)
import os
env = dict(os.environ, TH20_COMPILER_SLOTS=str(jobs))
word = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, by_old)))


def compile_source(src):
    if src in first_unit:
        cmd = ['nice', '-n', '15', sys.executable, 'scripts/build.py', '--unit', first_unit[src]]
    else:
        out = f'build/game/extra/{Path(src).stem}.obj'
        cmd = ['nice', '-n', '15', 'scripts/compile-probe.sh', src, out, *bg.GAME_PROFILE]
    r = subprocess.run(cmd, capture_output=True, text=True, env=env)
    return src, r.returncode, r.stdout + r.stderr


SRC_TEXT = '\n'.join(q.read_text() for q in Path('src').iterdir() if q.suffix in ('.cpp', '.hpp', '.inc', '.inl'))
BASES = {}
for m in re.finditer(r'(?:class|struct)\s+(\w+)(?:\s+final)?\s*:\s*([^{;]+)\{', SRC_TEXT):
    BASES.setdefault(m.group(1), set()).update(re.findall(r'(?:public|private|protected)?\s*(?:th20::)?(\w+)(?:<[^>]*>)?\s*(?:,|$)', m.group(2).strip()))


def ancestry(cls):
    seen, todo = [], [cls]
    while todo:
        c = todo.pop(0)
        if c and c not in seen:
            seen.append(c)
            todo.extend(sorted(BASES.get(c, ())))
    return seen


def pick(cands, cls):
    for c in ancestry(cls):
        choice = [n for k, n in cands if k == c]
        if choice:
            return choice
    return []


def owner_at(path, line_no):
    lines = Path(path).read_text().split('\n')[:line_no]
    m = re.search(r'\b(\w+)::~?\w+\s*\(', lines[-1]) if lines else None
    if m and not lines[-1].lstrip().startswith(('//', 'return', 'if', 'while')):
        return m.group(1)
    for l in reversed(lines):
        m = re.search(r'\b(\w+)::~?\w+\s*\([^;]*$', l)
        if m and not l.lstrip().startswith(('//', 'return', 'if', 'while')):
            return m.group(1)
    return None


for iteration in range(6):
    sources = sorted({str(p) for p in Path('src').glob('*.cpp')
                      if str(p) not in bg.EXCLUDED_SOURCES and word.search(p.read_text())})
    print(f'iteration {iteration}: {len(sources)} sources mention old names', flush=True)
    with ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(compile_source, sources))
    fixes = {}
    overrides = set()
    Path('build/semantic/fix-errors.txt').write_text(''.join(
        l + '\n' for src, code, out in results if code for l in out.splitlines() if ': error ' in l))
    other = 0
    for src, code, out in results:
        if code == 0:
            continue
        for m in re.finditer(r"([A-Za-z]:\\[^\n(]+|src/[^\n(]+)\((\d+)\): error (C\d+): ([^\n]*)", out):
            path = 'src/' + m.group(1).replace('\\', '/').split('/src/')[-1] if '\\' in m.group(1) else m.group(1)
            line, code_, msg = int(m.group(2)), m.group(3), m.group(4)
            mm = re.match(r"'(\w+)': (?:is not a member of '(?:\w+::)*(\w+)'|undeclared identifier|identifier not found)", msg) \
                or re.match(r"'(?:th20::)?(\w+)': illegal member initialization: '(\w+)'", msg)
            if not mm and code_ == 'C3668':
                mo = re.match(r"'(?:th20::)?(\w+)::(\w+)': method with override", msg)
                if mo and mo.group(2) in by_old and len(by_old[mo.group(2)]) == 1:
                    derived, old = mo.group(1), mo.group(2)
                    overrides.add((derived, old, by_old[old][0][1]))
                    continue
            if not mm:
                # Undeclared implicit-this members often surface as syntax errors.
                cls = owner_at(path, line)
                text_line = Path(path).read_text().split('\n')[line - 1] if Path(path).exists() else ''
                hit = False
                for old, cands in by_old.items():
                    if re.search(r'(?<![.>\w])%s\b' % re.escape(old), text_line):
                        choice = pick(cands, cls)
                        if choice:
                            fixes.setdefault(path, {}).setdefault(line, {})[old] = choice[0]
                            hit = True
                if not hit:
                    other += 1
                continue
            if 'illegal member initialization' in msg:
                cls, old = mm.group(1), mm.group(2)
            else:
                old, cls = mm.group(1), mm.group(2) if mm.lastindex and mm.lastindex >= 2 else None
            if old not in by_old:
                other += 1
                continue
            cands = by_old[old]
            if cls is None:
                cls = owner_at(path, line)
            choice = pick(cands, cls) or ([cands[0][1]] if len(cands) == 1 else [])
            if not choice:
                other += 1
                continue
            fixes.setdefault(path, {}).setdefault(line, {})[old] = choice[0]
    for derived, old, new in overrides:
        for q in Path('src').iterdir():
            if q.suffix not in ('.cpp', '.hpp', '.inc', '.inl'):
                continue
            t = q.read_text()
            u = re.sub(r'\b%s::%s\b' % (derived, old), f'{derived}::{new}', t)
            m = re.search(r'(?m)^[ \t]*(?:class|struct)\s+%s\b[^;{(]*\{' % derived, u)
            if m:
                depth, i = 1, m.end()
                while depth and i < len(u):
                    depth += u[i] == '{'
                    depth -= u[i] == '}'
                    i += 1
                u = u[:m.end()] + re.sub(r'\b%s\b' % old, new, u[m.end():i - 1]) + u[i - 1:]
            if u != t:
                q.write_text(u)
    if overrides:
        print(f'  renamed {len(overrides)} overrides')
    if not fixes and not overrides:
        print(f'no fixable errors left ({other} other errors)')
        break
    n = 0
    for path, lines in fixes.items():
        p = Path(path)
        text = p.read_text().split('\n')
        for line, mapping in lines.items():
            before = text[line - 1]
            for old, new in mapping.items():
                text[line - 1] = re.sub(r'\b%s\b' % re.escape(old), new, text[line - 1])
            n += before != text[line - 1]
        p.write_text('\n'.join(text))
    print(f'  fixed {n} lines in {len(fixes)} files; {other} other errors', flush=True)
    if not n and not overrides:
        break
