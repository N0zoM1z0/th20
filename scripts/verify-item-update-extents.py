#!/usr/bin/env python3
"""Replay the Item frame's iterator unwind contribution and float literals."""
import importlib.util
import struct
from pathlib import Path

from project import ROOT, load_manifest, verify_build_receipt

spec = importlib.util.spec_from_file_location('coff', ROOT / 'scripts/compare-coff-function.py')
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)

UPDATE = '?update_main@ItemInf@th20@@QAEHXZ'


def verify_extents(image, path):
    raw = Path(path).read_bytes()
    machine, nsec, _, symoff, nsyms, optional, _ = struct.unpack_from('<HHIIIHH', raw)
    assert (machine, optional) == (0x14c, 0)
    names, indexed = {}, {}
    strings = raw[symoff + 18 * nsyms:]
    i = 0
    while i < nsyms:
        encoded, value, section, _, _, aux = struct.unpack_from('<8sIhHBB', raw, symoff + 18 * i)
        name = coff.coff_name(encoded, strings)
        indexed[i] = name
        if 0 < section <= nsec:
            names[name] = (value, section)
        i += 1 + aux

    def verify(name, target, size, anchors, expected_relocs):
        value, section = names[name]
        sh = 20 + 40 * (section - 1)
        extent, ptr, reloc = struct.unpack_from('<III', raw, sh + 16)
        count, _, flags = struct.unpack_from('<HHI', raw, sh + 32)
        assert value == 0 and extent == size and count == expected_relocs, (name, value, extent, count)
        assert not flags & 0x80000000, name
        body = bytearray(raw[ptr:ptr + size])
        highlow = set()
        for off, symbol, kind in struct.iter_unpack('<IIH', raw[reloc:reloc + 10 * count]):
            assert kind in (6, 20) and 0 <= off <= size - 4, (name, off, kind)
            if kind == 6:
                highlow.add(off)
            addend = struct.unpack_from('<I', body, off)[0]
            pc = target + off + 4 if kind == 20 else 0
            struct.pack_into('<I', body, off, (anchors[indexed[symbol]] + addend - pc) & 0xffffffff)
        assert highlow == coff.pe_highlow_offsets(image, target, size), name
        assert body == coff.pe_bytes_at(image, target, size), (name, hex(target))

    # The registered handler destroys the iterator at EBP-0x18, not an Item.
    cleanup = f'__unwindfunclet${UPDATE}$1'
    handler = f'__ehhandler${UPDATE}'
    table, info = f'__unwindtable${UPDATE}', f'__ehfuncinfo${UPDATE}'
    assert names[handler] == (13, names[cleanup][1]) and names[info] == (8, names[table][1])
    verify(cleanup, 0x569a40, 55, {
        '??1?$IntrusiveIterator@UItem@th20@@@th20@@QAE@XZ': 0x411b00,
        '@__security_check_cookie@4': 0x5429ee,
        '___CxxFrameHandler3': 0x544722,
        info: 0x5aac54,
    }, 5)
    verify(table, 0x5aac4c, 44, {cleanup: 0x569a40, table: 0x5aac4c}, 2)
    print('Item update: 55 EH text bytes and 44 metadata bytes exact (seven relocations).')

    for bits, address in (
        (0x3e4ccccd, 0x56fbf8), (0x40000000, 0x56c8d0), (0x3cf5c28f, 0x570558),
        (0x41400000, 0x56f7a8), (0x43800000, 0x56cda0), (0x41800000, 0x56cd90),
        (0x3dcccccd, 0x56ef28),
    ):
        name = f'__real@{bits:08x}'
        assert coff.pe_bytes_at(image, address, 4) == struct.pack('<I', bits)
        verify(name, address, 4, {}, 0)
    print('Item update: all seven emitted float literals match their native data.')


if __name__ == '__main__':
    unit = load_manifest('match-units.toml')['units']['item_main_update_4757']
    verify_build_receipt(unit)
    verify_extents(coff.verified_target(), ROOT / unit['object'])
