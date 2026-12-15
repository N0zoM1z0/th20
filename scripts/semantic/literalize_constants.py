"""usage: scripts/repo-python scripts/semantic/literalize_constants.py TABLE LOG FILE...
Replace extern float/double constants with literals in each source file, move
the file's manifest relocations to the compiler's __real@ symbols, replay the
file's units and keep the change only when every unit stays exact."""
import os, re, struct, subprocess, sys, threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

table_path, log_path, *files = sys.argv[1:]
table = {}
for line in open(table_path):
    name, typ, value, *_ = line.split()
    table[name] = (typ, value)


def literal(typ, value):
    if not re.fullmatch(r'-?[0-9.]+(e-?[0-9]+)?f?', value):
        return value  # an expression such as playfield::height
    v = float(value.rstrip('f'))
    if typ == 'float':
        bits = struct.unpack('<I', struct.pack('<f', v))[0]
        for digits in range(1, 18):
            text = f'{v:.{digits}g}'
            if struct.unpack('<I', struct.pack('<f', float(text)))[0] == bits:
                break
        if 'e' not in text and '.' not in text:
            text += '.0'
        text += 'f'
        real = f'__real@{bits:08x}'
    else:
        text = repr(v)
        if 'e' not in text and '.' not in text:
            text += '.0'
        real = f'__real@{struct.unpack("<Q", struct.pack("<d", v))[0]:016x}'
    if text.startswith('-'):
        text = f'({text})'
    return text, real


manifest = Path('config/match-units.toml')
log = open(log_path, 'a', buffering=1)
mlock = threading.Lock()
JOBS = int(os.environ.get('JOBS', '6'))
env = dict(os.environ, TH20_COMPILER_SLOTS=str(JOBS))


def rewrite(original, names):
    text = original
    moves = {}
    for name in names:
        typ, value = table[name]
        lit = literal(typ, value)
        def drop(m, name=name):
            items = [i.strip() for i in m.group(2).split(',')]
            kept = [i for i in items if i != name]
            return '' if not kept else f'{m.group(1)}{", ".join(kept)};\n'
        text = re.sub(r'(extern const (?:float|double) )([^;]*\b%s\b[^;]*);\n' % name, drop, text)
        if isinstance(lit, tuple):
            text = re.sub(r'\b%s\b' % name, lit[0], text)
            moves[f'?{name}@th20@@3{"M" if typ == "float" else "N"}B'] = lit[1]
        else:
            text = re.sub(r'\b%s\b' % name, lit, text)
    if 'playfield::' in text and '#include "PlayfieldExtents.hpp"' not in text:
        m = re.search(r'#include "[^"]+"\n', text)
        text = text[:m.end()] + '#include "PlayfieldExtents.hpp"\n' + text[m.end():]
    return text, moves


def set_blocks(file, transform):
    """Rewrite only FILE's unit blocks in the current manifest, atomically."""
    with mlock:
        blocks = re.split(r'(?m)^(?=\[units\.)', manifest.read_text())
        out = [transform(b) if f'source = "{file}"' in b else b for b in blocks]
        tmp = manifest.with_suffix('.toml.tmp')
        tmp.write_text(''.join(out))
        os.replace(tmp, manifest)


def attempt(file, original, own_blocks, names):
    text, moves = rewrite(original, names)
    Path(file).write_text(text)
    def transform(block):
        key = block.split('\n', 1)[0]
        block = own_blocks[key]
        for old, new in moves.items():
            block = block.replace(f'symbol = "{old}"', f'symbol = "{new}"')
        return block
    set_blocks(file, transform)
    result = subprocess.run(['nice', '-n', '15', 'scripts/repo-python', 'scripts/replay-exact-units.py',
                             '--source', file], capture_output=True, text=True, env=env)
    tail = (result.stdout + result.stderr).strip().splitlines()
    summary = next((l for l in reversed(tail) if l.startswith('Exact replay:')), '')
    m = re.match(r'Exact replay: (\d+)/(\d+)', summary)
    return result.returncode == 0 and bool(m) and m.group(1) == m.group(2)


def process(file):
    original = Path(file).read_text()
    with mlock:
        own_blocks = {b.split('\n', 1)[0]: b for b in re.split(r'(?m)^(?=\[units\.)', manifest.read_text())
                      if f'source = "{file}"' in b}
    names = [n for n in table if re.search(r'\b%s\b' % n, original) and
             not re.search(r'const (float|double) %s\s*=' % n, original)]
    if not names or not own_blocks:
        log.write(f'{file} skipped\n'); return
    accepted, rejected = [], []

    def solve(group):
        if attempt(file, original, own_blocks, accepted + group):
            accepted.extend(group); return
        if len(group) == 1:
            rejected.extend(group); return
        half = len(group) // 2
        solve(group[:half]); solve(group[half:])

    solve(names)
    if accepted:
        attempt(file, original, own_blocks, accepted)
    else:
        Path(file).write_text(original)
        set_blocks(file, lambda b: own_blocks[b.split('\n', 1)[0]])
    log.write(f'{file} kept={len(accepted)} rejected={len(rejected)} {" ".join(rejected)}\n')


with ThreadPoolExecutor(JOBS) as pool:
    list(pool.map(process, files))
log.write('DONE\n')
