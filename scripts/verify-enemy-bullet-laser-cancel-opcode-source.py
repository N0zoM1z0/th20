#!/usr/bin/env python3
"""Verify inline Enemy Bullet/Laser cancellation cases against the locked PE."""
import argparse
import hashlib
import importlib.util
import re
import struct
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from pefile import PE

from project import verified_target

RADIAL = (0x4AAFB0, 0x40C300, 0x499350, 0x47D100, 0x41CA90, 0x499350, 0x4CAAD0)
LIMITED = (*RADIAL[:3], 0x47CF60, *RADIAL[4:])
RECTANGLE = (0x422E10, 0x4AAFB0, 0x4AAFB0, 0x48BCE0, 0x44CED0,
             0x40C300, 0x437930, 0x499350, 0x47CC90)
CASES = {
    616: (134, 0x4954D1, 175, 37, 'f2ea21d098c1ea60855885898a57680558b066fdd2e610ba96fd7e91e1f16c84', RADIAL),
    627: (145, 0x495580, 182, 39, 'd96ea10c41ab59bb9c8ac91d7300ca628e526129df3fa781f2d655755f4c91e3', LIMITED),
    628: (146, 0x495636, 182, 39, '856fa32d1333be48c1b329ae6fc5e18aa4e0a36272ac575dcecbcc1dcb669080', LIMITED),
    712: (164, 0x49540D, 196, 42, 'd7fe973dc2a13c2a161ca9e99220b46579422719db4eae024fac9edce9bfd0f9', RECTANGLE),
}
ROLES = {
    0x4AAFB0: '?float_argument@EnemyState@th20',
    0x40C300: '?bullet_controller@Context@th20',
    0x499350: '?position_ref@EnemyState@th20',
    0x47D100: '?cancel_near@BulletController@th20',
    0x41CA90: '?laser_controller@Context@th20',
    0x4CAAD0: '?cancel_near@LaserController@th20',
    0x47CF60: '?cancel_near_limited@BulletController@th20',
    0x422E10: '??0Vector3@th20',
    0x48BCE0: '??A?$vector@UEnemyAnimationLink@th20',
    0x44CED0: '?resolve@AnimationHandle@th20',
    0x437930: '?rotation_z_value@Animation@th20',
    0x47CC90: '?cancel_in_rectangle@BulletController@th20',
}


def check_body(opcode, instructions, zero):
    assert instructions[-1].mnemonic == 'jmp' and int(instructions[-1].op_str, 16) == zero
    assert [ins for ins in instructions if ins.mnemonic.startswith('j')] == instructions[-1:]
    assert instructions[-2].mnemonic == 'nop'
    pushes = []
    calls = 0
    for ins in instructions:
        if ins.mnemonic == 'call':
            calls += 1
        elif ins.mnemonic == 'push' and (ins.op_str.isdecimal() or ins.op_str.startswith('0x')):
            pushes.append((calls, int(ins.op_str, 0)))
    if opcode == 712:
        assert pushes == [(1, 0), (2, 1), (3, 0), (8, 0), (8, 1)]
    else:
        args = [(3, 0)] if opcode == 616 else [(3, 0), (3, 99999), (3, 0)]
        assert pushes == [(0, 0), *args, (6, 1), (6, 0)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0], fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    selector = pe.get_data(0x4966B8 - base, 704)
    pointers = struct.unpack('<174I', pe.get_data(0x496400 - base, 696))
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    if args.object:
        spec = importlib.util.spec_from_file_location('coff', Path(__file__).with_name('compare-coff-function.py'))
        coff = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(coff)
        symbol = '?execute_opcode@EnemyState@th20@@QAEHXZ'
        try:
            code, fields = coff.object_function(args.object, symbol, 41967)
        except ValueError as exc:
            size = int(re.search(r'complete COFF contribution is (\d+) bytes', str(exc))[1])
            code, fields = coff.object_function(args.object, symbol, size)
        rel = {q['offset']: q for q in fields}
        entry = list(md.disasm(code[:0x100], 0))
        j = next(i for i, ins in enumerate(entry) if ins.mnemonic == 'jmp' and 'eax*4' in ins.op_str)
        table = rel[entry[j].address+3]['section_delta']
        sels = rel[entry[j-1].address+3]['section_delta']
        heads = [rel[q]['section_delta'] for q in range(table, sels, 4)]
        zero = int(next(ins.op_str for ins in entry[:j] if ins.mnemonic == 'ja'), 16)

    destinations = set()
    for op, (index, start, size, count, digest, expected) in CASES.items():
        assert selector[op - 300] == index and pointers[index] == start
        raw = pe.get_data(start - base, size)
        assert hashlib.sha256(raw).hexdigest() == digest
        body = list(md.disasm(raw, start))
        assert len(body) == count and body[-1].address + body[-1].size == start + size
        assert [int(ins.op_str, 16) for ins in body if ins.mnemonic == 'call'] == list(expected)
        check_body(op, body, 0x4963DF)
        print(f'PASS original cancellation opcode {op}: {size}B / {count} x86 / {len(expected)} E8')
        if args.object:
            lo = heads[code[sels+op-300]]
            assert lo not in destinations, (op, 'merged native case')
            destinations.add(lo)
            hi = min(pc for pc in [*heads, table] if pc > lo)
            emitted = list(md.disasm(code[lo:hi], lo))
            calls = [rel[ins.address+1]['symbol'] for ins in emitted if ins.mnemonic == 'call']
            assert len(calls) == len(expected) and all(s.startswith(ROLES[a]) for s, a in zip(calls, expected)), (op, calls)
            check_body(op, emitted, zero)
            print(f'PASS dispatcher {op}: {hi-lo}B with ordered live owners, calls and immediate operands')


if __name__ == '__main__':
    main()
