#!/usr/bin/env python3
"""Regenerate ledger progress and check unstaged and staged diffs."""

from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def main() -> int:
    try:
        for command in (
            [sys.executable, "scripts/progress.py"],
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
