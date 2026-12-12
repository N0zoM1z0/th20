#!/usr/bin/env python3
"""Replay the dispatcher-owned read-only and exception-handling sections."""
import importlib.util
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('coff', ROOT / 'scripts/compare-coff-function.py')
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)
UNIT = 'enemy_state_execute_opcode'
ROOT_SYMBOL = '?execute_opcode@EnemyState@th20@@QAEHXZ'


def check_owned_extents(raw, image):
    machine, nsec, _, symoff, count, opt_header, _ = struct.unpack_from('<HHIIIHH', raw)
    assert machine == 0x14C and opt_header == 0
    sections = list(struct.iter_unpack('<8sIIIIIIHHI', raw[20:20 + nsec * 40]))
    strings = raw[symoff + count * 18:]
    names, indices = {}, {}
    i = 0
    while i < count:
        encoded, value, section, _, _, aux = struct.unpack_from('<8sIhHBB', raw, symoff + 18 * i)
        name = coff.coff_name(encoded, strings)
        indices[i] = name
        if section > 0:
            names[name] = (value, section)
        i += 1 + aux

    def replay(first, address, size, layout, fields):
        assert first in layout
        value, section = names[first]
        assert layout[first] == 0 and value == 0
        for name, offset in layout.items():
            assert names[name] == (offset, section), name
        _, _, _, extent, start, reloc, _, count, _, flags = sections[section - 1]
        assert extent == size and not flags & 0x80000000
        body = bytearray(raw[start:start + size])
        actual = {off: (indices[index], kind) for off, index, kind in
                  struct.iter_unpack('<IIH', raw[reloc:reloc + count * 10])}
        assert len(actual) == count == len(fields)
        assert actual == {off: (name, kind) for off, (name, kind, _) in fields.items()}, first
        assert coff.pe_highlow_offsets(image, address, size) == {
            off for off, (_, kind, _) in fields.items() if kind == 0x06
        }, first
        for off, (_, kind, target) in fields.items():
            addend = struct.unpack_from('<I', body, off)[0]
            value = target + addend - (address + off + 4 if kind == 0x14 else 0)
            struct.pack_into('<I', body, off, value & 0xFFFFFFFF)
        assert body == coff.pe_bytes_at(image, address, size), first

    # Callback owners and the phase/mesh string cells have independent native
    # references; their containing read-only extent ends after the mesh label.
    data = {}
    for name, off in (('enemy_clear_callbacks', 0), ('enemy_callback_options', 0xC),
                      ('enemy_midboss_death_script', 0x28), ('enemy_boss_death_script', 0x34),
                      ('enemy_boss_timeout_script', 0x40), ('enemy_midboss_b_death_script', 0x50),
                      ('enemy_boss_mesh_diagnostic', 0x5C), ('enemy_render_mesh_diagnostic', 0xAC)):
        symbol, = (s for s in names if s.startswith(f'?{name}@'))
        data[symbol] = off
    replay(next(iter(data)), 0x56FE8C, 237, data, {
        4: ('?clear_bullets_in_animation_rectangle@EnemyState@th20@@QAEHXZ', 0x06, 0x488B80),
        8: ('?clear_all_bullets_for_enemy_clear@EnemyState@th20@@QAEHXZ', 0x06, 0x488E80),
    })

    # These five native cleanup actions invoke the corresponding destructors.
    # The FuncInfo and handler roles are identified by the native prologue.
    funclets = [f'__unwindfunclet${ROOT_SYMBOL}${i}' for i in (0, 2, 3, 4, 5)]
    handler = f'__ehhandler${ROOT_SYMBOL}'
    info = f'__ehfuncinfo${ROOT_SYMBOL}'
    table = f'__unwindtable${ROOT_SYMBOL}'
    unwind_start = 0x569470
    handlers = {name: 11 * i for i, name in enumerate(funclets)} | {handler: 0x3C}
    destructors = (('??1EtamaArgInf@@QAE@XZ', 0x47C450),
                   ('??1LaserType0Parameters@th20@@QAE@XZ', 0x47C4B0),
                   ('??1LaserType1Parameters@th20@@QAE@XZ', 0x47C490),
                   ('??1LaserType3Parameters@th20@@QAE@XZ', 0x48B890),
                   ('??1LaserType2Parameters@th20@@QAE@XZ', 0x48B8B0))
    eh_code = {11 * i + 7: (name, 0x14, address) for i, (name, address) in enumerate(destructors)}
    eh_code.update({
        0x4E: ('@__security_check_cookie@4', 0x14, 0x5429EE),
        0x58: ('@__security_check_cookie@4', 0x14, 0x5429EE),
        0x5D: (info, 0x06, 0x5AA704),
        0x62: ('___CxxFrameHandler3', 0x14, 0x544722),
    })
    replay(funclets[0], unwind_start, 102, handlers, eh_code)
    eh_data = {8: (table, 0x06, 0x5AA728)}
    eh_data.update({40 + 8 * i: (name, 0x06, unwind_start + handlers[name])
                    for i, name in enumerate(funclets)})
    replay(info, 0x5AA704, 76, {info: 0, table: 36}, eh_data)


if __name__ == '__main__':
    report = coff.compare_unit(UNIT)
    assert report['result'] == 'exact', report['first_differences']
    check_owned_extents((ROOT / report['object']).read_bytes(), coff.verified_target())
    print('PASS Enemy dispatcher: 43,464 body/table bytes with 1,644 relocations, '
          '237 read-only bytes with 2 relocations, and 178 EH bytes with 15 relocations')
