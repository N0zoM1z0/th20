"""Check that source edits since a Git revision changed only comments and blank space.
usage: scripts/repo-python scripts/semantic/check_comment_only.py [REV] [FILE...]

Compares each changed (or given) src file with REV (default HEAD) after
removing comments and collapsing whitespace outside string literals. Prints
the files whose code differs and exits 1 if there are any."""
import re, subprocess, sys
from pathlib import Path

TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|//[^\n]*|/\*.*?\*/|\s+|.', re.DOTALL)


def code(text):
    out = []
    for m in TOKEN.finditer(text):
        s = m.group(0)
        if s.startswith('//') or s.startswith('/*'):
            out.append(' ' + '\n' * s.count('\n'))
        else:
            out.append(s)
    lines = (' '.join(l.split()) for l in ''.join(out).split('\n'))
    return '\n'.join(l for l in lines if l)


rev = sys.argv[1] if len(sys.argv) > 1 and not sys.argv[1].startswith('src/') else 'HEAD'
files = [a for a in sys.argv[1:] if a.startswith('src/')]
if not files:
    files = subprocess.run(['git', 'diff', '--name-only', rev, '--', 'src'],
                           capture_output=True, text=True, check=True).stdout.split()
bad = []
for f in files:
    old = subprocess.run(['git', 'show', f'{rev}:{f}'], capture_output=True, text=True)
    new = Path(f).read_text() if Path(f).exists() else ''
    if old.returncode or code(old.stdout) != code(new):
        bad.append(f)
for f in bad:
    print(f'code changed: {f}')
print(f'{len(files) - len(bad)} of {len(files)} files changed only comments')
sys.exit(1 if bad else 0)
