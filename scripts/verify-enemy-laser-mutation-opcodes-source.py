#!/usr/bin/env python3
"""Check inline Enemy Laser lookup and mutation cases in the locked PE and COFF."""
import argparse
import hashlib
import importlib.util
import re
import struct
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from pefile import PE

from project import verified_target

CASES = {
    704: (156, 0x00494FD3, 0x00495083, 176, 37,
          "e348b0806a20d6a2fb48e480d00ac785d21a6845be8374e2217965e34fd079df",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x00422E10, 0x004AAFB0, 0x004AAFB0]),
    705: (157, 0x00495083, 0x00495122, 159, 33,
          "41440f8b4e79359f125ba2d429c6360f2b3b291ec1cb9840d76f678257563251",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x00422E10, 0x004AAFB0, 0x004AAFB0, 0x0049C800]),
    706: (158, 0x00495122, 0x0049518F, 109, 24,
          "ed7223d01b757a05009d31f9b6756af05bd6cc6fb91c614bbdc03e43db3d0416",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x004AAFB0, 0x0049C900]),
    707: (159, 0x0049518F, 0x004951FC, 109, 24,
          "ed1a4f26d5b2bc90340631e0777c66d1f9c7b90499df5c0e4c3221f9e307e876",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x004AAFB0, 0x0049CB10]),
    708: (160, 0x004951FC, 0x00495269, 109, 24,
          "e74240d89f3ec1008e83b00828e563e02727b150fbb9df1255f0ccd953f752d3",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x004AAFB0, 0x0049C8C0]),
    709: (161, 0x00495269, 0x004952D6, 109, 24,
          "5b8e3874b8924a045c60e3690c38df332452dc6953cb19020cb0016505cdc676",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x004AAFB0, 0x0049C8E0]),
    710: (162, 0x00494F52, 0x00494FD3, 129, 29,
          "ff435ada8dd7ad827a823624a336c8a823d72b5f471cdecb99330d4a65da19ad",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x0049C500]),
    714: (166, 0x004952D6, 0x0049535E, 136, 29,
          "1897fa2091dedde2fa20479d159c7f646dbf5933a24fdcbb3d5b4f320a5d426e",
          [0x0041CA90, 0x004AB080, 0x00498FF0, 0x004AB080]),
}

ROLES = {
    0x41CA90: '?laser_controller@Context@th20',
    0x4AB080: '?integer_argument@EnemyState@th20',
    0x498FF0: '?find_laser@LaserController@th20',
    0x422E10: '??0Vector3@th20',
    0x4AAFB0: '?float_argument@EnemyState@th20',
    0x49C800: '?set_parameter_vector_704@Laser@th20',
    0x49C900: '?set_field_7c@Laser@th20',
    0x49CB10: '?set_speed@Laser@th20',
    0x49C8C0: '?set_angle@Laser@th20',
    0x49C8E0: '?set_parameter_field_714@Laser@th20',
    0x49C500: '?set_handle@Laser@th20',
}
SLOTS = {704: 0, 710: 0x44, 714: 0x0C}


def check_flow(opcode, body, zero_exit):
    assert body[-1].mnemonic == 'jmp' and int(body[-1].op_str, 16) == zero_exit
    calls = [i for i, ins in enumerate(body) if ins.mnemonic == 'call' and ins.bytes[0] == 0xE8]
    guard = next(i for i, ins in enumerate(body) if ins.mnemonic == 'je')
    assert int(body[guard].op_str, 16) == body[-1].address
    assert body[guard - 1].mnemonic == 'cmp' and body[guard - 1].op_str.endswith('], 0')
    assert calls[2] < guard  # The lookup precedes the null test.
    if opcode in (704, 705):
        assert calls[5] < guard  # Both floats are read even when lookup fails.
        assert [ins.op_str for ins in body if ins.mnemonic == 'push' and ins.op_str.isdecimal()] == ['0', '1', '2']
    if opcode in (706, 707, 708, 709, 714):
        assert guard < calls[3]
        assert [ins.op_str for ins in body if ins.mnemonic == 'push' and ins.op_str.isdecimal()] == ['0', '1']

    virtual = [i for i, ins in enumerate(body) if ins.mnemonic == 'call' and ins.bytes[0] != 0xE8]
    if opcode not in SLOTS:
        assert not virtual
        return
    call, = virtual
    slot = SLOTS[opcode]
    suffix = rf' \+ {slot:#x}' if slot else ''
    for i in range(guard + 1, call - 1):
        load, save = body[i:i+2]
        match = re.fullmatch(r'(e(?:ax|cx|dx)), dword ptr \[e(?:ax|cx|dx)' + suffix + r'\]', load.op_str)
        if load.mnemonic != 'mov' or not match or save.mnemonic != 'mov':
            continue
        dest, reg = save.op_str.split(', ')
        if reg == match[1] and dest == body[call].op_str:
            break
    else:
        raise AssertionError((opcode, 'missing virtual slot capture'))
    if opcode == 714:
        assert i + 1 < calls[3] < call
    elif opcode == 710:
        assert call < calls[-1]
        back_edge = body[-2]
        assert back_edge.mnemonic == 'jmp' and int(back_edge.op_str, 16) == body[0].address
        assert calls[-1] < len(body) - 2
        assert [ins.op_str for ins in body if ins.mnemonic == 'push' and ins.op_str.isdecimal()] == ['0'] * 4


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--object', type=Path, help='pinned MSVC dispatcher object')
    args = parser.parse_args()

    pe = PE(data=verified_target()[0], fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    selectors = pe.get_data(0x4966B8 - base, 704)
    pointers = struct.unpack('<174I', pe.get_data(0x496400 - base, 696))
    vtables = (0x571148, 0x571214, 0x5712E8, 0x571374)
    assert [struct.unpack('<I', pe.get_data(v + 0xC - base, 4))[0] for v in vtables] == [
        0x40EC90, 0x40EC90, 0x40EC90, 0x4D7D20]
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
        relocations = {q['offset']: q for q in fields}
        entry = list(md.disasm(code[:0x100], 0))
        j = next(i for i, ins in enumerate(entry) if ins.mnemonic == 'jmp' and 'eax*4' in ins.op_str)
        table = relocations[entry[j].address + 3]['section_delta']
        selector = relocations[entry[j-1].address + 3]['section_delta']
        ends = [relocations[a]['section_delta'] for a in range(table, selector, 4)]
        zero_exit = int(next(ins.op_str for ins in entry[:j] if ins.mnemonic == 'ja'), 16)

    for opcode, (index, start, end, size, count, digest, expected) in CASES.items():
        assert selectors[opcode - 300] == index and pointers[index] == start
        raw = pe.get_data(start - base, size)
        assert hashlib.sha256(raw).hexdigest() == digest
        body = list(md.disasm(raw, start))
        assert len(body) == count and body[-1].address + body[-1].size == end
        assert [int(i.op_str, 16) for i in body if i.mnemonic == 'call' and i.bytes[0] == 0xE8] == expected
        check_flow(opcode, body, 0x4963DF)
        print(f'PASS original Laser opcode {opcode}: {size}B / {count} x86 / {len(expected)} direct E8')
        if args.object:
            lo = ends[code[selector + opcode - 300]]
            hi = min(pc for pc in [*ends, table] if pc > lo)
            emitted = list(md.disasm(code[lo:hi], lo))
            calls = [relocations[i.address+1]['symbol'] for i in emitted if i.mnemonic == 'call' and i.bytes[0] == 0xE8]
            assert len(calls) == len(expected) and all(s.startswith(ROLES[a]) for s, a in zip(calls, expected)), (opcode, calls)
            check_flow(opcode, emitted, zero_exit)
            print(f'PASS dispatcher {opcode}: {hi-lo}B, native call roles and null/virtual control flow')


if __name__ == '__main__':
    main()
