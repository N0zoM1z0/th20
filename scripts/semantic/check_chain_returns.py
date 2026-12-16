"""Check that function-chain callbacks return chain_action names, not numbers.
usage: scripts/repo-python scripts/semantic/check_chain_returns.py [--write]

Starts at every register_update/register_draw (and FuncCtrlInf::create)
callback in src/, follows `return object->method(...)` forwards to the task
methods whose result reaches the chain, and reports each `return N;` in those
bodies. --write replaces the numbers with chain_action names and adds the
SystemProtocol.hpp include. Before-insert and shutdown callbacks are not
followed: the chain ignores or passes on their results."""
import re, sys
from pathlib import Path
SRC = Path('src'); WRITE = '--write' in sys.argv
ACTIONS = {0:'remove',1:'continue_chain',2:'execute_again',3:'break_chain',4:'exit_game',5:'exit_with_error',6:'restart_chain',7:'shutdown',8:'exit_game_alternate'}
files = {p: p.read_text(encoding='utf-8', errors='surrogateescape') for p in SRC.iterdir() if p.suffix in ('.cpp', '.inc', '.inl')}
REG = re.compile(r'\b(?:register_update|register_draw|register_update_disabled|register_draw_disabled)\s*\([^,;]+,\s*(?:reinterpret_cast<FunctionChainCallback>\()?\s*&?([A-Za-z_][\w:]*)'
                 r'|\b(?:->create)\s*\(\s*&?([A-Za-z_][\w:]*)\s*\)')
roots = set()
for p, t in files.items():
    for m in REG.finditer(t):
        n = m.group(1) or m.group(2)
        if n not in ('this', 'nullptr', 'value'): roots.add((p, n.split('::')[-1]))

def bodies(name, cls=None, near=None):
    """Yield (path, start, end, header) of definitions of NAME (optionally CLS::NAME)."""
    q = (re.escape(cls) + r'::' if cls else r'(?:\w+::)?') + re.escape(name)
    pat = re.compile(r'(?m)^[^\n;{}()]*?\b(?:std::)?u?int(?:32_t)?\s+(?:__cdecl\s+|__fastcall\s+|__thiscall\s+)?' + q + r'\s*\([^;{)]*\)\s*(?:const\s*)?\{')
    order = ([near] if near in files else []) + [p for p in files if p != near]
    for p in order:
        t = files[p]
        for m in pat.finditer(t):
            depth, i = 1, m.end()
            while depth and i < len(t):
                depth += t[i] == '{'; depth -= t[i] == '}'; i += 1
            yield p, m.start(), i, m.group(0)

FORWARD = re.compile(r'return\s+(?:static_cast<(?:\w+::)?(\w+)\s*\*>\s*\(\s*\w+\s*\)\s*->|(?:this->)?|\w+->)\s*(\w+)\s*\(')
seen, queue, edits = set(), [(p, n, None) for p, n in sorted(roots)], {}
while queue:
    near, name, cls = queue.pop()
    if (name, cls) in seen: continue
    seen.add((name, cls))
    found = False
    for p, s, e, head in bodies(name, cls, near):
        found = True
        body = files[p][s:e]
        for m in re.finditer(r'\breturn\s+(-?\d+)\s*;', body):
            v = int(m.group(1))
            if v in ACTIONS: edits.setdefault(p, set()).add((s + m.start(1), s + m.end(1), v, name))
        hcls = re.search(r'(\w+)::' + re.escape(name), head)
        for m in FORWARD.finditer(body):
            target_cls = {'ReplayRecord': 'ReplayInf', 'Player': 'PlayerInf'}.get(m.group(1), m.group(1)) or (hcls.group(1) if hcls and 'this' in m.group(0) else None)
            queue.append((p, m.group(2), target_cls))
    if not found and name not in ('callback', 'FunctionChainCallback'):
        print('no definition:', cls, name, file=sys.stderr)
total = 0
for p, spans in sorted(edits.items()):
    t = files[p]
    for s, e, v, name in sorted(spans, reverse=True):
        t = t[:s] + f'chain_action::{ACTIONS[v]}' + t[e:]
        total += 1
    if not WRITE:
        for s0, e0, v, name in sorted(spans):
            line = files[p].count('\n', 0, s0) + 1
            text = files[p].splitlines()[line - 1].strip()
            print(f'{p}:{line} [{name}] {text[:90]} -> {ACTIONS[v]}')
    else:
        if 'SystemProtocol.hpp' not in t:
            t = '#include "SystemProtocol.hpp"\n' + t
        p.write_text(t, encoding='utf-8', errors='surrogateescape')
print(f'chain return check: {len(seen)} functions, {total} numeric returns', file=sys.stderr)
sys.exit(1 if total and not WRITE else 0)
