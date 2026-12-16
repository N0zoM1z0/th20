"""Delete headers that no longer declare anything and inline their includes.
usage: scripts/repo-python scripts/semantic/remove_header.py HEADER.hpp...

Every `#include "HEADER.hpp"` line in src is replaced by the header's own
#include lines (skipping ones the file already has), then the header is
removed with git rm. Refuses a header that still has declarations."""
import re, subprocess, sys
from pathlib import Path

for name in sys.argv[1:]:
    header = Path('src') / name
    text = header.read_text()
    code = re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S)
    rest = [l.strip() for l in code.split('\n')
            if l.strip() and not l.strip().startswith(('#', 'namespace', '}', 'static_assert'))
            and not re.fullmatch(r'(?:struct|class) \w+;', l.strip())]
    if rest:
        print(f'{name}: still declares {rest[:3]}')
        continue
    includes = [l.strip() for l in text.split('\n') if l.strip().startswith('#include')]
    for p in Path('src').iterdir():
        if p.suffix not in ('.cpp', '.hpp', '.inc', '.inl') or p == header:
            continue
        t = p.read_text()
        line = f'#include "{name}"'
        if line not in t:
            continue
        have = set(l.strip() for l in t.split('\n'))
        add = [i for i in includes if i not in have]
        t = t.replace(line + '\n', ''.join(i + '\n' for i in add), 1)
        t = t.replace(line + '\n', '')
        p.write_text(t)
    subprocess.run(['git', 'rm', '-q', '-f', str(header)], check=True)
    print(f'{name}: removed')
