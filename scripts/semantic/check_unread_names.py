"""Check that members named unread_*/unused_* are never read in the sources.
usage: scripts/repo-python scripts/semantic/check_unread_names.py

A use counts as a write when it is the left side of `=` (not `==`), a
constructor initializer `name(...)`/`name{...}`, a declaration, an
`offsetof`, or a `sizeof`. Every other use is reported as a read, which
contradicts the name. Exit status 1 when any read is found."""
import re, sys
from pathlib import Path

COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', re.S)
texts = {p: COMMENT.sub(lambda m: ' ' * len(m.group(0)) if '\n' not in m.group(0) else '\n' * m.group(0).count('\n'),
                        p.read_text())
         for p in Path('src').iterdir() if p.suffix in ('.cpp', '.hpp', '.inc', '.inl')}
names = set()
for t in texts.values():
    names.update(re.findall(r'\b((?:unread|unused)_\w+)\b', t))
reads = []
for name in sorted(names):
    pat = re.compile(r'\b%s\b' % re.escape(name))
    for p, t in texts.items():
        for m in pat.finditer(t):
            after = t[m.end():m.end() + 40]
            before = t[max(0, m.start() - 60):m.start()]
            if re.match(r'\s*(?:\[[^\]]*\]\s*)*(?:=(?!=)|\+\+|--|[-+*/|&^]=)', after) \
                    or re.search(r'(?:\+\+|--)\s*$', before):        # assignment, increment
                continue
            if re.match(r'\s*\.\s*\w+\s*(?:=(?!=)|[-+*/|&^]=)', after):  # member of a view assigned
                continue
            if re.search(r'&\s*$', before) and re.search(r'\(\s*&\s*$|,\s*&\s*$', before):  # output argument
                continue
            if re.match(r'\s*[({]', after) and re.search(r'[:,]\s*$', before):  # ctor initializer
                continue
            if re.search(r'offsetof\([^,]*,\s*$|sizeof\(\s*$', before):
                continue
            if re.search(r'(?:[\w>\]*&]\s+|,\s*)$', before) and re.match(r'\s*(?:\[[^\]]*\])?\s*(?:[:;,=)]|\{)', after) \
                    and not re.search(r'(?:return|[-+*/=<>!&|(]\s*)$', before.rstrip(' \t')):  # declaration
                continue
            if re.search(r'(?:\.|->)\s*$', before) and re.match(r'\s*(?:\[[^\]]*\]\s*)*=(?!=)', after):
                continue
            start = t.rfind('\n', 0, m.start()) + 1
            end = t.find('\n', m.end())
            text_line = t[start:end if end >= 0 else len(t)]
            if re.match(r'\s*(?:virtual\s+|static\s+|const\s+)*[\w:<>,\s*&]+[\s*&]%s\s*(?:\(|;|\[|\{|,)' % re.escape(name), text_line) \
                    or re.search(r'\}\s*%s\s*;' % re.escape(name), text_line) \
                    or re.search(r'\{[^}]*\b%s\s*;\s*\}' % re.escape(name), text_line) \
                    or re.search(r'\([^()]*\b%s\s*[,)]' % re.escape(name), text_line) and re.search(r'\)\s*(?:const\s*)?[;{]', text_line):
                continue                                          # declaration or parameter
            line = t.count('\n', 0, m.start()) + 1
            reads.append(f'{p}:{line}: {name}')
for r in reads:
    print(r)
print(f'{len(names)} unread/unused names, {len(reads)} apparent reads')
sys.exit(1 if reads else 0)
