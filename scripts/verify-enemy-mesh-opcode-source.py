#!/usr/bin/env python3
"""Check the inline Enemy mesh case against the locked PE."""
import argparse
import hashlib
import re
import struct
import subprocess
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from pefile import PE

from project import verified_target

START = 0x495A9A
CALLS = (
    (0x495AAD, 0x48AF30, '??$release_object@UEnemyMeshOwner@th20'),
    (0x495ACD, 0x48B010, '??$allocate_object@UEnemyMeshOwner@th20'),
    (0x495AF8, 0x4AAFB0, '?float_argument@EnemyState@th20'),
    (0x495B3D, 0x4AB080, '?integer_argument@EnemyState@th20'),
    (0x495B75, 0x452F20, '??4Angle@th20'),
    (0x495B92, 0x452F20, '??4Angle@th20'),
    (0x495BD0, 0x4712D0, '??$allocate_object@VRenderMesh@th20@@HHHH@DiagnosticAllocator@th20'),
)
OWNER_LABEL = rb'D:\cygwin\home\zun\prog\th20\src\game\ecl.cpp:2387 EnemyDataInf::BossRenderInf' + b'\0'
RENDER_LABEL = rb'D:\cygwin\home\zun\prog\th20\src\game\ecl.cpp:2395 RenderMeshInf' + b'\0'


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
    selector = pe.get_data(0x4966B8 - base + 621 - 300, 1)[0]
    assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * selector, 4)) == (START,)
    raw = pe.get_data(START - base, 346)
    assert hashlib.sha256(raw).hexdigest() == 'd67fb1c10517cb0b3f45d27f2347427d8680935751b62a62ac5e18fc00756f6e'
    decoded = list(Cs(CS_ARCH_X86, CS_MODE_32).disasm(raw, START))
    assert len(decoded) == 70 and decoded[-1].address + decoded[-1].size == 0x495BF4
    assert decoded[-1].mnemonic == 'jmp' and decoded[-1].op_str == '0x4963df'
    assert [(i.address, int(i.op_str, 16)) for i in decoded if i.mnemonic == 'call'] == [
        (site, target) for site, target, _ in CALLS]
    for address, data in ((0x56FEE8, OWNER_LABEL), (0x56FF38, RENDER_LABEL),
                          (0x56CD90, struct.pack('<f', 16.0)), (0x56E0E8, bytes(4))):
        assert pe.get_data(address - base, len(data)) == data
    print('PASS original Enemy opcode 621: 346B / 70 x86 / 7 E8, branch hash and data inputs')

    if args.object:
        dump = subprocess.check_output(['objdump', '-drw', str(args.object)], text=True)
        marker = '00000000 <?execute_opcode@EnemyState@th20@@QAEHXZ>:'
        assert marker in dump, f'{args.object}: no dispatcher body'
        body = dump.split(marker, 1)[1].split('Disassembly of section', 1)[0]
        calls = re.findall(r'DISP32\s+(\S+)', body)
        hits = [i for i in range(len(calls) - len(CALLS) + 1)
                if all(calls[i + j].startswith(prefix) for j, (_, _, prefix) in enumerate(CALLS))]
        assert len(hits) == 1, hits
        print('PASS dispatcher 621: all seven ordered COFF call roles')


if __name__ == '__main__':
    main()
