#!/usr/bin/env python3
"""Check inline Enemy fog, membership, controller and live position cases."""
import argparse
import hashlib
import importlib.util
import re
import struct
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from pefile import PE

from project import verified_target

CASES = {
    320: (14, 0x48C2C8, 195, 40, '77b18c62d8985466fa617599a2131d8594e975c5206e4a6b95d8a04f7bc1dc18',
          (0x4AB080, 0x4AAFB0, 0x48BCE0, 0x4AAFB0, 0x48BCE0, 0x48BCE0), (0, 1, 2)),
    322: (15, 0x48C578, 73, 16, '16cccd026109d8d156e944b5d24f8c5c226da11da35a43528b2802339489c8d9',
          (0x4AB080, 0x4AB080, 0x48BCE0), (1, 0)),
    323: (16, 0x48C3BD, 55, 11, '7335583fa406160bcab5642beb57647f29b9ee186d8eb1a920522b63622e9143',
          (0x4AB080, 0x4AB080), (0, 1)),
    324: (17, 0x4960C1, 276, 53, 'e6f47339bcd51d0e79eee86cf3040af132dfc390128055edb3602f574fbad9ce',
          (0x412730, 0x4AB080, 0x498A80, 0x47A2C0, 0x4AA980, 0x47A2C0, 0x4AA980,
           0x499350, 0x4AA980, 0x499350, 0x4AA980), (2, 0, 1, 0, 1)),
    344: (25, 0x496051, 112, 23, 'd745dda78e461e22cf35d91f49ac6345af7fc4e7c36abd05aa5dbecd55bccfca',
          (0x412730, 0x4AB080, 0x498A80, 0x4AA9E0), (1, 0)),
    517: (67, 0x493F8E, 99, 25, '941d85a68d8f8fae3de73cb47354b98aff0faac1c52601f3495b04edf8348666',
          (0x4AB080, 0x4AB080, 0x4AB080, 0x4250F0), (2, 1, 0, 0, 0, 0, 1)),
    518: (68, 0x493FF1, 142, 31, 'a43172bb01d11e0bba06566c2faefb7d89e45a7695ebb3a648060721a5458ce4',
          (0x4AB080, 0x4B9740, 0x40C300, 0x47CB90, 0x41CA90, 0x4C9490, 0x412730, 0x4A4A20), (0, 0, 0, 0)),
    549: (95, 0x495D7F, 95, 20, '94b89a73ee263e02923ec465dfaada31723c147463a95e99b68fe07b02e77b87',
          (0x412730, 0x4AB080, 0x49BF00, 0x4AA9E0), (1, 0)),
    551: (97, 0x495C1F, 257, 58, '9d0a1a47670fbca33a9ba4ec3a3f90e8178448d6048d078e97a4feba569234d0',
          (0x425CC0, 0x4AB080, 0x4AB080, 0x4AB080, 0x45D650, 0x4AAFB0, 0x4AAFB0, 0x4718D0, 0x49C5B0), (0, 1, 2, 4, 3)),
    553: (99, 0x495860, 66, 14, '4030df83f9633828d0156d8759983656132a5c4e45d94b5d21a91c143942165f',
          (0x412730, 0x4AB080, 0x49C490), (0,)),
    554: (100, 0x4961D5, 106, 22, 'd43e9bc1b266c2d0765936e696da08cc6f3f961425a30492e631ef5f156ffb27',
          (0x40C300, 0x4AAFB0, 0x4AAFB0, 0x486480), (1, 0)),
    617: (135, 0x4958C3, 203, 41, '495e3bf841a650d5b5ba51ce400eac059768f8557e0977d941cfb59aec965ff9',
          (0x40FF90, 0x460850, 0x4AAFB0, 0x40FF90, 0x460850, 0x4AAFB0, 0x459280, 0x4AA980), (1, 2, 0)),
}
ROLES = {
    0x412730: '?enemy_controller@Context@th20',
    0x40C300: '?bullet_controller@Context@th20',
    0x4AB080: '?integer_argument@EnemyState@th20',
    0x4AAFB0: '?float_argument@EnemyState@th20',
    0x4AA9E0: '?integer_argument_destination@EnemyState@th20',
    0x4AA980: '?float_argument_destination@EnemyState@th20',
    0x49BF00: '?has_identifier@EnemyController@th20',
    0x425CC0: '??0PackedColor@th20',
    0x45D650: '??4PackedColor@th20',
    0x4718D0: '??0FogValue@th20',
    0x49C5B0: '?set_fog@StageResourceOwner@th20',
    0x49C490: '?set_field_88@EnemyController@th20',
    0x486480: '?set_vector_4c@BulletController@th20',
    0x40FF90: '?player@Context@th20',
    0x460850: '?position_ref@Player@th20',
    0x459280: '?arctangent@scalar_math@th20',
    0x48BCE0: '??A?$vector@UEnemyAnimationLink@th20',
    0x498A80: '?find@EnemyController@th20',
    0x47A2C0: '?position_ref@Enemy@th20',
    0x499350: '?position_ref@EnemyState@th20',
    0x4250F0: '?screen_factory_4250f0@th20',
    0x4B9740: '?set_dialogue_command_4b9740@FrontInf@th20',
    0x47CB90: '?cancel_all@BulletController@th20',
    0x41CA90: '?laser_controller@Context@th20',
    0x4C9490: '?cancel_all@LaserController@th20',
    0x4A4A20: '?clear@EnemyController@th20',
}


def check_body(opcode, body, operands, exit_pc):
    assert body[-1].mnemonic == 'jmp' and int(body[-1].op_str, 16) == exit_pc
    branches = [i for i, x in enumerate(body) if x.mnemonic.startswith('j')]
    assert tuple(int(x.op_str) for x in body if x.mnemonic == 'push' and x.op_str.isdecimal()) == operands
    calls = [i for i, x in enumerate(body) if x.mnemonic == 'call']
    if opcode in (324, 344):
        cond, join, _ = (body[i] for i in branches)
        assert cond.mnemonic == 'je' and join.mnemonic == 'jmp'
        if opcode == 324:
            assert calls[2] < branches[0] < calls[3] < calls[6] < branches[1] < calls[7]
            assert int(cond.op_str, 16) == body[branches[1]+1].address
            assert int(join.op_str, 16) == body[-1].address
            for c in calls[4::2]:
                assert body[c+2].op_str.startswith('dword ptr [eax], xmm0')
        else:
            assert body[branches[0]-1].op_str == 'eax, eax'
            assert body[branches[0]+1].op_str.endswith('], 1')
            assert int(cond.op_str, 16) == body[branches[1]+1].address
            assert body[branches[1]+1].op_str.endswith('], 0')
            assert int(join.op_str, 16) == body[branches[1]+2].address
    else:
        assert branches == [len(body)-1]
    if opcode == 320:
        for call, offset in zip((calls[2], calls[4], calls[5]), ('4', '8', '0xc')):
            assert body[call+2].op_str.startswith(f'dword ptr [eax + {offset}],')
    elif opcode == 322:
        assert body[calls[-1]+2].op_str.startswith('dword ptr [eax + 0x10],')
    elif opcode == 323:
        for call, offset in zip(calls, (0x258, 0x254)):
            assert re.match(rf'dword ptr \[e(?:ax|cx|dx) \+ {offset:#x}\], eax', body[call+2].op_str)
    elif opcode == 517:
        assert body[calls[-1]+1].op_str == 'esp, 0x1c'
    elif opcode == 549:
        assert body[calls[2]+1].mnemonic == 'movzx' and body[calls[2]+1].op_str.endswith(', al')
        assert body[-2].mnemonic == 'mov' and body[-2].op_str.startswith('dword ptr [eax], ')
    elif opcode == 551:
        slots = [int(re.search(r'\[ebp - (0x[0-9a-f]+)\]', x.op_str)[1], 16)
                 for x in body[calls[6]:calls[7]] if x.mnemonic == 'movzx' and 'byte ptr' in x.op_str]
        assert len(slots) == 4 and slots == list(range(slots[-1]-3, slots[-1]+1))
        assert sum(x.mnemonic == 'cvtsi2ss' for x in body[calls[6]:calls[7]]) == 4
    elif opcode == 617:
        for first, read, end, lane in ((1, 2, 3, '[esi]'), (4, 5, 6, '[esi + 4]')):
            assert any(x.mnemonic == 'mov' and x.op_str == 'esi, eax' for x in body[calls[first]+1:calls[read]])
            assert any(x.mnemonic == 'movss' and x.op_str.endswith(lane) for x in body[calls[read]+1:calls[end]])
        assert body[-2].mnemonic == 'movss' and body[-2].op_str.startswith('dword ptr [eax], ')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='pinned MSVC dispatcher object')
    args = parser.parse_args()
    pe = PE(data=verified_target()[0], fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    selectors = pe.get_data(0x4966B8-base, 704)
    pointers = struct.unpack('<174I', pe.get_data(0x496400-base, 696))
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
        selector = rel[entry[j-1].address+3]['section_delta']
        heads = [rel[q]['section_delta'] for q in range(table, selector, 4)]
        zero = int(next(ins.op_str for ins in entry[:j] if ins.mnemonic == 'ja'), 16)

    for op, (index, start, size, count, digest, targets, operands) in CASES.items():
        assert selectors[op-300] == index and pointers[index] == start
        raw = pe.get_data(start-base, size)
        assert hashlib.sha256(raw).hexdigest() == digest
        body = list(md.disasm(raw, start))
        assert len(body) == count and body[-1].address+body[-1].size == start+size
        assert tuple(int(i.op_str, 16) for i in body if i.mnemonic == 'call') == targets
        check_body(op, body, operands, 0x4963DF)
        if op == 551:
            assert body[-4].op_str == 'ecx, dword ptr [0x5c069c]'
        elif op == 518:
            assert any(i.op_str == 'ecx, dword ptr [0x5c06a4]' for i in body)
        print(f'PASS original opcode {op}: {size}B / {count} x86 / {len(targets)} E8')
        if args.object:
            lo = heads[code[selector+op-300]]
            hi = min(pc for pc in [*heads, table] if pc > lo)
            emitted = list(md.disasm(code[lo:hi], lo))
            calls = [rel[i.address+1]['symbol'] for i in emitted if i.mnemonic == 'call']
            assert len(calls) == len(targets) and all(s.startswith(ROLES[a]) for s, a in zip(calls, targets)), (op, calls)
            check_body(op, emitted, operands, zero)
            if op in (551, 518):
                data = [q['symbol'] for q in fields if lo <= q['offset'] < hi and q['type'] == 'DIR32']
                prefix = '?process_stage_resource@th20' if op == 551 else '?current_front@th20'
                assert len(data) == 1 and data[0].startswith(prefix)
            print(f'PASS dispatcher {op}: {hi-lo}B with native call and operand order')


if __name__ == '__main__':
    main()
