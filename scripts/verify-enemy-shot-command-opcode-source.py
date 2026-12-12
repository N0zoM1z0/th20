#!/usr/bin/env python3
"""Check Enemy shot reset, fire and command cases against the locked PE."""
import argparse
import re
import struct
import subprocess
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import ROOT, verified_target

INTEGER = (0x4AB080, '?integer_argument@EnemyState@th20')
FLOAT = (0x4AAFB0, '?float_argument@EnemyState@th20')
INDEX = (0x47C6C0, '??A?$vector@UBulletCommand@th20')
PAIR = [INTEGER, (0x498B80, '?writable_shot@EnemyState@th20'),
        (0x40B280, '??$<move>@AAU?$pair@PAUEnemyQueuedRecord'),
        (0x48B180, '??$get@$0A@PAUEnemyQueuedRecord'),
        (0x40B280, '??$<move>@AAU?$pair@PAUEnemyQueuedRecord'),
        (0x48B160, '??$get@$00PAUEnemyQueuedRecord')]
RESET = [*PAIR, (0x47BD20, '??0ShotParameters@th20'), (0x47BB90, '??0EtamaArgInf@@'),
         (0x48BB00, '??4EtamaArgInf@@'), (0x47C450, '??1EtamaArgInf@@')]
BULLET_CONTROLLER = (0x40C300, '?bullet_controller@Context@th20')
SET_SCALAR = (0x49C740, '?set_scalar_48@BulletController@th20')
VECTOR_ADD = (0x429570, '??HVector3@th20')
FIRE = [INTEGER, (0x498D10, '?shared_shot@EnemyState@th20'), *PAIR[2:],
        VECTOR_ADD, (0x40BDA0, '?position_ref@Motion@th20'), VECTOR_ADD,
        BULLET_CONTROLLER, SET_SCALAR, BULLET_CONTROLLER,
        (0x47B850, '??0?$shared_ptr@UEtamaArgInf@@@std@@QAE@ABV01@@Z'),
        (0x481780, '?fire@BulletController@th20'), BULLET_CONTROLLER, SET_SCALAR]
COMMAND = [*PAIR, INTEGER, (0x486600, '?size@?$vector@UBulletCommand@th20'),
           (0x4862F0, '?resize@?$vector@UBulletCommand@th20'),
           *([INTEGER, INDEX] * 6), *([FLOAT, INDEX] * 4)]


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    source = (ROOT / 'src/EnemyStateExecuteOpcode.cpp').read_text()
    actual_calls = None
    if args.object:
        dump = subprocess.check_output(['objdump', '-drw', str(args.object)], text=True)
        marker = '00000000 <?execute_opcode@EnemyState@th20@@QAEHXZ>:'
        assert marker in dump, f'{args.object}: no dispatcher body'
        body = dump.split(marker, 1)[1].split('Disassembly of section', 1)[0]
        actual_calls = re.findall(r'DISP32\s+(\S+)', body)

    for opcodes, start, end, count, roles in (
        ((600,), 0x492434, 0x4925C7, 90, RESET),
        ((601,), 0x492803, 0x492A54, 136, FIRE),
        ((609, 610, 611, 612), 0x4931DD, 0x49378E, 314, COMMAND),
    ):
        for opcode in opcodes:
            selector = pe.get_data(0x4966B8 - base + opcode - 300, 1)[0]
            assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * selector, 4)) == (start,)
            assert f'case {opcode}:' in source
        instructions = list(md.disasm(pe.get_data(start - base, end - start), start))
        assert len(instructions) == count and instructions[-1].address + instructions[-1].size == end
        assert instructions[-1].op_str == '0x4963df' and instructions[-1].mnemonic == 'jmp'
        calls = [int(i.op_str, 16) for i in instructions if i.mnemonic == 'call']
        assert calls == [address for address, _ in roles], opcodes
        label = '/'.join(map(str, opcodes))
        print(f'PASS original Enemy {label} at {start:#010x}: {end - start}B / {count} x86 / {len(roles)} E8')
        if actual_calls is not None:
            candidates = [i for i in range(len(actual_calls) - len(roles) + 1)
                          if all(actual_calls[i + j].startswith(prefix) for j, (_, prefix) in enumerate(roles))]
            assert len(candidates) == 1, (opcodes, candidates)
            print(f'PASS dispatcher {label}: {len(roles)} ordered COFF call roles')


if __name__ == '__main__':
    main()
