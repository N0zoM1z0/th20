#!/usr/bin/env python3
"""Audit opcode 6 using the actual focused mixed-language parent link."""
from __future__ import annotations

import hashlib
import importlib.util
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))


def load_script(name: str, path: Path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


focused_verify = load_script(
    "focused_verify", ROOT / "scripts/verify-bullet-run-extended-relocation-normalized.py"
)


def parse_instructions(disassembly: str):
    pattern = re.compile(
        r"^\s*([0-9a-fA-F]+):\s+((?:[0-9a-fA-F]{2}\s+)+)\s*"
        r"([a-zA-Z][a-zA-Z0-9.]*)\s*(.*)$"
    )
    for line in disassembly.splitlines():
        match = pattern.match(line)
        if match:
            yield int(match.group(1), 16), len(match.group(2).split()), match.group(3).lower(), match.group(4), line


def audit_opcode6(disassembly: str, start: int, end: int):
    instructions = [x for x in parse_instructions(disassembly) if start <= x[0] < end]
    result = {}
    for field, native_home in ((0x18, "-0x358"), (0x1C, "-0x35c")):
        stores = [i for i, x in enumerate(instructions)
                  if x[2] == "movss" and f"[eax+0x{field:x}]" in x[3].lower()
                  and "xmm0" in x[3].lower()]
        matches = []
        for store in stores:
            load = next((j for j in range(store - 1, max(-1, store - 10), -1)
                         if instructions[j][2] == "movss"
                         and "xmm0" in instructions[j][3].lower()
                         and "ds:" in instructions[j][3].lower()), None)
            if load is None:
                continue
            call = next((j for j in range(load - 1, max(-1, load - 12), -1)
                         if instructions[j][2].startswith("call")), None)
            if call is None:
                continue
            push = next((j for j in range(call - 1, max(-1, call - 5), -1)
                         if instructions[j][2] == "push"
                         and re.search(r"(?:0x)?4\b", instructions[j][3])), None)
            if push is None:
                continue
            this_load = next((j for j in range(call - 1, max(-1, call - 8), -1)
                              if instructions[j][2] == "mov"
                              and re.search(r"\becx\s*,.*\[ebp-(0x[0-9a-f]+)\]",
                                            instructions[j][3].lower())), None)
            if this_load is None:
                continue
            load_match = re.search(r"\[ebp-(0x[0-9a-f]+)\]",
                                   instructions[this_load][3].lower())
            if load_match is None:
                continue
            displacement = load_match.group(1)
            home_store = next((j for j in range(this_load - 1, max(-1, call - 10), -1)
                               if instructions[j][2] == "mov"
                               and re.search(rf"\[ebp-{displacement}\]\s*,",
                                             instructions[j][3].lower())), None)
            candidate_home = ("-0x" + displacement[2:]) if home_store is not None else None
            if not call < load < store:
                continue
            matches.append({
                "store": hex(instructions[store][0]),
                "call": hex(instructions[call][0]),
                "global_load": hex(instructions[load][0]),
                "candidate_home": candidate_home,
                "home_match": candidate_home == native_home,
                "pointer_source": ("stack-home" if home_store is not None else "direct-register/this+member-offset"),
                "window": [x[4] for x in instructions[max(0, this_load - 3):store + 1]],
            })
        if len(matches) != 1:
            raise RuntimeError(
                f"Opcode-6 field {field:#x}: expected one at(4)->global-load->store "
                f"window, got {len(matches)}"
            )
        result[field] = {
            "native_home": native_home,
            **matches[0],
        }
    return result, instructions


def main() -> int:
    # The original standalone experiment intentionally omitted most real
    # dependencies. Use the maintained focused recipe instead, so the
    # two observed stores have the same actual callable targets as the parent.
    subprocess.run(
        [sys.executable, str(ROOT / "scripts/build-bullet-run-extended-commands-ltcg.py")],
        cwd=ROOT, check=True,
    )
    if focused_verify.main() != 0:
        raise RuntimeError("focused parent relocation replay failed")
    receipt = json.loads(focused_verify.RECEIPT.read_text())
    dll = ROOT / receipt["dll"]["path"]
    _, start, body = focused_verify.load_body(dll, None)
    end = start + len(body)
    disassembly = subprocess.check_output(
        ["objdump", "-d", "-Mintel", f"--start-address={start:#x}",
         f"--stop-address={end:#x}", str(dll)], text=True,
    )
    opcode6, instructions = audit_opcode6(disassembly, start, end)
    if not all(window["home_match"] for window in opcode6.values()):
        raise RuntimeError("opcode-6 stack homes differ in the real focused link")
    result = {
        "function": "Bullet::run_extended_commands",
        "native_address": "0x0047DCF0",
        "focused_receipt": str(focused_verify.RECEIPT.relative_to(ROOT)),
        "focused_receipt_sha256": hashlib.sha256(focused_verify.RECEIPT.read_bytes()).hexdigest(),
        "linked_dll_sha256": receipt["dll"]["sha256"],
        "parent_range": [hex(start), hex(end)],
        "parent_body_bytes": len(body),
        "opcode6": opcode6,
        "opcode6_homes_exact": True,
        "local_parent_relocation_replay": "pass",
        "factory_acceptance": "not established",
    }
    out = focused_verify.RECEIPT.parent / "opcode6-audit.json"
    out.write_text(json.dumps(result, indent=2) + "\n")
    print(json.dumps(result, indent=2))
    print("PASS opcode 6: both real at(4) -> scalar load -> store windows and stack homes match")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
