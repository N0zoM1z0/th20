"""Move named floating-point constants into th20::constants.
usage: scripts/repo-python scripts/semantic/rename_constants.py MAP.tsv

MAP rows are `old  new  address  kind` (kind 3MB float, 3NB double). Several
old names may share one new name (one address). The script
- deletes local `extern const float/double` declarations of mapped names and
  includes FloatConstants.hpp instead;
- collects definitions (`extern const float old = value;`), removes them from
  their file and writes one definition per new name to FloatConstants.cpp;
- replaces every other use of an old name by `constants::new`;
- renames decorated (`?old@th20@@3MB`) and qualified (`th20::old`) names in
  the manifest and ledgers.
FloatConstants.hpp declares every new name, ordered by original address."""
import re, sys
from pathlib import Path

rows = [l.split('\t') for l in Path(sys.argv[1]).read_text().splitlines() if l.strip()]
new_of = {old: new for old, new, *_ in rows}
info = {}
for old, new, addr, kind in rows:
    info.setdefault(new, (int(addr, 16), 'float' if kind == '3MB' else 'double'))
word = re.compile(r'\b(%s)\b' % '|'.join(sorted(map(re.escape, new_of), key=len, reverse=True)))
decl = re.compile(r'^(\s*)extern\s+const\s+(float|double)\s+([^;]+);[ \t]*(//.*)?$')
definitions = {}
SRC = sorted(p for p in Path('src').iterdir() if p.suffix in ('.cpp', '.hpp', '.inc', '.inl'))
for p in SRC:
    text = p.read_text()
    if not word.search(text):
        continue
    out, need_include = [], False
    for line in text.split('\n'):
        m = decl.match(line)
        if m:
            parts = [x.strip() for x in m.group(3).split(',')]
            keep = []
            for part in parts:
                name = re.match(r'(\w+)', part).group(1)
                if name in new_of:
                    need_include = True
                    if '=' in part:
                        definitions.setdefault(new_of[name], part.split('=', 1)[1].strip())
                else:
                    keep.append(part)
            if keep:
                out.append(f'{m.group(1)}extern const {m.group(2)} {", ".join(keep)};')
            continue
        if line.lstrip().startswith('#include'):
            out.append(line)
            continue
        replaced = word.sub(lambda x: 'constants::' + new_of[x.group(1)], line)
        need_include |= replaced != line
        out.append(replaced)
    result = '\n'.join(out)
    if need_include and p.name not in ('FloatConstants.hpp', 'FloatConstants.cpp') \
            and '#include "FloatConstants.hpp"' not in result:
        lines = result.split('\n')
        first = next((i for i, l in enumerate(lines) if l.startswith('#include')), None)
        if first is None:
            first = next(i for i, l in enumerate(lines) if l.startswith('#pragma once')) + 1 \
                if any(l.startswith('#pragma once') for l in lines) else 0
            lines.insert(first, '#include "FloatConstants.hpp"')
        else:
            lines.insert(first, '#include "FloatConstants.hpp"')
        result = '\n'.join(lines)
    if result != text:
        p.write_text(result)

order = sorted(info.items(), key=lambda kv: kv[1][0])
hpp = ['#pragma once',
       '// Floating-point constants the original code loads from .rdata.',
       '// The compiler folds a literal into the expression (x / 2.0f becomes',
       '// x * 0.5f), so values the original read from memory stay named loads.',
       '// Each name states the value; the comment gives the original address.',
       '// Names without a definition in FloatConstants.cpp share the address of',
       '// a compiler literal and are bound to it at link time.',
       'namespace th20 {', 'namespace constants {']
for new, (addr, ty) in order:
    hpp.append(f'extern const {ty} {new};  // 0x{addr:08X}')
hpp += ['} // namespace constants', '} // namespace th20\n']
Path('src/FloatConstants.hpp').write_text('\n'.join(hpp))
cpp = ['#include "FloatConstants.hpp"', '', 'namespace th20 {', 'namespace constants {']
for new, (addr, ty) in order:
    if new in definitions:
        cpp.append(f'extern const {ty} {new} = {definitions[new]};')
cpp += ['} // namespace constants', '} // namespace th20\n']
Path('src/FloatConstants.cpp').write_text('\n'.join(cpp))

for path in [Path('config/match-units.toml')] + sorted(Path('config').glob('*.csv')):
    t = path.read_text()
    u = re.sub(r'\?(\w+)@th20@@3(MB|NB)',
               lambda m: f'?{new_of[m.group(1)]}@constants@th20@@3{m.group(2)}' if m.group(1) in new_of else m.group(0), t)
    u = re.sub(r'\bth20::(\w+)\b',
               lambda m: f'th20::constants::{new_of[m.group(1)]}' if m.group(1) in new_of else m.group(0), u)
    u = re.sub(r'(?<=,)(native_\w+)(?=,)', lambda m: f'th20::constants::{new_of[m.group(1)]}' if m.group(1) in new_of else m.group(0), u)
    if u != t:
        path.write_text(u)
print(f'{len(new_of)} names -> {len(info)} constants, {len(definitions)} definitions')
