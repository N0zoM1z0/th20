#!/usr/bin/env python3
"""Check the four inline writable queued-parameter cases."""
import argparse
import importlib.util
import re
import struct
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import verified_target

INTEGER = (0x4AB080, '?integer_argument@EnemyState@th20')
FLOAT = (0x4AAFB0, '?float_argument@EnemyState@th20')
MOVE_PAIR = (0x40B280, '??$<move>@AAU?$pair@PAUEnemyQueuedRecord')
PAIR = (INTEGER, (0x498B80, '?writable_shot@EnemyState@th20'),
        MOVE_PAIR, (0x48B180, '??$get@$0A@PAUEnemyQueuedRecord'),
        MOVE_PAIR, (0x48B160, '??$get@$00PAUEnemyQueuedRecord'))
CASES = (
    (619, 0x492CB9, 148, 35, (FLOAT,), (0,)),
    (633, 0x49378E, 163, 41, (), ()),
    (700, 0x49392D, 269, 59, (FLOAT,) * 4, (0x10, 0x14, 0x18, 0x14)),
    (701, 0x493A3A, 289, 67, (INTEGER,) * 5, (0x24, 0x28, 0x2C, 0x30, 0x34)),
)


def check_stores(instructions, fields):
    calls = [i for i, x in enumerate(instructions) if x.mnemonic == 'call']
    for index, offset in enumerate(fields, len(PAIR)):
        start = calls[index] + 1
        stop = calls[index + 1] if index + 1 < len(calls) else len(instructions)
        operands = (x.op_str.split(', ', 1)[0] for x in instructions[start:stop]
                    if x.mnemonic in ('mov', 'movss', 'fstp'))
        suffix = rf' \+ {offset:#x}' if offset else ''
        assert any(re.fullmatch(r'dword ptr \[e(?:ax|cx|dx|si|di)' + suffix + r'\]', dst)
                   for dst in operands), (index, offset)
    if not fields:
        assert any(a.mnemonic == 'cmp' and a.op_str.endswith('+ 0x30], 0') and b.mnemonic == 'jge'
                   for a, b in zip(instructions, instructions[1:]))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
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
        j = next(i for i, x in enumerate(entry) if x.mnemonic == 'jmp' and 'eax*4' in x.op_str)
        pointers = rel[entry[j].address + 3]['section_delta']
        selector = rel[entry[j - 1].address + 3]['section_delta']
        ends = [rel[a]['section_delta'] for a in range(pointers, selector, 4)]

    for opcode, start, size, heads, payload, offsets in CASES:
        index = pe.get_data(0x4966B8 - base + opcode - 300, 1)[0]
        assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * index, 4)) == (start,)
        instructions = list(md.disasm(pe.get_data(start - base, size), start))
        assert len(instructions) == heads and instructions[-1].address + instructions[-1].size == start + size
        assert instructions[-1].mnemonic == 'jmp' and instructions[-1].op_str == '0x4963df'
        roles = PAIR + payload
        assert [int(i.op_str, 16) for i in instructions if i.mnemonic == 'call'] == [a for a, _ in roles]
        check_stores(instructions, offsets)
        print(f'PASS original opcode {opcode}: {size}B / {heads} x86 / {len(roles)} E8')
        if args.object:
            lo = ends[code[selector + opcode - 300]]
            hi = min(pc for pc in [*ends, pointers] if pc > lo)
            emitted = list(md.disasm(code[lo:hi], lo))
            calls = [rel[i.address + 1]['symbol'] for i in emitted if i.mnemonic == 'call']
            assert len(calls) == len(roles) and all(s.startswith(p) for s, (_, p) in zip(calls, roles)), (opcode, calls)
            check_stores(emitted, offsets)
            print(f'PASS dispatcher {opcode}: {len(roles)} ordered call roles and native field stores')


if __name__ == '__main__':
    main()
