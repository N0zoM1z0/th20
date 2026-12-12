#!/usr/bin/env python3
"""Check inline Enemy script pointers, positions and restarts against the PE."""
import argparse
import importlib.util
import re
import struct
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import verified_target

INTEGER = (0x4AB080, '?integer_argument@EnemyState@th20')
CONTROLLER = (0x412730, '?enemy_controller@Context@th20')
FIND = (0x498A80, '?find@EnemyController@th20')
POSITION = (0x47A2C0, '?position_ref@Enemy@th20')
DESTINATION = (0x4AA980, '?float_argument_destination@EnemyState@th20')
TERMINATE = (0x4973C0, '?terminate_async@EclManager@th20')
RESET = (0x4972C0, '?reset@EclManager@th20')
SELECT = (0x540200, '?select@EclManager@th20')
PHASE = ((0x4989F0, '?state_value@Enemy@th20'), (0x48BD40, '??A?$vector@UEnemyPhase@th20'))
MOVE_PAIR = (0x40B280, '??$<move>@AAU?$pair@PAUEnemyQueuedRecord')
POINTER = (INTEGER, INTEGER, (0x498B80, '?writable_shot@EnemyState@th20'),
           MOVE_PAIR, (0x48B180, '??$get@$0A@PAUEnemyQueuedRecord'),
           MOVE_PAIR, (0x48B160, '??$get@$00PAUEnemyQueuedRecord'),
           (0x486600, '?size@?$vector@UBulletCommand'),
           (0x4862F0, '?resize@?$vector@UBulletCommand'), (0x47C6C0, '??A?$vector@UBulletCommand'))
CASES = (
    (632, 0x493831, 0x49392D, 62, POINTER),
    (801, 0x495DDE, 0x495E86, 32, (CONTROLLER, INTEGER, FIND, POSITION, DESTINATION, POSITION, DESTINATION)),
    (802, 0x495E86, 0x495FC1, 66, (INTEGER, CONTROLLER, (0x485660, '?selected@EnemyController@th20'),
                                  *PHASE, *PHASE, TERMINATE, RESET, *PHASE, SELECT)),
    (800, 0x495FC1, 0x496051, 30, (CONTROLLER, INTEGER, FIND, TERMINATE, RESET, SELECT)),
)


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
        j = next(i for i, ins in enumerate(entry) if ins.mnemonic == 'jmp' and 'eax*4' in ins.op_str)
        table = rel[entry[j].address+3]['section_delta']
        selector_table = rel[entry[j-1].address+3]['section_delta']
        destinations = [rel[i]['section_delta'] for i in range(table, selector_table, 4)]
    for opcode, start, end, heads, roles in CASES:
        selector = pe.get_data(0x4966B8 - base + opcode - 300, 1)[0]
        assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * selector, 4)) == (start,)
        instructions = list(md.disasm(pe.get_data(start - base, end - start), start))
        assert len(instructions) == heads and instructions[-1].address + instructions[-1].size == end
        assert instructions[-1].mnemonic == 'jmp' and instructions[-1].op_str == '0x4963df'
        assert [int(i.op_str, 16) for i in instructions if i.mnemonic == 'call'] == [a for a, _ in roles]
        print(f'PASS original opcode {opcode}: {end - start}B / {heads} x86 / {len(roles)} direct E8')
        if args.object:
            lo = destinations[code[selector_table+opcode-300]]
            hi = min(pc for pc in [*destinations, table] if pc > lo)
            emitted = list(md.disasm(code[lo:hi], lo))
            calls = [rel[i.address+1]['symbol'] for i in emitted if i.mnemonic == 'call']
            assert len(calls) == len(roles) and all(s.startswith(p) for s, (_, p) in zip(calls, roles)), (opcode, calls)
            print(f'PASS dispatcher {opcode}: {len(roles)} ordered COFF call roles at its primary destination')


if __name__ == '__main__':
    main()
