#!/usr/bin/env python3
"""Cross-check maintained Enemy 600/601 source against original native case audits."""
from __future__ import annotations

import hashlib
from collections import Counter

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import ROOT, verified_target
EXPECTED = {
    600: ("0x492434", "0x4925c7", 403, 90, "bc2525ef83d9d18087fdde23327b7492d1721851dd245e20f74dd05dd04a0223", {
        "0x4ab080": 1, "0x498b80": 1, "0x40b280": 2,
        "0x48b180": 1, "0x48b160": 1, "0x47bd20": 1,
        "0x47bb90": 1, "0x48bb00": 1, "0x47c450": 1,
    }),
    601: ("0x492803", "0x492a54", 593, 136, "d609387a30cbbf027daf25c6f822ba9b8624e1b61d37a14f679329d1d3275319", {
        "0x4ab080": 1, "0x498d10": 1, "0x40b280": 2,
        "0x48b180": 1, "0x48b160": 1, "0x429570": 2,
        "0x40bda0": 1, "0x40c300": 3, "0x49c740": 2,
        "0x47b850": 1, "0x481780": 1,
    }),
}


def main() -> None:
    source = (ROOT / "src/EnemyStateShotFireOpcode.cpp").read_text()
    root = (ROOT / "src/EnemyStateExecuteOpcode.cpp").read_text()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    for opcode, (head, end, size, count, digest, targets) in EXPECTED.items():
        start = int(head, 16)
        data = pe.get_data(start - base, int(end, 16) - start)
        assert len(data) == size and hashlib.sha256(data).hexdigest() == digest
        instructions = list(md.disasm(data, start))
        assert len(instructions) == count
        calls = [i.op_str for i in instructions if i.mnemonic == 'call' and i.op_str.startswith('0x')]
        assert Counter(calls) == Counter(targets)
        assert f"case {opcode}:" in (root if opcode == 600 else source)
        print(f"PASS original opcode {opcode}: {size}B/{count} x86 and {len(calls)} direct E8 sites")

    opcode600 = root.split("case 600:", 1)[1].split("case 609:", 1)[0]
    assert "record->parameters = ShotParameters{};" in opcode600
    assert "*metadata = ShotMetadata{};" in opcode600
    assert "record->vector_34.z =" not in opcode600
    assert opcode600.index("record->vector_40.z = 0.0f;") < opcode600.index("record->field_30 = 0;")

    opcode601 = source.split("case 601:", 1)[1].split("default:", 1)[0]
    assert "state.shared_shot(static_cast<std::uint32_t>(selector))" in opcode601
    assert "writable_shot" not in opcode601
    assert "record.vector_40.z > 0.9f" in opcode601
    assert "record.parameters.position = record.vector_40 + record.vector_34;" in source
    assert "record.parameters.position = state.position_ref() + record.vector_34;" in source
    assert source.count("state.context->bullet_controller()") == 3
    assert source.count("set_scalar_48(") == 2
    assert "state.context->bullet_controller()->fire(record.parameters, record.owner);" in source
    assert source.index("set_scalar_48(state.field_274)") < source.index("fire(record.parameters, record.owner)") < source.index("set_scalar_48(0.0f)")
    print("PASS opcode 600 native ShotParameters/EtamaArgInf value lifetimes and exact record reset set; vector_34.z preserved")
    print("PASS opcode 601 ensure-only selector, strict 0.9 position gate, real shared_ptr copy, live Context retarget and post-fire reset")
    print("PASS source fragments only; original 339B fire callee and 41,967B parent remain NONEXACT")


if __name__ == "__main__":
    main()
