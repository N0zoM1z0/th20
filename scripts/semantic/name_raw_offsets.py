"""Replace raw byte-offset member accesses by the named member.
usage: scripts/repo-python scripts/semantic/name_raw_offsets.py MAP.tsv FILE...

MAP rows are `receiver  offset  member`, e.g. `this  0x6000E70  quad_count`
or `current_animation_pool  0xC8  viewport_origin_x`. In each FILE an access

    *reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(RECEIVER) + OFFSET)

(also with `const`, any spacing, or a `(const) std::uint8_t*` inner cast)
becomes `member` for `this` and `RECEIVER->member` otherwise. The address
form without the outer dereference, `reinterpret_cast<T*>(...)`, becomes
`&member`. Every rewrite keeps the access width only if the member has that
type, so check the result with the unit comparison."""
import re, sys
from pathlib import Path

rows = [l.split('\t') for l in Path(sys.argv[1]).read_text().splitlines() if l.strip() and not l.startswith('#')]
mapping = {(r.strip(), int(o, 16)): m.strip() for r, o, m in rows}
inner = r'reinterpret_cast<\s*(?:const\s+)?std::uint8_t\s*\*\s*>\(\s*(\w+)\s*\)\s*\+\s*(0x[0-9A-Fa-f]+)'
deref = re.compile(r'\*\s*reinterpret_cast<\s*(?:const\s+)?[\w:]+\s*\*\s*>\(\s*' + inner + r'\s*\)')
address = re.compile(r'reinterpret_cast<\s*(?:const\s+)?[\w:]+\s*\*\s*>\(\s*' + inner + r'\s*\)')


def member(receiver, offset):
    name = mapping.get((receiver, int(offset, 16)))
    if name is None:
        return None
    return name if receiver == 'this' else f'{receiver}->{name}'


def sub_deref(m):
    name = member(m.group(1), m.group(2))
    return name if name else m.group(0)


def sub_address(m):
    name = member(m.group(1), m.group(2))
    return f'&{name}' if name else m.group(0)


for f in sys.argv[2:]:
    p = Path(f)
    t = p.read_text()
    u = address.sub(sub_address, deref.sub(sub_deref, t))
    if u != t:
        p.write_text(u)
        print(f'{f}: {len(deref.findall(t)) + len(address.findall(t)) - len(deref.findall(u)) - len(address.findall(u))} accesses')
