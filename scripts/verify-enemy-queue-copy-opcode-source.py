#!/usr/bin/env python3
"""Check inline Enemy opcode 614 against the locked PE."""
import argparse
import hashlib
import re
import struct
import subprocess
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import verified_target

INTEGER = (0x4AB080, '?integer_argument@EnemyState@th20')
BEGIN = (0x497E70, '?begin@?$forward_list@UEnemyQueuedRecord')
GROW = ((0x4981C0, '?end@?$forward_list@UEnemyQueuedRecord'), BEGIN,
        (0x48B0C0, '??$distance@V?$_Flist_iterator'),
        (0x49C280, '?resize@?$forward_list@UEnemyQueuedRecord'))
WALK = ((0x40C080, '?__autoclassinit2@?$_Flist_iterator'), BEGIN,
        (0x48A820, '??$advance@V?$_Flist_iterator'))
DEREF = (0x48BDC0, '??D?$_Flist_iterator')
ROLES = (INTEGER, INTEGER, *GROW, *GROW, *WALK, *WALK, DEREF, DEREF,
         (0x48BC00, '??4EnemyQueuedRecord@th20'))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='also check the pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0])
    base = pe.OPTIONAL_HEADER.ImageBase
    selector = pe.get_data(0x4966B8 - base + 614 - 300, 1)[0]
    assert struct.unpack('<I', pe.get_data(0x496400 - base + 4 * selector, 4)) == (0x4925C7,)
    raw = pe.get_data(0x4925C7 - base, 572)
    assert hashlib.sha256(raw).hexdigest() == '86502facaafd3ae67358babf1d91fb44682ce14248911264714d48ccf29ebfa9'
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    instructions = list(md.disasm(raw, 0x4925C7))
    assert len(instructions) == 129 and instructions[-1].address + instructions[-1].size == 0x492803
    assert instructions[-1].mnemonic == 'jmp' and instructions[-1].op_str == '0x4963df'
    assert [int(i.op_str, 16) for i in instructions if i.mnemonic == 'call'] == [a for a, _ in ROLES]
    advance = list(md.disasm(pe.get_data(0x48A820 - base, 126), 0x48A820))
    assert any(a.mnemonic == 'cmp' and a.op_str == 'dword ptr [ebp + 0xc], 0'
               and b.mnemonic == 'jbe' for a, b in zip(advance, advance[1:]))
    print('PASS original opcode 614: 572B / 129 x86 / 19 direct E8 and branch SHA-256')

    if args.object:
        dump = subprocess.check_output(['objdump', '-drw', str(args.object)], text=True)
        marker = '00000000 <?execute_opcode@EnemyState@th20@@QAEHXZ>:'
        assert marker in dump, f'{args.object}: no dispatcher body'
        body = dump.split(marker, 1)[1].split('Disassembly of section', 1)[0]
        names = re.findall(r'DISP32\s+(\S+)', body)
        hits = [i for i in range(len(names) - len(ROLES) + 1)
                if all(names[i+j].startswith(prefix) for j, (_, prefix) in enumerate(ROLES))]
        assert len(hits) == 1, hits
        start, = hits
        for i, (address, _) in enumerate(ROLES):
            if address == 0x48A820:
                assert names[start+i].endswith('I@Z'), 'native std::advance count is unsigned'
        print('PASS dispatcher 614: 19 ordered COFF call roles and unsigned iterator advance')


if __name__ == '__main__':
    main()
