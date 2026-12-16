#!/usr/bin/env python3
"""Rename symbols across the tracking ledgers after a source rename.

Each argument is OLD=NEW, where both sides are either decorated MSVC names or
qualified C++ names. A name is replaced only where it stands as a whole field:
a quoted TOML string or a complete CSV field. A data symbol that became a
member of another object is moved with OLD=NEW@ADDRESS: every manifest
relocation naming OLD is rewritten to name NEW with target ADDRESS, the
object's base, because the relocation addend already carries the member offset.

usage: scripts/repo-python scripts/rename-symbols.py [--dry-run] OLD=NEW[@ADDRESS]...
"""
from __future__ import annotations

import argparse
import csv
import io
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "config/match-units.toml"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("pairs", nargs="+")
    args = parser.parse_args()
    renames: dict[str, str] = {}
    moves: dict[str, tuple[str, int]] = {}
    for pair in args.pairs:
        old, sep, new = pair.partition("=")
        if not sep or not old or not new:
            parser.error(f"expected OLD=NEW: {pair}")
        if "@0x" in new:
            name, _, address = new.rpartition("@")
            moves[old] = (name, int(address, 16))
        else:
            renames[old] = new
    counts = {name: 0 for name in [*renames, *moves]}

    text = MANIFEST.read_text()
    for old, (new, address) in moves.items():
        pattern = re.compile(r'symbol = "%s", target = (?:0x[0-9A-Fa-f]+|[0-9]+)' % re.escape(old))
        text, n = pattern.subn(f'symbol = "{new}", target = 0x{address:08X}', text)
        counts[old] += n
    for old, new in renames.items():
        text, n = re.subn(r'"%s"' % re.escape(old), f'"{new}"', text)
        counts[old] += n
        if old.startswith("?"):
            # Compiler-derived symbols embed the function name after a "$",
            # for example __ehhandler$NAME and __unwindfunclet$NAME$0.
            text, n = re.subn(r'(")((?:__ehhandler|__ehfuncinfo|__unwindfunclet|__catch|__tryblocktable)\$)%s([$"])'
                              % re.escape(old), lambda m: m.group(1) + m.group(2) + new + m.group(3), text)
            counts[old] += n
    if not args.dry_run:
        MANIFEST.write_text(text)

    for path in sorted((ROOT / "config").glob("*.csv")):
        # Rewrite only the lines that change, so other rows keep their quoting.
        lines = path.read_text().split("\n")
        changed = False
        for index, line in enumerate(lines):
            row = next(csv.reader([line]), [])
            hit = False
            for i, field in enumerate(row):
                replacement = renames.get(field) or (moves[field][0] if field in moves else None)
                if replacement is not None:
                    row[i] = replacement
                    counts[field] += 1
                    hit = True
            if hit:
                out = io.StringIO()
                csv.writer(out, lineterminator="").writerow(row)
                lines[index] = out.getvalue()
                changed = True
        if changed and not args.dry_run:
            path.write_text("\n".join(lines))
    for name, count in counts.items():
        print(f"{count:4}  {name}")
    missing = [name for name, count in counts.items() if count == 0]
    if missing:
        print(f"error: {len(missing)} names not found", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
