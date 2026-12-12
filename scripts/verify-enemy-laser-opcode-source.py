#!/usr/bin/env python3
"""Check the four inline Laser creation cases against the locked PE."""
import argparse
import re
import struct
import subprocess
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import ROOT, verified_target

# Native hot-case order, with the body end at the next native case head.
CASES = (
    (702, 0, 0x4944C7, 0x494771, 153, 0x47C130, 0x47C4B0),
    (703, 1, 0x494771, 0x494A84, 176, 0x47C030, 0x47C490),
    (713, 3, 0x494A84, 0x494CE7, 137, 0x48B5B0, 0x48B890),
    (711, 2, 0x494CE7, 0x494F52, 141, 0x48B650, 0x48B8B0),
)

# Each entry independently names the ABI role and the native owner.
COMMON = (
    (0x4AB080, '?integer_argument@EnemyState@th20'),
    (0x498B80, '?writable_shot@EnemyState@th20'),
    (0x40B280, '??$<move>@AAU?$pair@PAUEnemyQueuedRecord'),
    (0x48B180, '??$get@$0A@PAUEnemyQueuedRecord'),
    (0x40B280, '??$<move>@AAU?$pair@PAUEnemyQueuedRecord'),
    (0x48B160, '??$get@$00PAUEnemyQueuedRecord'),
    (0x47C570, '??4?$vector@UBulletCommand@th20'),
    (0x429570, '??HVector3@th20'),
    (0x499350, '?position_ref@EnemyState@th20'),
    (0x429570, '??HVector3@th20'),
    (0x438540, '?normalize_angle@th20'),
)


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

    previous_case_end = 0
    for opcode, laser_type, start, end, heads, ctor, dtor in CASES:
        selector = pe.get_data(0x4966B8 - base + opcode - 300, 1)[0]
        pointer = pe.get_data(0x496400 - base + selector * 4, 4)
        assert struct.unpack('<I', pointer) == (start,)
        insns = list(md.disasm(pe.get_data(start - base, end - start), start))
        assert len(insns) == heads and insns[-1].address + insns[-1].size == end
        assert insns[-1].mnemonic == 'jmp' and int(insns[-1].op_str, 16) == 0x4963DF
        native_calls = [int(i.op_str, 16) for i in insns if i.mnemonic == 'call']
        roles = [(ctor, f'??0LaserType{laser_type}Parameters@th20'), *COMMON]
        if laser_type in (1, 3):
            roles.append(COMMON[0])
        roles += [(0x41CA90, '?laser_controller@Context@th20'),
                  (0x4D47F0, '?create_laser@LaserController@th20'),
                  (dtor, f'??1LaserType{laser_type}Parameters@th20')]
        assert native_calls == [address for address, _ in roles], opcode
        assert [i.op_str for i in insns if i.mnemonic == 'comiss'] == ['xmm0, dword ptr [0x56fc00]']
        assert pe.get_data(0x56FC00 - base, 4) == struct.pack('<f', 0.9)
        case = source.split(f'case {opcode}: {{', 1)[1].split('\n    case ', 1)[0]
        assert f'create_laser({laser_type}, &laser)' in case
        print(f'PASS original opcode {opcode}: {heads} CFG heads, {len(roles)} E8, {end - start} bytes')
        if actual_calls is not None:
            candidates = [i for i, symbol in enumerate(actual_calls) if symbol.startswith(roles[0][1])]
            assert len(candidates) == 1, (opcode, candidates)
            start_index, = candidates
            assert start_index >= previous_case_end, opcode
            previous_case_end = start_index + len(roles)
            emitted = actual_calls[start_index:previous_case_end]
            names = [symbol for _, symbol in roles]
            assert len(emitted) == len(names) and all(a.startswith(b) for a, b in zip(emitted, names)), (opcode, emitted)
            print(f'PASS dispatcher opcode {opcode}: {len(roles)} ordered COFF call roles')


if __name__ == '__main__':
    main()
