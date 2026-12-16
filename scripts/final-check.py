#!/usr/bin/env python3
"""Regenerate ledger progress, check diffs and guard the semantic source surface.

The semantic guards are text scans of src/: no layout or address names, no
bare numbers for a named protocol domain, Direct3D state or function-chain
result, and no reads of unread_* names."""

from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def main() -> int:
    try:
        for command in (
            [sys.executable, "scripts/progress.py"],
            [sys.executable, "scripts/report-semantic-debt.py", "--fail", "--top", "0"],
            [sys.executable, "scripts/semantic/apply_protocols.py", "--check"],
            [sys.executable, "scripts/semantic/check_unread_names.py"],
            [sys.executable, "scripts/semantic/name_d3d_states.py", "--check"],
            [sys.executable, "scripts/semantic/check_chain_returns.py"],
            ["git", "diff", "--check"],
            ["git", "diff", "--cached", "--check"],
        ):
            subprocess.run(command, cwd=ROOT, check=True)
    except (OSError, subprocess.CalledProcessError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
