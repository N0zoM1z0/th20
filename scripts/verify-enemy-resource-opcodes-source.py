#!/usr/bin/env python3
"""Check the Enemy resource, callback, and score-popup cases and callback table."""
import argparse
import hashlib
import importlib.util
import re
import struct
import subprocess
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import verified_target

CASES = {
    622: (140, 0x495BF4, 43, 10, 'aef2e0b7a2d608ab86a3630f0b5b4e84eb59f1b91d1aa51f34219234f22975b8', (0x4AB080, 0x4773C0)),
    623: (141, 0x48C1CF, 66, 14, '3a35a55540487648bf85f0f3e08293921e617bf12c15b839522eb701f8a021f7', (0x412730, 0x4AB080, 0x49C4B0)),
    624: (142, 0x490A69, 65, 11, 'a84645192c21427bba43a51274d7894fede5940a269e6fcd7494a31f1e8ce473', (0x4AB080,)),
    625: (143, 0x490AEB, 49, 9, '57d2d32fe3289e10e2ef204dd16e2306f87b536de45c13ba363ff57d2e1130c1', (0x4AB080,)),
    626: (144, 0x490B1C, 49, 9, '8764a0be97013580c7cb387b7a9845fefb99e7b14f94ced6a1d6ff76d6057906', (0x4AB080,)),
    629: (147, 0x490B4D, 46, 10, '37da451d83dfe772964395e1cab473a5f784646198a6310eb5ca89fd475b3943', (0x4AB080,)),
    630: (148, 0x48C24A, 109, 24, '664b6390a104a5d366a94e921220b980d3c8644bb9370484b84da12620b6fbd4',
          (0x4AB080, 0x488550, 0x421810, 0x499350, 0x510710)),
    631: (149, 0x490AAA, 65, 11, '9229e9fbaf0a00c23b845e92c599b4023c076bddbfc87418b02f446f7aa13098', (0x4AB080,)),
}
ROLES = {
    0x4AB080: '?integer_argument@EnemyState@th20',
    0x4773C0: '?select_record@StageResourceOwner@th20',
    0x412730: '?enemy_controller@Context@th20',
    0x49C4B0: '?set_field_84_bit_0@EnemyController@th20',
    0x488550: '?add_score@Session@th20',
    0x421810: '?item_reward_popup_queue@Context@th20',
    0x499350: '?position_ref@EnemyState@th20',
    0x510710: '?enqueue@ItemRewardPopupQueue@th20@@QAEXPBUVector3@2@HI@Z',
}
TABLE = 0x56FE8C
CALLBACKS = (('?clear_bullets_in_animation_rectangle@EnemyState@th20@@QAEHXZ', 0x488B80),
             ('?clear_all_bullets_for_enemy_clear@EnemyState@th20@@QAEHXZ', 0x488E80))


def check_body(opcode, body, zero):
    assert body[-1].mnemonic == 'jmp' and int(body[-1].op_str, 16) == zero
    assert [i for i in body if i.mnemonic.startswith('j')] == body[-1:]
    assert [i.op_str for i in body if i.mnemonic == 'push' and (i.op_str.isdecimal() or i.op_str == '-1')] == (
        ['0', '-1'] if opcode == 630 else ['0'])
    if opcode in (624, 631):
        assert re.fullmatch(r'dword ptr \[e(?:ax|cx|dx) \+ 0x2e0\], e(?:ax|cx|dx)', body[-4].op_str)
        assert body[-2].op_str.endswith(f' + 0x2d8], {int(opcode == 631)}')
    if opcode in (625, 626):
        assert re.fullmatch(r'dword ptr \[e(?:ax|cx|dx) \+ ' + ('0x2dc' if opcode == 625 else '0x2e4')
                            + r'\], e(?:ax|cx|dx)', body[-2].op_str)
    indirect = [i for i in body if i.mnemonic == 'call' and i.bytes[0] != 0xE8]
    if opcode == 629:
        assert indirect == body[-3:-2]
        assert body[-4].op_str.startswith(indirect[0].op_str + ', dword ptr [eax*4')
    else:
        assert not indirect
    if opcode == 630:
        calls = [k for k, i in enumerate(body) if i.mnemonic == 'call']
        params = [i.op_str for i in body[calls[-2]+1:calls[-1]] if i.mnemonic == 'push']
        assert len(params) == 3 and params[0] == '-1'  # Last argument is color.


def check_table(path, native):
    obj = path.read_bytes()
    sections = list(struct.iter_unpack('<8sIIIIIIHHI', obj[20:20+40*struct.unpack_from('<H', obj, 2)[0]]))
    symbols = subprocess.check_output(['objdump', '-t', str(path)], text=True)
    section, start = re.search(r'\(sec\s+(\d+)\)[^\n]+0x([0-9a-f]+) \?enemy_clear_callbacks@', symbols).groups()
    options = re.search(r'\(sec\s+(\d+)\)[^\n]+0x([0-9a-f]+) \?enemy_callback_options@', symbols).groups()
    assert options[0] == section and int(options[1], 16) == int(start, 16)+12
    name, _, _, size, raw, reloc_start, _, reloc_count, _, _ = sections[int(section)-1]
    offset = int(start, 16)
    assert name.rstrip(b'\0') == b'.rdata' and offset+40 <= size
    data = bytearray(obj[raw+offset:raw+offset+40])
    relocs = struct.iter_unpack('<IIH', obj[reloc_start:reloc_start+10*reloc_count])
    entries = {a-offset: (symbol, kind) for a, symbol, kind in relocs if offset <= a < offset+40}
    assert set(entries) == {4, 8}
    for i, (name, _) in enumerate(CALLBACKS, 1):
        symbol, kind = entries[4*i]
        assert kind == 0x0006  # IMAGE_REL_I386_DIR32
        assert re.search(rf'^\[\s*{symbol}\][^\n]+ {re.escape(name)}$', symbols, re.M)
    assert data == bytes(40)
    struct.pack_into('<II', data, 4, *(address for _, address in CALLBACKS))
    assert data == native
    print('PASS callback data: all 40 bytes and both independently identified callback relocations')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0], fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    selector = pe.get_data(0x4966B8-base, 704)
    pointers = struct.unpack('<174I', pe.get_data(0x496400-base, 696))
    original_table = pe.get_data(TABLE-base, 40)
    assert original_table == struct.pack('<10I', 0, *(address for _, address in CALLBACKS), *([0]*7))
    assert pe.get_data(TABLE-base+40, 10) == b'MBossDead\0'
    pe.parse_data_directories(directories=[5])
    assert {r.rva+base: r.type for block in pe.DIRECTORY_ENTRY_BASERELOC for r in block.entries
            if TABLE <= r.rva+base < TABLE+40} == {TABLE+4: 3, TABLE+8: 3}
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    enqueue = list(md.disasm(pe.get_data(0x510710-base, 255), 0x510710))
    assert any(i.mnemonic == 'cmp' and i.op_str == 'dword ptr [ebp + 0xc], 0' for i in enqueue)
    assert any(i.mnemonic == 'mov' and i.op_str == 'eax, dword ptr [ebp + 0x10]' for i in enqueue)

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
        got_selector = rel[entry[j-1].address+3]['section_delta']
        heads = [rel[q]['section_delta'] for q in range(table, got_selector, 4)]
        zero = int(next(i.op_str for i in entry[:j] if i.mnemonic == 'ja'), 16)

    entries = set()
    for op, (index, start, size, count, digest, targets) in CASES.items():
        assert selector[op-300] == index and pointers[index] == start
        raw = pe.get_data(start-base, size)
        assert hashlib.sha256(raw).hexdigest() == digest
        body = list(md.disasm(raw, start))
        assert len(body) == count and body[-1].address+body[-1].size == start+size
        assert tuple(int(i.op_str, 16) for i in body if i.mnemonic == 'call' and i.bytes[0] == 0xE8) == targets
        check_body(op, body, 0x4963DF)
        print(f'PASS native resource/callback opcode {op}: {size}B / {count} x86 / {len(targets)} E8')
        if args.object:
            lo = heads[code[got_selector+op-300]]
            assert lo not in entries, (op, 'merged native case')
            entries.add(lo)
            hi = min(pc for pc in [*heads, table] if pc > lo)
            emitted = list(md.disasm(code[lo:hi], lo))
            calls = [rel[i.address+1]['symbol'] for i in emitted if i.mnemonic == 'call' and i.bytes[0] == 0xE8]
            assert len(calls) == len(targets) and all(s.startswith(ROLES[a]) for s, a in zip(calls, targets)), (op, calls)
            check_body(op, emitted, zero)
            if op in (624, 625, 626, 629, 631):
                lookup = next(i for i in emitted if 'dword ptr [eax*4' in i.op_str)
                reloc = rel[lookup.address+3]
                wanted = '?enemy_callback_options@' if op in (625, 626) else '?enemy_clear_callbacks@'
                assert reloc['type'] == 'DIR32' and reloc['symbol'].startswith(wanted)
                assert struct.unpack_from('<I', code, lookup.address+3)[0] == (4 if op == 626 else 0)
            print(f'PASS dispatcher {op}: {hi-lo}B, native call roles and operands')
    if args.object:
        check_table(args.object, original_table)


if __name__ == '__main__':
    main()
