"""Flag renamed members that a local or parameter of the same name may shadow.
usage: scripts/repo-python scripts/semantic/check_shadowing.py REV TSV...

TSV rows are `class  old  new`. For every src file changed since REV, report
lines where an old name became NEW while the same function (from the last
line that opens a function body at column 0 or after `::`) declares NEW as a
local or parameter. Review each report: the use may now bind to the local."""
import difflib, re, subprocess, sys
from pathlib import Path

rev, tsvs = sys.argv[1], sys.argv[2:]
pairs = set()
for tsv in tsvs:
    for line in Path(tsv).read_text().splitlines():
        r = line.split('\t')
        if len(r) >= 3 and r[0] != 'class':
            pairs.add((r[1].strip().removesuffix('()'), r[2].strip().removesuffix('()')))
news = {n for _, n in pairs}
olds = {o for o, _ in pairs}
decl = {n: re.compile(r'(?:[\w>\]*&]\s+|[(,]\s*(?:const\s+)?[\w:<>]+[\s*&]+)[*&]?\b%s\b\s*(?:=|;|,|\)|\[|\{|:)' % re.escape(n))
        for n in news}
files = subprocess.run(['git', 'diff', '--name-only', rev, '--', 'src'], capture_output=True, text=True).stdout.split()
for f in files:
    old = subprocess.run(['git', 'show', f'{rev}:{f}'], capture_output=True, text=True).stdout.split('\n')
    new = Path(f).read_text().split('\n')
    sm = difflib.SequenceMatcher(None, old, new, autojunk=False)
    starts = [i for i, l in enumerate(new) if re.match(r'^\S.*\)\s*(const\s*)?(noexcept\s*)?(override\s*)?\{?\s*$', l)
              or re.match(r'^\S.*::\w+\(', l)]
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag != 'replace':
            continue
        for j in range(j1, j2):
            line = new[j]
            for n in news:
                if not re.search(r'\b%s\b' % re.escape(n), line):
                    continue
                if not any(re.search(r'\b%s\b' % re.escape(o), '\n'.join(old[i1:i2])) for o, nn in pairs if nn == n):
                    continue
                start = max([s for s in starts if s <= j], default=0)
                end = min([s for s in starts if s > j], default=len(new))
                body = '\n'.join(new[start:end])
                if decl[n].search(body):
                    print(f'{f}:{j + 1}: {n}: {line.strip()[:140]}')
