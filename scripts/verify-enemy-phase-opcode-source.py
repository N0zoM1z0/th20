#!/usr/bin/env python3
"""Verify the inline Enemy phase cases against the locked PE."""
import argparse
import hashlib
import re
import struct
import subprocess
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from pefile import PE

from project import verified_target

INTEGER = (0x4AB080, '?integer_argument@EnemyState@th20')
PHASE = (0x4AB650, '?configure_phase@Enemy@th20')
TIMEOUT = (0x4AB780, '?configure_timeout@Enemy@th20')
MODE = (0x488850, '?field_70_is_two@Session@th20')
FIELD_1F4 = (0x474D60, '?clamped_field_1f4@Session@th20')
FIELD_1FC = (0x499330, '?clamped_field_1fc@Session@th20')
SPECIAL = [FIELD_1F4, FIELD_1FC, INTEGER, INTEGER, PHASE,
           INTEGER, INTEGER, PHASE, INTEGER, TIMEOUT]
CASES = (
    (514, 0x493B74, 736, 171, '55c5a73a8eb46f8789fc65f7de00c7d563a97a1402b6d2d8dc928a03283feb7d',
     [MODE, *SPECIAL, *SPECIAL, INTEGER, INTEGER, INTEGER, PHASE]),
    (521, 0x493E54, 88, 20, 'a23b78db5c500c9b64138b193847123fd66c1b98eab93fa4489334121b17d5b3',
     [INTEGER, TIMEOUT]),
)
STRINGS = {
    0x56FEB4: b'MBossDead\0',
    0x56FEC0: b'BossDead\0',
    0x56FECC: b'BossEscapeSpell\0',
    0x56FEDC: b'MBossBDead\0',
}


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    for address, value in STRINGS.items():
        assert pe.get_data(address - base, len(value)) == value
    names = []
    for opcode, start, size, count, digest, roles in CASES:
        selector = pe.get_data(0x4966B8 - base + opcode - 300, 1)[0]
        assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * selector, 4)) == (start,)
        raw = pe.get_data(start - base, size)
        assert len(raw) == size and hashlib.sha256(raw).hexdigest() == digest
        instructions = list(md.disasm(raw, start))
        assert len(instructions) == count and instructions[-1].address + instructions[-1].size == start + size
        assert instructions[-1].mnemonic == 'jmp' and instructions[-1].op_str == '0x4963df'
        assert [int(i.op_str, 16) for i in instructions if i.mnemonic == 'call'] == [a for a, _ in roles]
        names.extend(name for _, name in roles)
        print(f'PASS original opcode {opcode}: {size}B / {count} x86 / {len(roles)} E8')

    if args.object:
        dump = subprocess.check_output(['objdump', '-drw', str(args.object)], text=True)
        marker = '00000000 <?execute_opcode@EnemyState@th20@@QAEHXZ>:'
        assert marker in dump, f'{args.object}: no dispatcher body'
        body = dump.split(marker, 1)[1].split('Disassembly of section', 1)[0]
        calls = re.findall(r'DISP32\s+(\S+)', body)
        hits = [i for i in range(len(calls) - len(names) + 1)
                if all(calls[i+j].startswith(name) for j, name in enumerate(names))]
        assert len(hits) == 1, hits
        print(f'PASS dispatcher 514/521: {len(names)} ordered COFF call roles')


if __name__ == '__main__':
    main()
