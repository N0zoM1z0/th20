#!/usr/bin/env python3
"""Verify the Enemy reader constant and the two list counts' folded EH."""
import importlib.util
import struct
from pathlib import Path

from project import ROOT, load_manifest, verify_build_receipt

spec = importlib.util.spec_from_file_location('coff', ROOT / 'scripts/compare-coff-function.py')
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)

VISIBLE_COUNT = '?visible_enemy_count@EnemyController@th20@@QAEHXZ'
MARKED_COUNT = '?marked_enemy_count@EnemyMarkedCountView@th20@@QAEHXZ'
FLOAT_READ = '?read_float@Enemy@th20@@UAEMH@Z'
INTEGER_READ = '?read_integer@Enemy@th20@@UAEHH@Z'


def verify_extents(image, object_path, count_owner=VISIBLE_COUNT):
    raw = Path(object_path).read_bytes()
    machine, nsec, _, symoff, nsyms, optional, _ = struct.unpack_from('<HHIIIHH', raw)
    assert (machine, optional) == (0x14c, 0)
    strings = raw[symoff + nsyms * 18:]
    symbols, named = {}, {}
    index = 0
    while index < nsyms:
        encoded, value, section, _, _, aux = struct.unpack_from('<8sIhHBB', raw, symoff + 18 * index)
        name = coff.coff_name(encoded, strings)
        symbols[index] = name
        if 0 < section <= nsec:
            named[name] = (value, section)
        index += 1 + aux

    def contribution(name, target, size, bindings, relocations):
        value, section = named[name]
        header = 20 + 40 * (section - 1)
        extent, offset, reloc = struct.unpack_from('<III', raw, header + 16)
        count, _, flags = struct.unpack_from('<HHI', raw, header + 32)
        assert value == 0 and extent == size and count == relocations, (name, value, extent, count)
        assert not flags & 0x80000000, name
        body = bytearray(raw[offset:offset + size])
        highlow = set()
        for off, ref, kind in struct.iter_unpack('<IIH', raw[reloc:reloc + count * 10]):
            assert kind in (6, 20) and 0 <= off <= size - 4, (name, off, kind)
            destination = bindings[symbols[ref]]
            if kind == 6:
                highlow.add(off)
            addend = struct.unpack_from('<I', body, off)[0]
            pc = target + off + 4 if kind == 20 else 0
            struct.pack_into('<I', body, off, (destination + addend - pc) & 0xffffffff)
        assert highlow == coff.pe_highlow_offsets(image, target, size), name
        assert body == coff.pe_bytes_at(image, target, size), (name, hex(target))

    reader = FLOAT_READ if count_owner == VISIBLE_COUNT else INTEGER_READ
    assert reader in named
    if reader == FLOAT_READ:
        # MSVC uses this double pair to correct the high bit of unsigned casts.
        cast_bias = '__xmm@41f00000000000000000000000000000'
        contribution(cast_bias, 0x56cdd0, 16, {}, 0)
        assert coff.pe_bytes_at(image, 0x56cdd0, 16) == struct.pack('<dd', 0.0, 4294967296.0)
        print('Enemy float reader: exact 16-byte conversion constant.')
    assert not any(name.endswith('$' + reader) or name.startswith('__unwindfunclet$' + reader + '$')
                   for name in named)

    # Both native list counts register the same handler and use the same
    # iterator stack home, despite their distinct count predicates.
    cleanup = f'__unwindfunclet${count_owner}$0'
    handler = f'__ehhandler${count_owner}'
    table, info = f'__unwindtable${count_owner}', f'__ehfuncinfo${count_owner}'
    assert named[handler] == (13, named[cleanup][1]) and named[info] == (8, named[table][1])
    contribution(cleanup, 0x568380, 52, {
        '??1?$IntrusiveIterator@UEnemy@th20@@@th20@@QAE@XZ': 0x411b00,
        '@__security_check_cookie@4': 0x5429ee,
        '___CxxFrameHandler3': 0x544722,
        info: 0x5a9e38,
    }, 5)
    contribution(table, 0x5a9e30, 44, {cleanup: 0x568380, table: 0x5a9e30}, 2)
    print(f'{count_owner.split("@")[0][1:]}: exact 52 EH text bytes and 44 metadata bytes, seven relocations.')


if __name__ == '__main__':
    units = load_manifest('match-units.toml')['units']
    image = coff.verified_target()
    for key, count_owner in (('enemy_read_float_5102', VISIBLE_COUNT),
                             ('enemy_controller_marked_enemy_count', MARKED_COUNT)):
        unit = units[key]
        verify_build_receipt(unit)
        verify_extents(image, ROOT / unit['object'], count_owner)
