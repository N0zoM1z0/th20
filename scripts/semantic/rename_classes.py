"""usage: scripts/repo-python scripts/semantic/rename_classes.py [--dry-run] OLD=NEW...
Rename th20 classes in sources (identifiers outside string literals and
#include lines) and in the manifest/ledgers (decorated names, keeping the th20
namespace so back-references keep their numbering, and qualified names)."""
import re, sys
from pathlib import Path

args = sys.argv[1:]
dry = '--dry-run' in args
pairs = [a.split('=', 1) for a in args if a != '--dry-run']

STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')


def rename_code(text, old, new):
    out = []
    for line in text.split('\n'):
        if line.lstrip().startswith('#include'):
            out.append(line)
            continue
        pieces, last = [], 0
        for m in STRING.finditer(line):
            pieces.append(re.sub(r'\b%s\b' % old, new, line[last:m.start()]))
            pieces.append(m.group(0))
            last = m.end()
        pieces.append(re.sub(r'\b%s\b' % old, new, line[last:]))
        out.append(''.join(pieces))
    return '\n'.join(out)


counts = {}
for path in sorted(list(Path('src').glob('*.cpp')) + list(Path('src').glob('*.hpp')) + list(Path('src').glob('*.inl')) + list(Path('src').glob('*.inc'))):
    text = path.read_text()
    new_text = text
    for old, new in pairs:
        new_text = rename_code(new_text, old, new)
    if new_text != text:
        counts['src'] = counts.get('src', 0) + 1
        if not dry:
            path.write_text(new_text)

# Decorated names: the class name follows one of these characters.
def rename_mangled(text, old, new):
    # The class name follows a scope/type code or an operator code and is
    # followed by its scope: th20, nested scopes, or a back-reference digit.
    return re.sub(r'(?:(?<=[@?VU0-9])|(?<=\?\?[A-Z])|(?<=\?\?_[A-Z]))%s(?=@(?:[0-9]+@|(?:[A-Za-z_]\w*@)*th20@@))'
                  % old, new, text)


def rename_qualified(text, old, new):
    return re.sub(r'(?<=th20::)%s\b' % old, new, text)


for path in [Path('config/match-units.toml')] + sorted(Path('config').glob('*.csv')):
    text = path.read_text()
    new_text = text
    for old, new in pairs:
        new_text = rename_mangled(new_text, old, new)
        new_text = rename_qualified(new_text, old, new)
    if new_text != text:
        changed = sum(1 for a, b in zip(text.split('\n'), new_text.split('\n')) if a != b)
        counts[str(path)] = changed
        if not dry:
            path.write_text(new_text)
for k, v in counts.items():
    print(f'{v:6} {k}')
