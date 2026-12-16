"""Split placeholder bit-fields into the names of a flag domain.
usage: scripts/repo-python scripts/semantic/split_bit_placeholders.py SPEC.tsv

SPEC rows are `header  view  placeholder  domain`: in HEADER, the struct
whose declaration ends with `} VIEW;` (or `struct VIEW {`; `VIEW@2` for the
second such struct) has a bit-field
PLACEHOLDER (such as `middle` in `middle:6`). Its start bit is the sum of the
widths declared before it in that struct. The placeholder becomes the
domain's named fields for those bits (docs/semantic-name-proposals/flags-*.tsv)
with anonymous bit-fields for the gaps, so the layout does not change. A
domain field that crosses the placeholder's edge is an error."""
import re, sys
from pathlib import Path

fields = {}
for path in Path('docs/semantic-name-proposals').glob('flags-*.tsv'):
    for line in path.read_text().splitlines()[1:]:
        c = line.split('\t')
        if len(c) >= 4 and c[3].strip():
            fields.setdefault(c[0].strip(), []).append((int(c[1]), int(c[2] or 1), c[3].strip()))

FIELD = re.compile(r'(\b[A-Za-z_]\w*)?\s*:\s*(\d+)\s*(?=[,;])')

for row in Path(sys.argv[1]).read_text().splitlines():
    if not row.strip() or row.startswith('#'):
        continue
    header, view, placeholder, domain = row.split('\t')
    p = Path(header)
    t = p.read_text()
    view, _, nth = view.partition('@')      # `view@2`: the second struct of that name
    m = re.search(r'struct\s+%s\s*\{' % re.escape(view), t)
    if m:
        start, end = m.end(), t.index('}', m.end())
    else:
        end = list(re.finditer(r'\}\s*%s\s*;' % re.escape(view), t))[int(nth or 1) - 1].start()
        start = t.rindex('{', 0, end) + 1
    body = t[start:end]
    bit, found = 0, None
    for f in FIELD.finditer(body):
        if f.group(1) == placeholder:
            found = (f, bit, int(f.group(2)))
            break
        bit += int(f.group(2))
    if not found:
        sys.exit(f'{header}: no {placeholder} in {view}')
    f, first, width = found
    names = sorted(x for x in fields[domain] if first <= x[0] < first + width)
    parts, position = [], first
    for b, w, label in names:
        if b + w > first + width:
            sys.exit(f'{domain}::{label} crosses {placeholder} in {header}')
        if b > position:
            parts.append(('', b - position))
        parts.append((label, w))
        position = b + w
    if position < first + width:
        parts.append(('', first + width - position))
    # Comma lists take `name:w, :w`; one-per-line declarations take full lines.
    line_start = body.rfind('\n', 0, f.start()) + 1
    declaration = body[line_start:f.start()]
    if re.match(r'\s*std::uint(?:8|16|32)_t\s*$', declaration) and body[f.end():].lstrip().startswith(';'):
        indent = re.match(r'\s*', declaration).group(0)
        kind = declaration.strip()
        semicolon = body.index(';', f.end())
        text = ('\n').join(f'{indent if i else ""}{kind} {name + " " if name else ""}: {w};'
                           for i, (name, w) in enumerate(parts))
        new_body = body[:line_start] + indent + text + body[semicolon + 1:]
    else:
        text = ', '.join(f'{name}:{w}' if name else f':{w}' for name, w in parts)
        new_body = body[:f.start()] + text + body[f.end():]
    t = t[:start] + new_body + t[end:]
    p.write_text(t)
    print(f'{header}: {view}.{placeholder} (bits {first}..{first + width - 1}) -> '
          + ', '.join(n or f'<{w}>' for n, w in parts))
