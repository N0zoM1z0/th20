#!/usr/bin/env python3
"""Replay StageClear's disjoint EH, RTTI, labels and literals."""
import importlib.util
import struct
from pathlib import Path

from project import ROOT, load_manifest, verify_build_receipt

spec = importlib.util.spec_from_file_location('coff', ROOT / 'scripts/compare-coff-function.py')
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)


def verify_extents(image, path):
    raw = Path(path).read_bytes()
    machine, nsec, _, symoff, nsyms, optional, _ = struct.unpack_from('<HHIIIHH', raw)
    assert (machine, optional) == (0x14c, 0)
    sections = list(struct.iter_unpack('<8sIIIIIIHHI', raw[20:20 + 40 * nsec]))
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

    def verify(name, target, size, anchors, start=0, whole=True, writable=False):
        value, section = names[name]
        _, _, _, extent, ptr, reloc, _, count, _, flags = sections[section - 1]
        assert ptr and (extent == size if whole else start + size <= extent), name
        assert value == (4 if name.startswith('??_7StageClearInf') else start), name
        assert bool(flags & 0x80000000) == writable, name
        body = bytearray(raw[ptr + start:ptr + start + size])
        highlow = set()
        for off, index, kind in struct.iter_unpack('<IIH', raw[reloc:reloc + 10 * count]):
            off -= start
            assert kind in (6, 20) and 0 <= off <= size - 4, (name, off, kind)
            if kind == 6:
                highlow.add(off)
            addend = struct.unpack_from('<I', body, off)[0]
            pc = target + off + 4 if kind == 20 else 0
            struct.pack_into('<I', body, off, (anchors[indexed[index]] + addend - pc) & 0xffffffff)
        assert count == len(anchors), name
        assert highlow == coff.pe_highlow_offsets(image, target, size), name
        assert body == coff.pe_bytes_at(image, target, size), (name, hex(target))

    for fn in ('??0StageClearInf@@QAE@XZ', '??1StageClearInf@@UAE@XZ'):
        info = '__ehfuncinfo$' + fn
        verify('__ehhandler$' + fn, 0x567600, 29, {
            info: 0x5a91b8, '@__security_check_cookie@4': 0x5429ee, '___CxxFrameHandler3': 0x544722,
        })
        verify(info, 0x5a91b8, 36, {})

    # The native complete-object locator describes one nonvirtual TaskInfo base.
    locator = '??_R4StageClearInf@@6B@'
    type_name = '??_R0?AVStageClearInf@@@8'
    hierarchy = '??_R3StageClearInf@@8'
    base_array = '??_R2StageClearInf@@8'
    self_base = '??_R1A@?0A@EA@StageClearInf@@8'
    verify('??_7StageClearInf@@6B@', 0x573ec0, 16, {
        locator: 0x5a5920, '??_EStageClearInf@@UAEPAXI@Z': 0x510b20,
        '?enable@StageClearInf@@UAEXXZ': 0x4a0a70, '?disable@TaskInfo@th20@@UAEXXZ': 0x421760,
    })
    verify(locator, 0x5a5920, 20, {type_name: 0x5b5c94, hierarchy: 0x5a5934})
    verify(type_name, 0x5b5c94, 28, {'??_7type_info@@6B@': 0x597124}, writable=True)
    verify(hierarchy, 0x5a5934, 16, {base_array: 0x5a5944})
    verify(base_array, 0x5a5944, 9, {self_base: 0x5a5950, '??_R1A@?0A@EA@TaskInfo@th20@@8': 0x5a36a4})
    assert coff.pe_bytes_at(image, 0x5a594d, 3) == bytes(3)  # Linker alignment before the descriptor.
    verify(self_base, 0x5a5950, 28, {type_name: 0x5b5c94, hierarchy: 0x5a5934})

    first_label, = (name for name in names if name.startswith('?clear_status@'))
    start, sec = names[first_label]
    for prefix, offset in (('red_level', 20), ('blue_level', 44), ('yellow_level', 68),
                           ('green_level', 92), ('clear_bonus', 116)):
        label, = (name for name in names if name.startswith(f'?{prefix}@'))
        assert names[label] == (start + offset, sec)
    verify(first_label, 0x573f50, 140, {}, start=start, whole=False)
    for value, va in ((200.0, 0x56ec98), (224.0, 0x56ed14), (230.0, 0x573fdc), (250.0, 0x573fe0),
                      (270.0, 0x573fe4), (290.0, 0x573fe8), (320.0, 0x56f10c)):
        bits, = struct.unpack('<I', struct.pack('<f', value))
        verify(f'__real@{bits:08x}', va, 4, {})

    bss = 0x5c6114
    value, section = names['?native_scene_task_5c6114@th20@@3PAXA']
    name, _, _, size, ptr, _, _, count, _, flags = sections[section - 1]
    assert name.rstrip(b'\0') == b'.bss' and (value, size, ptr, count) == (0, 4, 0, 0)
    assert flags & 0x80000000
    pe, = struct.unpack_from('<I', image, 0x3c)
    nsec, = struct.unpack_from('<H', image, pe + 6)
    optional, = struct.unpack_from('<H', image, pe + 20)
    base, = struct.unpack_from('<I', image, pe + 52)
    for sh in range(pe + 24 + optional, pe + 24 + optional + 40 * nsec, 40):
        vs, rva, file_size = struct.unpack_from('<III', image, sh + 8)
        if base + rva <= bss and bss + 4 <= base + rva + vs:
            flags, = struct.unpack_from('<I', image, sh + 36)
            assert bss >= base + rva + file_size and flags & 0x80000000
            break
    else:
        raise AssertionError('StageClear scene slot is not in a PE section')
    assert not coff.pe_highlow_offsets(image, bss, 4)
    print('StageClear: exact 65 shared EH bytes, 117 vtable/RTTI bytes, 168 label/literal bytes and four zero-fill bytes.')


if __name__ == '__main__':
    unit = load_manifest('match-units.toml')['units']['stage_clear_draw']
    verify_build_receipt(unit)
    verify_extents(coff.verified_target(), ROOT / unit['object'])
