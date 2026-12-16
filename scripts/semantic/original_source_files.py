"""Map ZUN's allocation labels to original source files and address ranges.
usage: scripts/repo-python scripts/semantic/original_source_files.py > table.md

Finds every `D:\\cygwin\\home\\zun\\prog\\th20\\src\\DIR\\FILE:LINE Type` label in
resources/th20.exe, the .text instructions that hold its address, and the
config/functions.csv function around each one. Prints the Markdown table of
docs/ORIGINAL_SOURCE_FILES.md: per original .cpp file the anchored address
range, the reconstruction sources inside it and the unanchored functions
before the next file. Header labels (.h) are reported on stderr."""
import bisect, csv, re, struct, sys
from collections import Counter
from pathlib import Path

data = Path('resources/th20.exe').read_bytes()
pe = struct.unpack_from('<I', data, 0x3c)[0]
nsec = struct.unpack_from('<H', data, pe + 6)[0]
optsz = struct.unpack_from('<H', data, pe + 20)[0]
base = struct.unpack_from('<I', data, pe + 24 + 28)[0]
sections = []
for i in range(nsec):
    o = pe + 24 + optsz + i * 40
    name = data[o:o + 8].rstrip(b'\0').decode()
    vsize, va, rsize, raw = struct.unpack_from('<IIII', data, o + 8)
    sections.append((name, va, raw, rsize))


def file_to_va(offset):
    for _, va, raw, rsize in sections:
        if raw <= offset < raw + rsize:
            return base + va + offset - raw


functions = sorted((int(r['address'], 16), int(r['size']), r['source_file'].replace('src/', ''))
                   for r in csv.DictReader(open('config/functions.csv')))
starts = [f[0] for f in functions]


def owner(va):
    i = bisect.bisect_right(starts, va) - 1
    return functions[i] if i >= 0 and va < functions[i][0] + functions[i][1] else None


_, text_va, text_raw, text_size = next(s for s in sections if s[0] == '.text')
text = data[text_raw:text_raw + text_size]
anchors = {}
for m in re.finditer(rb'D:\\cygwin\\home\\zun\\prog\\th20\\src\\([a-z_]+)\\(\w+\.(?:cpp|h)):(\d+) ', data):
    name = f'{m.group(1).decode()}/{m.group(2).decode()}'
    for ref in re.finditer(re.escape(struct.pack('<I', file_to_va(m.start()))), text):
        function = owner(base + text_va + ref.start())
        if name.endswith('.h'):
            print(f'{name}:{m.group(3).decode()} in 0x{function[0]:08X} {function[2]}', file=sys.stderr)
            continue
        low, high = anchors.get(name, (function[0], function[0]))
        anchors[name] = (min(low, function[0]), max(high, function[0]))


def summary(counter, keep):
    names = ', '.join(n for n, _ in counter.most_common(keep))
    return names + (f' (+{len(counter) - keep})' if len(counter) > keep else '')


order = sorted(anchors.items(), key=lambda item: item[1][0])
print('| Original file | Anchored range | Functions | Reconstruction sources in the range '
      '| Unanchored functions before the next file |')
print('| --- | --- | ---: | --- | --- |')
for index, (name, (low, high)) in enumerate(order):
    first, last = bisect.bisect_left(starts, low), bisect.bisect_right(starts, high)
    inside = Counter(f[2] for f in functions[first:last] if f[2])
    following = order[index + 1][1][0] if index + 1 < len(order) else None
    gap = functions[last:bisect.bisect_left(starts, following)] if following else []
    gap_sources = Counter(f[2] for f in gap if f[2])
    span = f'0x{low:06X}' if low == high else f'0x{low:06X}–0x{high:06X}'
    tail = f'{len(gap)}: {summary(gap_sources, 3)}' if gap_sources else f'{len(gap)}'
    print(f'| `{name}` | {span} | {last - first} | {summary(inside, 4)} | {tail} |')
