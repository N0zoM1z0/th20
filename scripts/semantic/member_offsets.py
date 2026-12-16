"""Print the compiler's offset of every named data member of a class.
usage: scripts/repo-python scripts/semantic/member_offsets.py HEADER CLASS [CLASS...]

Generates a probe with `extern "C" const unsigned` = offsetof(...) for each
data member found in the class body (bit-fields are skipped), compiles it
with the game profile and reads the values back from the COFF .rdata."""
import importlib.util, re, struct, subprocess, sys
from pathlib import Path
Path('build/semantic').mkdir(parents=True, exist_ok=True)

header, classes = sys.argv[1], sys.argv[2:]
text = Path('src', header).read_text()
spec = importlib.util.spec_from_file_location('bg', 'scripts/build-game.py')
bg = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bg)
lines = [f'#include "{header}"', '#include <cstddef>', 'using namespace th20;',
         '#pragma warning(disable: 4996 4200)']
names = []
for cls in classes:
    m = re.search(r'(?m)^[ \t]*(?:class|struct|union)\s+%s\b[^;{(]*\{' % cls, text)
    depth, i = 1, m.end()
    while depth:
        depth += text[i] == '{'
        depth -= text[i] == '}'
        i += 1
    body = text[m.end():i - 1]
    # drop nested bodies (inline functions, nested types)
    flat, depth = [], 0
    for ch in body:
        if ch == '{':
            depth += 1
            if depth == 1:
                flat.append(';')
            continue
        if ch == '}':
            depth -= 1
            continue
        if depth == 0:
            flat.append(ch)
    body = re.sub(r'//[^\n]*', '', ''.join(flat))
    for stmt in body.split(';'):
        stmt = ' '.join(stmt.split())
        if not stmt or '(' in stmt or stmt.startswith(('static', 'using', 'typedef', 'friend', 'enum',
                                                         'public', 'private', 'protected', 'struct', 'class',
                                                         'union', 'template')):
            stmt = re.sub(r'^(public|private|protected):\s*', '', stmt)
            if not stmt or '(' in stmt or stmt.startswith(('static', 'using', 'typedef', 'friend', 'enum',
                                                             'struct', 'class', 'union', 'template')):
                continue
        for part in stmt.split(','):
            if ':' in part.split('=')[0] and '::' not in part.split('=')[0].split()[-1]:
                continue  # bit-field
            mm = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*(?:=.*)?$', part.strip())
            if mm and mm.group(1) not in ('const', 'unsigned', 'int', 'float', 'override'):
                names.append((cls, mm.group(1)))
for cls, n in names:
    lines.append(f'extern "C" const unsigned off_{cls}__{n} = (unsigned)offsetof({cls}, {n});')
probe = Path('build/semantic/offsets_probe.cpp')
probe.write_text('\n'.join(lines) + '\n')
obj = Path('build/semantic/offsets_probe.obj')
r = subprocess.run(['scripts/compile-probe.sh', str(probe), str(obj), *bg.GAME_PROFILE], capture_output=True, text=True)
if r.returncode:
    print(r.stdout[-3000:], r.stderr[-2000:])
    sys.exit(1)
data = obj.read_bytes()
nsec = struct.unpack_from('<H', data, 2)[0]
symoff, nsym = struct.unpack_from('<II', data, 8)
sections = [struct.unpack_from('<8sIIIIIIHHI', data, 20 + 40 * k) for k in range(nsec)]
strtab = symoff + nsym * 18
k = 0
values = {}
while k < nsym:
    raw = data[symoff + 18 * k: symoff + 18 * k + 18]
    name_bytes, value, secnum, _, storage, aux = struct.unpack('<8sIhHBB', raw)
    if name_bytes[:4] == b'\0\0\0\0':
        o = struct.unpack_from('<I', name_bytes, 4)[0]
        name = data[strtab + o: data.index(b'\0', strtab + o)].decode()
    else:
        name = name_bytes.rstrip(b'\0').decode()
    if name.startswith('_off_') and secnum > 0:
        sec = sections[secnum - 1]
        values[name[5:]] = struct.unpack_from('<I', data, sec[5] + value)[0]
    k += 1 + aux
for (cls, n) in names:
    v = values.get(f'{cls}__{n}')
    print(f'{cls}\t{n}\t{hex(v) if v is not None else "?"}')
