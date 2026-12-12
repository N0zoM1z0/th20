#!/usr/bin/env python3
"""Check the inline Enemy sound and animation case against the locked PE."""
import argparse
import hashlib
import re
import struct
import subprocess
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from pefile import PE

from project import verified_target

START = 0x48C3F4
POSITION = '?position_ref@EnemyState@th20'
CALLS = (
    (0x48C40F, 0x4292E0, '?position_x@Motion@th20'),
    (0x48C446, 0x426EB0, '?request_effect_at@SoundInf@th20'),
    (0x48C465, 0x499350, POSITION),
    (0x48C475, 0x4560D0, '?squared_distance_xy@geometry@th20'),
    (0x48C4BC, 0x499350, POSITION),
    (0x48C4CC, 0x47A2E0, '?direction_xy@geometry@th20'),
    (0x48C4E6, 0x412730, '?enemy_controller@Context@th20'),
    (0x48C510, 0x4AAE10, '?animation_file@EnemyController@th20'),
    (0x48C521, 0x499350, POSITION),
    (0x48C56D, 0x4790E0, '?spawn@AnimationFile@th20'),
)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
    selector = pe.get_data(0x4966B8 - base + 555 - 300, 1)[0]
    assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * selector, 4)) == (START,)
    raw = pe.get_data(START - base, 388)
    assert hashlib.sha256(raw).hexdigest() == '5ab9c44d05b183785798d82102af4643c853bca652d0766f463c2548686016cd'
    decoded = list(Cs(CS_ARCH_X86, CS_MODE_32).disasm(raw, START))
    assert len(decoded) == 81 and decoded[-1].address + decoded[-1].size == 0x48C578
    assert decoded[-1].mnemonic == 'jmp' and decoded[-1].op_str == '0x4963df'
    assert [(i.address, int(i.op_str, 16)) for i in decoded if i.mnemonic == 'call'] == [
        (site, target) for site, target, _ in CALLS]
    for address, value in ((0x56FBF8, 0.2), (0x56E0F8, -3.1415927410125732), (0x56C8D0, 2.0)):
        assert pe.get_data(address - base, 4) == struct.pack('<f', value)
    print('PASS original Enemy opcode 555: 388B / 81 x86 / 10 E8, branch hash and float inputs')

    if args.object:
        dump = subprocess.check_output(['objdump', '-drw', str(args.object)], text=True)
        marker = '00000000 <?execute_opcode@EnemyState@th20@@QAEHXZ>:'
        assert marker in dump, f'{args.object}: no dispatcher body'
        body = dump.split(marker, 1)[1].split('Disassembly of section', 1)[0]
        calls = re.findall(r'DISP32\s+(\S+)', body)
        hits = [i for i in range(len(calls) - len(CALLS) + 1)
                if all(calls[i + j].startswith(prefix) for j, (_, _, prefix) in enumerate(CALLS))]
        assert len(hits) == 1, hits
        print('PASS dispatcher 555: all 10 ordered COFF call roles')


if __name__ == '__main__':
    main()
