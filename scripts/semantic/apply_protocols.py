"""Turn numeric protocol domains into enums and use them in their dispatchers.
usage: scripts/repo-python scripts/semantic/apply_protocols.py [--check]

Tables are docs/semantic-name-proposals/protocol-*.tsv; TABLE rows are `domain  value  name  evidence`. Each domain becomes
`namespace DOMAIN { enum : std::int32_t { name = value, ... }; }` in
the subsystem header that HEADERS assigns (src/EclProtocol.hpp, ...),
written fresh from all tables and ordered by value.

Calls listed in setters*.tsv (`file  call  domain`) that pass a number are
named as well; a `call` ending in ` =` is an expression whose assignments
and comparisons are named. The plan is docs/semantic-name-proposals/dispatchers*.tsv; its
rows are `file  switch_regex  domain`: in FILE, every switch whose head
matches SWITCH_REGEX has the `case VALUE:` labels that belong to that switch
(not to switches nested inside it) rewritten to `case DOMAIN::name:`.
Values compare numerically, so `case 0x12:` matches a table value of 18.
Each source includes the headers of the domains it names. Case labels whose value is not in
the table are reported and left alone. In the function around each planned
switch on a plain variable, `var = N;`, `var == N` and `var != N` are named
too (skipped when the function switches that variable under two domains).

With --check nothing is written: the run fails when a protocol header or a
source's protocol includes are out of date, a planned switch still has a numeric case label, or a switch
elsewhere in src/ has numeric labels and is neither planned nor listed in
keep-*.tsv (`file  switch expression  reason`: an index or random pick)."""
import re, sys
from pathlib import Path


def number(text):
    text = text.strip()
    return int(text, 0) if not re.fullmatch(r'-?0\d+', text) else int(text, 10)


CHECK = '--check' in sys.argv[1:]
PROPOSALS = Path('docs/semantic-name-proposals')
plan = [l.split('\t') for path in sorted(PROPOSALS.glob('dispatchers*.tsv'))
        for l in path.read_text().splitlines() if l.strip() and not l.startswith('#')]
keep = {(c[0], c[1].strip()) for path in sorted(PROPOSALS.glob('keep-*.tsv'))
        for c in (l.split('\t') for l in path.read_text().splitlines()) if len(c) >= 2}
tables = {}
for path in sorted(PROPOSALS.glob('protocol-*.tsv')):
    for line in Path(path).read_text().splitlines()[1:]:
        cols = line.split('\t')
        if len(cols) < 3 or not cols[2].strip():
            continue
        domain, value, name = cols[0].strip(), cols[1].strip(), cols[2].strip()
        tables.setdefault(domain, {})[number(value)] = name

# Flag domains (flags-*.tsv: domain, bit, width, name, evidence) name the bits
# of a flag word; each name gets a mask and a bit position. A row with `mask`
# in the bit column names a combination (`input_button  mask  0x80001  confirm`).
flags, flag_masks = {}, {}
for path in sorted(PROPOSALS.glob('flags-*.tsv')):
    for line in path.read_text().splitlines()[1:]:
        cols = line.split('\t')
        if len(cols) < 4 or not cols[3].strip():
            continue
        domain, label = cols[0].strip(), cols[3].strip()
        if cols[1].strip() == 'mask':   # a named combination: `domain  mask  0x...  name`
            flag_masks.setdefault(domain, []).append((int(cols[2], 0), label))
            flags.setdefault(domain, [])
            continue
        flags.setdefault(domain, []).append((int(cols[1]), int(cols[2] or 1), label))

# Each domain lives in the header of its subsystem; a source includes only
# the headers of the domains it names. (One header for every domain made the
# dispatcher translation units large enough that MSVC laid out a string
# literal differently in StageClear.cpp.)
HEADERS = [
    ('EclProtocol.hpp', 'ECL script opcodes, variables and step results',
     r'ecl_\w+|difficulty'),
    ('AnimationProtocol.hpp', 'ANM script opcodes, variables and render modes, easing and effect events',
     r'anm_\w+|easing_mode|motion_mode|effect_\w+|screen_effect|menu_window_event'),
    ('StageScriptProtocol.hpp', 'stage background (STD), dialogue (MSG) and ending scripts',
     r'std_\w+|msg_\w+|ending_\w+'),
    ('GameplayProtocol.hpp', 'bullet, laser, item, enemy, player and stone selectors',
     r'bullet_\w+|laser_\w+|curve_\w+|line_laser_\w+|infinite_laser_\w+|item_\w+|enemy_\w+|player_\w+'
     r'|shot_\w+|stone_\w+|hit_shape|damage_region_flag'),
    ('TextProtocol.hpp', 'text fonts, alignment and glyph canvas formats',
     r'glyph_\w+|ascii_font|text_align_\w+'),
    ('SystemProtocol.hpp', 'game flow, scenes, replays, display modes, sound, input and the function chain',
     r'scene|display_mode|scale_choice|sound_\w+|chain_action|input_device_kind|startup_dialog_\w+|keyboard_sample'
     r'|replay_mode|replay_user_block|practice_kind|stage_number|achievement_challenge|loading_\w+'
     r'|graphics_state_cache|back_buffer_format|frame_pacing|update_priority|draw_priority|game_flag'
     r'|session_flag|replay_flag|task_flag|chain_node_flag|window_flag|input_button|xinput_pad'),
    ('MenuProtocol.hpp', 'menu, title, pause, HUD and result screen states and entries', r'\w+'),
]


def header_of(domain):
    return next(name for name, _, rule in HEADERS if re.fullmatch(rule, domain))


headers = {}
for name, purpose, _ in HEADERS:
    out = ['#pragma once', '#include <cstdint>', '',
           f'// Numeric protocol domains: {purpose}.',
           '// Generated by scripts/semantic/apply_protocols.py from',
           '// docs/semantic-name-proposals/protocol-*.tsv, where each value cites',
           '// the handler it is named from. Each domain is an unscoped enum in its',
           '// own namespace, so a dispatcher switches on the raw value with named',
           '// labels: `case ecl_opcode::wait_frames:`. A flag domain',
           '// (docs/semantic-name-proposals/flags-*.tsv) gives each bit a mask and',
           '// its position: `flags |= enemy_state_flag::bomb_shield`.',
           'namespace th20 {']
    for domain in sorted(d for d in set(tables) | set(flags) if header_of(d) == name):
        out.append(f'namespace {domain} {{')
        if domain in tables:
            out.append('enum : std::int32_t {')
            for value, label in sorted(tables[domain].items()):
                out.append(f'    {label} = {value},')
            out.append('};')
        for bit, width, label in sorted(flags.get(domain, [])):
            mask = ((1 << width) - 1) << bit
            out.append(f'constexpr std::uint32_t {label} = {mask:#x}u;')
            out.append(f'constexpr int {label}_bit = {bit};')
        for mask, label in sorted(flag_masks.get(domain, [])):
            out.append(f'constexpr std::uint32_t {label} = {mask:#x}u;')
        out.append(f'}} // namespace {domain}')
    out.append('} // namespace th20\n')
    headers[name] = '\n'.join(out)
failures = 0
for name, text in headers.items():
    path = Path('src') / name
    if CHECK:
        if not path.is_file() or path.read_text() != text:
            print(f'{path} differs from the protocol tables')
            failures += 1
    else:
        path.write_text(text)

CASE = re.compile(r'\bcase\s+(-?(?:0x[0-9A-Fa-f]+|\d+))\s*:')


def block_end(text, open_brace):
    depth, i = 1, open_brace + 1
    while depth and i < len(text):
        depth += text[i] == '{'
        depth -= text[i] == '}'
        i += 1
    return i - 1


def function_body(text, pos):
    """The outermost enclosing block at pos that is a function body."""
    depth, opens = 0, []
    for i in range(pos - 1, -1, -1):
        c = text[i]
        if c == '}':
            depth += 1
        elif c == '{':
            if depth:
                depth -= 1
            else:
                opens.append(i)
    for o in reversed(opens):
        before = text[:o].rstrip()
        if re.search(r'\)\s*(?:const\s*)?(?:noexcept\s*)?(?:override\s*)?$', before):
            return o + 1, block_end(text, o)
    return None


VALUE = r'(-?(?:0x[0-9A-Fa-f]+|\d+))\b'


def name_state_writes(text, plan_rows, report):
    """Name the values written to and compared with a switched variable.

    For each planned switch on a plain variable `var`, assignments
    `var = N;`, comparisons `var == N` / `var != N` and setter calls
    `set_var(N)` / `change_var(N)` inside the same function use the domain's
    names. When the file switches `var` under one domain only, its setter
    calls are named throughout the file. A function that switches one
    variable under two domains is left alone. Returns the new text and the
    number of rewrites."""
    scopes, file_domains = {}, {}
    for head, domain in plan_rows:
        for m in re.finditer(head, text):
            sm = re.match(r'switch\s*\(\s*([A-Za-z_][\w]*(?:(?:\.|->)[A-Za-z_]\w*)*)\s*\)', text[m.start():])
            if not sm:
                continue
            var = sm.group(1)
            file_domains.setdefault(re.split(r'\.|->', var)[-1], set()).add(domain)
            body = function_body(text, m.start())
            if body:
                scopes.setdefault((body, var), set()).add(domain)
    for member, domains in file_domains.items():
        if len(domains) == 1:
            scopes.setdefault(((0, len(text)), '@' + member), set()).update(domains)
    count = 0

    def named(table, domain, keep, value):
        nonlocal count
        number_value = number(value)
        if number_value not in table:
            return keep + value
        count += 1
        if report is not None:
            report.append(keep + value)
        return f'{keep}{domain}::{table[number_value]}'

    # Function scopes before the file scopes that contain them.
    for ((start, end), var), domains in sorted(scopes.items(),
                                               key=lambda x: (x[0][1].startswith('@'), -x[0][0][0])):
        if len(domains) != 1:
            continue
        domain = next(iter(domains))
        table = tables[domain]
        if var.startswith('@'):
            end = len(text)
        member = re.split(r'\.|->', var.lstrip('@'))[-1]
        setter = re.compile(r'((?<![\w.>])(?:set|change)_%s\(\s*)' % re.escape(member) + VALUE + r'(?=\s*\))')
        segment = setter.sub(lambda m: named(table, domain, m.group(1), m.group(2)), text[start:end])
        if not var.startswith('@'):
            assign = re.compile(r'((?<![\w.>])' + re.escape(var) + r'\s*(?:=(?!=)|==|!=)\s*)' + VALUE
                                + r'(?=\s*[;)&|?,:])')
            segment = assign.sub(lambda m: named(table, domain, m.group(1), m.group(2)), segment)
        text = text[:start] + segment + text[end:]
    return text, count



written_states, state_writes = set(), [0]
for file, head, domain in plan:
    p = Path(file)
    t = p.read_text()
    table = tables[domain]
    changed, missing = [0], []
    # Innermost first, so each switch only rewrites its own labels.
    for m in reversed(list(re.finditer(head, t))):
        body_start = t.index('{', m.start()) + 1
        body_end = block_end(t, body_start - 1)
        body = t[body_start:body_end]
        skip = []
        for s in re.finditer(r'\bswitch\s*\(', body):
            j = body.index('{', s.end())
            skip.append((j, block_end(body, j)))

        def replace(cm, skip=skip):
            if any(a <= cm.start() < b for a, b in skip):
                return cm.group(0)
            value = number(cm.group(1))
            if value not in table:
                missing.append(cm.group(1))
                return cm.group(0)
            changed[0] += 1
            return f'case {domain}::{table[value]}:'
        t = t[:body_start] + CASE.sub(replace, body) + t[body_end:]
    if file not in written_states:
        written_states.add(file)
        rows = [(h, d) for f, h, d in plan if f == file]
        found = []
        t, writes = name_state_writes(t, rows, found)
        changed[0] += writes
        state_writes[0] += writes
    if CHECK:
        if changed[0] or missing:
            print(f'{file}: {changed[0] + len(missing)} numeric {domain} labels or state values')
            failures += 1
        continue
    if t != p.read_text():
        p.write_text(t)
    print(f'{file}: {changed[0]} labels and state values -> {domain}' + (f'; not in table: {sorted(set(missing))}' if missing else ''))
# Setter calls and value targets outside the dispatchers (setters.tsv:
# file or `*` for every source, call or `target =`, domain).
SOURCES = sorted(p for p in Path('src').iterdir() if p.suffix in ('.cpp', '.hpp', '.inc'))
for row in (l.split('\t') for path in sorted(PROPOSALS.glob('setters*.tsv'))
            for l in path.read_text().splitlines() if l.strip() and not l.startswith('#')):
    file, call, domain = row[0], row[1], row[2].strip()
    table = tables[domain]
    if call.endswith(' ='):
        target = call[:-2]
        if re.fullmatch(r'\w+', target):
            lead = r'(?<![\w.>])'
        elif target[0].isalnum() or target[0] == '_':
            lead = r'(?<![\w])'
        else:
            lead = ''
        pattern = re.compile(lead + r'(%s\s*(?:=(?!=)|==|!=)\s*)' % re.escape(target) + VALUE
                             + r'(?=\s*[;)&|?,:])')
    else:
        pattern = re.compile(r'((?<![\w.>])%s\(\s*)' % re.escape(call) + VALUE + r'(?=\s*[,)])')
    for path in (SOURCES if file == '*' else [Path(file)]):
        if path.name in headers:
            continue
        text = path.read_text()
        hits = [0]

        def setter_value(m, table=table, domain=domain, hits=hits):
            value = number(m.group(2))
            if value not in table:   # a value the domain leaves numeric
                return m.group(0)
            hits[0] += 1
            return f'{m.group(1)}{domain}::{table[value]}'
        new = pattern.sub(setter_value, text)
        if CHECK:
            if hits[0]:
                print(f'{path}: {hits[0]} numeric {call.strip()} values ({domain})')
                failures += 1
        elif new != text:
            path.write_text(new)

# Masks applied to the flag words in flag-targets-*.tsv (file or `*`, word
# expression, flag domain): `w |= M`, `w &= ~M`, `w ^= M`, `w & M`, `w | M`,
# `w = M`, `w == M`, `w &= M` (M a complement) and `(w >> N) & K` (a field of
# width K at N) use the
# domain's names. Zero (no bits) stays a number.
MASK = r'(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*|\(\s*1[uU]?\s*<<\s*\d+\s*\)|1[uU]?\s*<<\s*\d+'


def mask_value(text):
    text = re.sub(r'\s|[uUlL]', '', text).strip('()')
    if '<<' in text:
        return 1 << int(text.split('<<')[1])
    return int(text, 0)


def mask_names(domain, value):
    """Spell a mask with the domain's names, or None if a bit is unnamed."""
    fields = [(((1 << w) - 1) << b, label) for b, w, label in flags[domain]]
    exact = [label for mask, label in fields + flag_masks.get(domain, []) if mask == value]
    if exact:
        return f'{domain}::{exact[0]}'
    used = [(mask, label) for mask, label in fields if mask & value == mask]
    if not used or sum(mask for mask, _ in used) != value:
        return None
    return '(' + ' | '.join(f'{domain}::{label}' for _, label in sorted(used)) + ')'


def ternary_value(m, domain, left):
    """Name both arms of `w |= cond ? M : N`; zero stays."""
    arms = []
    for text in (m.group(2), m.group(4)):
        value = mask_value(text)
        spelled = mask_names(domain, value) if value else text
        if spelled is None:
            left[0] += 1
            return m.group(0)
        arms.append(spelled)
    return m.group(1) + arms[0] + m.group(3) + arms[1]


def split_arguments(text, open_paren):
    """Spans of the top-level arguments of the call whose `(` is at open_paren."""
    depth, start, spans = 0, open_paren + 1, []
    for i in range(open_paren, len(text)):
        c = text[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if depth == 0:
                spans.append((start, i))
                return spans, i
        elif c == ',' and depth == 1:
            spans.append((start, i))
            start = i + 1
    return spans, len(text)


for row in (l.split('\t') for path in sorted(PROPOSALS.glob('flag-targets*.tsv'))
            for l in path.read_text().splitlines() if l.strip() and not l.startswith('#')):
    file, target, domain = row[0], row[1].strip(), row[2].strip()
    if re.fullmatch(r'\w+', target):
        lead = r'(?<![\w.>])'
    elif target[0].isalnum() or target[0] == '_':
        lead = r'(?<![\w])'
    else:
        lead = ''
    word = lead + re.escape(target) + r'(?![\w.\[(]|->)'
    operation = re.compile('(' + word + r'\s*(?:\|=|&=|\^=|&(?![&=])|\|(?![|=])|==|!=|=(?!=))\s*)(~\s*)?('
                           + MASK + r')(?![\w.])')
    shift = re.compile('(' + word + r'\s*>>\s*)(0[xX][0-9A-Fa-f]+|\d+)(\s*\)?\s*&\s*)(0[xX][0-9A-Fa-f]+|\d+)([uU]?\b)')
    positions = {(b, (1 << w) - 1): label for b, w, label in flags[domain]}
    ternary = re.compile('(' + word + r'\s*(?:\|=|=(?!=))\s*[^;?]+\?\s*)(' + MASK + r')(\s*:\s*)(' + MASK + r')(?![\w.])')
    for path in (SOURCES if file == '*' else [Path(file)]):
        if path.name in headers:
            continue
        text = path.read_text()
        left = [0]

        def operation_value(m, domain=domain, left=left):
            value = mask_value(m.group(3))
            if value == 0:          # no bits: clearing or testing the whole word
                return m.group(0)
            complement = bool(m.group(2))
            spelled = mask_names(domain, value)
            if spelled is None and not complement and '&' in m.group(1):
                inverse = mask_names(domain, ~value & 0xFFFFFFFF)
                if inverse:
                    return m.group(1) + '~' + inverse
            if spelled is None:
                left[0] += 1
                return m.group(0)
            return m.group(1) + (m.group(2) or '') + spelled

        def shift_value(m, domain=domain, left=left):
            key = (int(m.group(2), 0), int(m.group(4), 0))
            if key not in positions:
                left[0] += 1
                return m.group(0)
            return f'{m.group(1)}{domain}::{positions[key]}_bit{m.group(3)}{m.group(4)}{m.group(5)}'
        new = shift.sub(shift_value, operation.sub(operation_value, text))
        new = ternary.sub(lambda m, domain=domain, left=left: ternary_value(m, domain, left), new)
        if CHECK:
            numeric = (sum(1 for m in operation.finditer(new) if mask_value(m.group(3))) + len(shift.findall(new))
                       + sum(1 for m in ternary.finditer(new) if mask_value(m.group(2)) or mask_value(m.group(4))))
            if numeric:
                print(f'{path}: {numeric} numeric masks on {target} ({domain})')
                failures += 1
        elif new != text:
            path.write_text(new)
        if left[0] and not CHECK:
            print(f'{path}: {left[0]} masks on {target} have unnamed bits ({domain})')

# Literal masks passed to calls (arguments-*.tsv: file or `*`, call, argument
# index or `last`, domain, kind). Kind `value` names a value of an ordinary
# domain, `mask` a flag mask, `bit` a bit position, and `query` a mask unless the call's first argument is a
# frame-count query, which takes a bit position (`DIALOGUE_INPUT(
# replay_held_frame_count, 0, 9)`).
LITERAL = re.compile(r'\s*(0[xX][0-9A-Fa-f]+|\d+)([uU]?)\s*')
for row in (l.split('\t') for path in sorted(PROPOSALS.glob('arguments-*.tsv'))
            for l in path.read_text().splitlines() if l.strip() and not l.startswith('#')):
    file, call, index, domain, kind = (c.strip() for c in row[:5])
    head = re.compile(r'(?<![\w])%s\s*\(' % re.escape(call))
    positions = {b: label for b, w, label in flags.get(domain, []) if w == 1}
    for path in (SOURCES if file == '*' else [Path(file)]):
        if path.name in headers:
            continue
        text = path.read_text()
        edits, numeric = [], 0
        for m in head.finditer(text):
            spans, _ = split_arguments(text, m.end() - 1)
            if not spans or (index != 'last' and int(index) >= len(spans)):
                continue
            a, b = spans[-1] if index == 'last' else spans[int(index)]
            literal = LITERAL.fullmatch(text[a:b])
            if not literal:
                continue
            value = int(literal.group(1), 0)
            first = text[spans[0][0]:spans[0][1]]
            as_bit = kind == 'bit' or (kind == 'query' and 'frame_count' in first)
            if kind == 'value':
                if value not in tables[domain]:
                    continue
                spelled = f'{domain}::{tables[domain][value]}'
            elif as_bit:
                spelled = f'{domain}::{positions[value]}_bit' if value in positions else None
            else:
                spelled = mask_names(domain, value) if value else None
                if not value:
                    continue
            numeric += 1
            if spelled:
                lead = text[a:b][:len(text[a:b]) - len(text[a:b].lstrip())]
                edits.append((a, b, lead + spelled))
        if CHECK:
            if numeric:
                print(f'{path}: {numeric} numeric {call} arguments ({domain})')
                failures += 1
            continue
        for a, b, new_text in sorted(edits, reverse=True):
            text = text[:a] + new_text + text[b:]
        if edits:
            path.write_text(text)
        if numeric > len(edits):
            print(f'{path}: {numeric - len(edits)} {call} arguments have unnamed bits ({domain})')

DOMAIN_USE = re.compile(r'\b(%s)::' % '|'.join(sorted(set(tables) | set(flags), key=len, reverse=True)))
PROTOCOL_INCLUDE = re.compile(r'^#include "(?:Protocols\.hpp|%s)"\n' % '|'.join(re.escape(n) for n, _, _ in HEADERS), re.M)
for path in sorted(Path('src').iterdir()):
    # A .inc template is included several times; its includer gets the headers.
    if path.suffix not in ('.cpp', '.hpp') or path.name in headers:
        continue
    text = path.read_text()
    named = text + ''.join(Path('src', inc).read_text() for inc in re.findall(r'#include "(\w+\.inc)"', text))
    named = re.sub(r'//[^\n]*|/\*.*?\*/', '', named, flags=re.S)  # names in comments need no header
    needed = sorted({header_of(m.group(1)) for m in DOMAIN_USE.finditer(named)})
    lines = ''.join(f'#include "{n}"\n' for n in needed)
    first = PROTOCOL_INCLUDE.search(text)
    if first:
        new = text[:first.start()] + lines + PROTOCOL_INCLUDE.sub('', text[first.start():])
    elif needed:
        at = text.index('#include')
        new = text[:at] + lines + text[at:]
    else:
        continue
    if new != text:
        if CHECK:
            print(f'{path}: protocol includes do not match the domains it names')
            failures += 1
        else:
            path.write_text(new)

if CHECK:
    planned = set()
    for file, head, domain in plan:
        for m in re.finditer(head, Path(file).read_text()):
            planned.add((file, m.start()))
    for path in sorted(Path('src').glob('*.cpp')):
        text = path.read_text()
        for m in re.finditer(r'\bswitch\s*\((.*)\)\s*\{', text):
            body_end = block_end(text, m.end() - 1)
            body = text[m.end():body_end]
            own = CASE.findall(body)
            for s in re.finditer(r'\bswitch\s*\(', body):
                j = body.index('{', s.end())
                own = own[:len(own) - len(CASE.findall(body[j:block_end(body, j)]))]
            name = str(path)
            if own and (name, m.start()) not in planned and (name, m.group(1).strip()) not in keep:
                line = text.count('\n', 0, m.start()) + 1
                print(f'{name}:{line}: switch ({m.group(1).strip()}) has numeric labels; plan or keep it')
                failures += 1
    print(f'protocol check: {len(tables)} domains, {len(plan)} dispatchers, {failures} failures')
    sys.exit(1 if failures else 0)
