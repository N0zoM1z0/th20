#!/usr/bin/env python3
"""Replay the compiler-owned EH contributions of both configuration methods.

Run after the two configuration source units have been built. The original
function prologues identify the handlers, which in turn identify the FuncInfo,
unwind tables, and destructor funclets. No extra game-function credit is
assigned to these compiler contributions.
"""
import importlib.util
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location(
    "coff", ROOT / "scripts/compare-coff-function.py")
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)

SPECS = (
    ("configuration_save", "?save@Configuration@th20@@QAEHXZ",
     "ConfigurationFile.obj", 0x567FB5, 39, 0x5A99F4, 0x5A99E4, 0x567FA0, (0, 1)),
    ("graphics_load_configuration", "?load_configuration@Graphics@th20@@QAEHPBD@Z",
     "GraphicsConfigurationFile.obj", 0x569DC5, 42, 0x5AAE14, 0x5AAE04, 0x569DB0, (1, 2)),
)


def verify(unit, symbol, object_name, handler, handler_size, info, table, cleanup, ids):
    assert coff.compare_unit(unit)["result"] == "exact", unit
    image = coff.verified_target()
    raw = (ROOT / "build/gptweb-main-support" / object_name).read_bytes()
    symoff, count = struct.unpack_from("<II", raw, 8)
    strings = raw[symoff + count * 18:]
    symbols = {}
    i = 0
    while i < count:
        name, value, section, _, _, aux = struct.unpack_from(
            "<8sIhHBB", raw, symoff + 18 * i)
        symbols[i] = (coff.coff_name(name, strings), value, section)
        i += 1 + aux

    funclets = [f"__unwindfunclet${symbol}${number}" for number in ids]
    anchors = {
        "@__security_check_cookie@4": 0x5429EE,
        "___CxxFrameHandler3": 0x544722,
        "__ehfuncinfo$" + symbol: info,
        "__unwindtable$" + symbol: table,
        "??1path@filesystem@std@@QAE@XZ": 0x40E6C0,
        "??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ": 0x40E5A0,
        funclets[0]: cleanup,
        funclets[1]: cleanup + 8,
    }
    contributions = [
        (funclets[0], cleanup, 8),
        (funclets[1], cleanup + 8, 8),
        ("__ehhandler$" + symbol, handler, handler_size),
        ("__unwindtable$" + symbol, table, 16),
        ("__ehfuncinfo$" + symbol, info, 36),
    ]
    # Both compiler contributions terminate at their final named symbol.
    # The alignment gap before the EH handler is not counted as code.
    for name, address, size in contributions:
        [(value, section)] = [(v, sec) for n, v, sec in symbols.values()
                              if n == name and sec > 0]
        sh = 20 + 40 * (section - 1)
        extent, offset, reloc = struct.unpack_from("<III", raw, sh + 16)
        count = struct.unpack_from("<H", raw, sh + 32)[0]
        if name.startswith(("__ehhandler$", "__ehfuncinfo$")):
            assert value + size == extent, name
        assert value + size <= extent, name
        body = bytearray(raw[offset + value:offset + value + size])
        highlow = set()
        for i in range(count):
            field, index, kind = struct.unpack_from("<IIH", raw, reloc + 10 * i)
            if not value <= field < value + size:
                continue
            field -= value
            destination = anchors[symbols[index][0]]
            assert kind in (6, 20), name
            if kind == 6:
                highlow.add(field)
            addend = struct.unpack_from("<I", body, field)[0]
            delta = address + field + 4 if kind == 20 else 0
            struct.pack_into("<I", body, field, (destination + addend - delta) & 0xFFFFFFFF)
        assert highlow == coff.pe_highlow_offsets(image, address, size), name
        assert body == coff.pe_bytes_at(image, address, size), name
        print(f"PASS {unit}: {name} at {address:#010x}, {size} bytes")


if __name__ == "__main__":
    for entry in SPECS:
        verify(*entry)
