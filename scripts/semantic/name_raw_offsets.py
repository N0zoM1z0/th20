"""Replace raw byte-offset member accesses by the named member.
usage: scripts/repo-python scripts/semantic/name_raw_offsets.py MAP.tsv FILE...

MAP rows are `receiver  offset  member  type`, e.g.
`this  0x6000E70  quad_count  std::uint32_t` or
`current_animation_pool  0xC8  viewport_origin_x  float`. When an access
reads the member through another type (an integer copy of a float), the
rewrite keeps that width as `reinterpret_cast<T&>(member)`. In each FILE an access

    *reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(RECEIVER) + OFFSET)

(also with `const`, any spacing, or a `(const) std::uint8_t*` inner cast)
becomes `member` for `this` and `RECEIVER->member` otherwise. The address
form without the outer dereference, `reinterpret_cast<T*>(...)`, becomes
`&member`. Every rewrite keeps the access width only if the member has that
type, so check the result with the unit comparison."""
import re, sys
from pathlib import Path

rows = [l.split('\t') for l in Path(sys.argv[1]).read_text().splitlines() if l.strip() and not l.startswith('#')]
mapping = {(r[0].strip(), int(r[1], 16)): (r[2].strip(), r[3].strip() if len(r) > 3 else None) for r in rows}
byte = r'(?:const\s+)?(?:std::uint8_t|unsigned\s+char|std::byte|char)'
inner = r'reinterpret_cast<\s*' + byte + r'\s*\*\s*>\(\s*(\w+)\s*\)\s*\+\s*(0x[0-9A-Fa-f]+)'
deref = re.compile(r'\*\s*reinterpret_cast<\s*(?:const\s+)?([\w:]+)\s*\*\s*>\(\s*' + inner + r'\s*\)')
address = re.compile(r'reinterpret_cast<\s*(?:const\s+)?([\w:]+)\s*\*\s*>\(\s*' + inner + r'\s*\)')


def member(receiver, offset):
    entry = mapping.get((receiver, int(offset, 16)))
    if entry is None:
        return None, None
    name, kind = entry
    return (name if receiver == 'this' else f'{receiver}->{name}'), kind


def sub_deref(m):
    name, kind = member(m.group(2), m.group(3))
    if not name:
        return m.group(0)
    return name if kind in (None, m.group(1)) else f'reinterpret_cast<{m.group(1)}&>({name})'


def sub_address(m):
    name, kind = member(m.group(2), m.group(3))
    if not name:
        return m.group(0)
    return f'&{name}' if kind in (None, m.group(1)) else f'reinterpret_cast<{m.group(1)}*>(&{name})'


for f in sys.argv[2:]:
    p = Path(f)
    t = p.read_text()
    u = address.sub(sub_address, deref.sub(sub_deref, t))
    if u != t:
        p.write_text(u)
        print(f'{f}: {len(deref.findall(t)) + len(address.findall(t)) - len(deref.findall(u)) - len(address.findall(u))} accesses')
