#!/usr/bin/env python3
"""Check the shared Enemy card-start case against the locked PE."""
import argparse
import hashlib
import re
import struct
import subprocess
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from pefile import PE

from project import verified_target

START = 0x494170
OPCODES = (522, 528, 531, 532, 533)
INTEGER = '?integer_argument@EnemyState@th20'
MODE = '?mode@Session@th20'
CALLS = (
    (0x49417E, 0x544760, '_memset'),
    (0x49423F, 0x4AB080, INTEGER),
    (0x494285, 0x4640A0, MODE),
    (0x49429D, 0x4640A0, MODE),
    (0x4942B9, 0x4640A0, MODE),
    (0x4942DA, 0x411700, '?card@Context@th20'),
    (0x4942ED, 0x4AB080, INTEGER),
    (0x494300, 0x4AB080, INTEGER),
    (0x49432D, 0x487C30, '?start_spell@Card@th20'),
    (0x49434C, 0x49C360, '?set_scaled_enabled@EnemyHealth@th20'),
    (0x49436E, 0x40C300, '?get_health@EnemyHealth@th20'),
    (0x49437A, 0x49C340, '?set_scaled_health@EnemyHealth@th20'),
    (0x49438D, 0x423520, '??4Timer@th20@@QAEXH@Z'),
)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
    for opcode in OPCODES:
        selector = pe.get_data(0x4966B8 - base + opcode - 300, 1)[0]
        assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * selector, 4)) == (START,)
    raw = pe.get_data(START - base, 552)
    assert len(raw) == 552
    assert hashlib.sha256(raw).hexdigest() == '0d723e73cdf35e9ae046f705434487b327ddf426ac2a9f9847b27916239d0307'
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    instructions = list(md.disasm(raw, START))
    assert len(instructions) == 114 and instructions[-1].address + instructions[-1].size == 0x494398
    assert instructions[-1].mnemonic == 'jmp' and instructions[-1].op_str == '0x4963df'
    assert [(i.address, int(i.op_str, 16)) for i in instructions if i.mnemonic == 'call'] == [
        (site, target) for site, target, _ in CALLS]
    print('PASS original shared card-start branch: 552B / 114 x86 / 13 direct E8')

    if args.object:
        dump = subprocess.check_output(['objdump', '-drw', str(args.object)], text=True)
        marker = '00000000 <?execute_opcode@EnemyState@th20@@QAEHXZ>:'
        assert marker in dump, f'{args.object}: no dispatcher body'
        body = dump.split(marker, 1)[1].split('Disassembly of section', 1)[0]
        calls = re.findall(r'DISP32\s+(\S+)', body)
        hits = [i for i in range(len(calls) - len(CALLS) + 1)
                if all(calls[i + j].startswith(prefix) for j, (_, _, prefix) in enumerate(CALLS))]
        assert len(hits) == 1, hits
        print('PASS dispatcher 522/528/531/532/533: 13 ordered COFF call roles')


if __name__ == '__main__':
    main()
