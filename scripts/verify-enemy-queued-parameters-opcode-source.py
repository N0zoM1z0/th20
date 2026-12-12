#!/usr/bin/env python3
"""Check the dispatcher’s inline shared and writable queued-parameter cases."""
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
PAIR_GETS = (MOVE_PAIR, (0x48B180, '??$get@$0A@PAUEnemyQueuedRecord'),
             MOVE_PAIR, (0x48B160, '??$get@$00PAUEnemyQueuedRecord'))
SHARED = ((0x498D10, '?shared_shot@EnemyState@th20'),) + PAIR_GETS
WRITABLE = ((0x498B80, '?writable_shot@EnemyState@th20'),) + PAIR_GETS
NORMALIZE = (0x438540, '?normalize_angle@th20')
POLAR = ((0x422E10, '??0Vector3@th20@@QAE@XZ'), (0x439330, '?polar@th20@@YAXAAUVector3@1@MM@Z'))
CASES = (
    # Store pairs give the number of calls already executed and the lane offset.
    (602, 0x492A54, 181, 43, SHARED + (INTEGER, INTEGER), ((7, 8), (8, 0xC))),
    (603, 0x492B09, 189, 43, SHARED + (FLOAT, FLOAT), ((7, 0x34), (8, 0x38))),
    (618, 0x492BC6, 243, 55, (FLOAT, FLOAT) + SHARED + POLAR, ((10, 0x34), (10, 0x38))),
    (619, 0x492CB9, 148, 35, WRITABLE + (FLOAT,), ((7, 0),)),
    (620, 0x492D4D, 250, 57, SHARED + (FLOAT, FLOAT), ((7, 0x40), (8, 0x44), (8, 0x48), (8, 0x48))),
    (604, 0x492E47, 213, 51, SHARED + (FLOAT, NORMALIZE) * 2, ((8, 0x1C), (10, 0x20))),
    (605, 0x492F1C, 189, 43, SHARED + (FLOAT, FLOAT), ((7, 0x24), (8, 0x28))),
    (606, 0x492FD9, 187, 43, SHARED + (INTEGER, INTEGER), ((7, 0x2C), (8, 0x2E))),
    (607, 0x493094, 148, 35, WRITABLE + (INTEGER,), ((7, 0x38),)),
    (608, 0x493128, 181, 43, WRITABLE + (INTEGER, INTEGER), ((7, 0x3C), (8, 0x40))),
    (633, 0x49378E, 163, 41, WRITABLE, ((6, 0x30), (6, 0x30))),
    (700, 0x49392D, 269, 59, WRITABLE + (FLOAT,) * 4, ((7, 0x10), (8, 0x14), (9, 0x18), (10, 0x14))),
    (701, 0x493A3A, 289, 67, WRITABLE + (INTEGER,) * 5, tuple(enumerate(range(0x24, 0x38, 4), 7))),
)


def check_body(opcode, instructions, fields, symbols):
    calls = 0
    stores = []
    operands = []
    width = 'word' if opcode in (606, 607) else 'dword'
    for ins in instructions:
        if ins.mnemonic == 'call':
            calls += 1
        elif ins.mnemonic == 'push' and ins.op_str.isdecimal():
            operands.append(int(ins.op_str))
        elif ins.mnemonic in ('mov', 'movss', 'fstp', 'sub'):
            match = re.fullmatch(r'(\w+) ptr \[e(?:ax|cx|dx|si|di)(?: \+ (0x[0-9a-f]+|[0-9]+))?\]',
                                 ins.op_str.split(', ', 1)[0])
            if match:
                assert match[1] == width, (opcode, ins.op_str)
                stores.append((calls, int(match[2] or '0', 0)))
    assert stores == list(fields), (opcode, stores, fields)
    vm_reads = sum(symbol in (INTEGER[1], FLOAT[1]) for symbol in symbols)
    assert operands == list(range(vm_reads)), (opcode, operands)
    if opcode == 633:
        assert any(a.mnemonic == 'cmp' and a.op_str.endswith('+ 0x30], 0') and b.mnemonic == 'jge'
                   for a, b in zip(instructions, instructions[1:]))
    if opcode == 620:
        # The unordered branch goes to the 1.0f path, not the zero store.
        cmp_index = next(i for i, ins in enumerate(instructions) if ins.mnemonic == 'comiss')
        cmp, branch = instructions[cmp_index:cmp_index+2]
        assert cmp.op_str.startswith('xmm0, dword ptr [') and cmp.op_str.endswith(' + 0x40]')
        assert branch.mnemonic == 'jbe'
        target = next(i for i, ins in enumerate(instructions) if ins.address == int(branch.op_str, 16))
        assert any(ins.mnemonic == 'xorps' for ins in instructions[cmp_index:target])
        assert not any(ins.mnemonic == 'xorps' for ins in instructions[target:])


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

    assert pe.get_data(0x56FD74 - base, 4) == struct.pack('<f', -990.0)
    assert pe.get_data(0x56C8CC - base, 4) == struct.pack('<f', 1.0)
    for opcode, start, size, heads, payload, offsets in CASES:
        index = pe.get_data(0x4966B8 - base + opcode - 300, 1)[0]
        assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * index, 4)) == (start,)
        instructions = list(md.disasm(pe.get_data(start - base, size), start))
        assert len(instructions) == heads and instructions[-1].address + instructions[-1].size == start + size
        assert instructions[-1].mnemonic == 'jmp' and instructions[-1].op_str == '0x4963df'
        roles = (INTEGER,) + payload
        assert [int(i.op_str, 16) for i in instructions if i.mnemonic == 'call'] == [a for a, _ in roles]
        prefixes = [p for _, p in roles]
        check_body(opcode, instructions, offsets, prefixes)
        print(f'PASS original opcode {opcode}: {size}B / {heads} x86 / {len(roles)} E8')
        if args.object:
            lo = ends[code[selector + opcode - 300]]
            hi = min(pc for pc in [*ends, pointers] if pc > lo)
            emitted = list(md.disasm(code[lo:hi], lo))
            calls = [rel[i.address + 1]['symbol'] for i in emitted if i.mnemonic == 'call']
            assert len(calls) == len(roles) and all(s.startswith(p) for s, (_, p) in zip(calls, roles)), (opcode, calls)
            check_body(opcode, emitted, offsets, prefixes)
            if opcode == 620:
                constants = [q['symbol'] for q in fields if lo <= q['offset'] < hi and q['type'] == 'DIR32']
                assert constants == ['?native_speed_override_threshold@th20@@3MB', '?native_one@th20@@3MB']
            print(f'PASS dispatcher {opcode}: {hi-lo}B, {len(roles)} ordered call roles and native field stores')


if __name__ == '__main__':
    main()
