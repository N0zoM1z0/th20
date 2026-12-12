#!/usr/bin/env python3
"""Replay the Dialogue text tasks' EH and the dispatcher-owned data and EH."""
import importlib.util
import struct
from pathlib import Path

from project import ROOT, load_manifest, verify_build_receipt

spec = importlib.util.spec_from_file_location("coff", ROOT / "scripts/compare-coff-function.py")
coff = importlib.util.module_from_spec(spec)
spec.loader.exec_module(coff)

# The handler addresses are tied to the registration sites in the native
# prologues; the unwind tables tie the cleanup homes to their C++ lifetimes.
DISPATCH = "?execute_frame@Dialogue@th20@@QAEHXZ"
STRING_DTOR = "??1?$basic_string@DU?$char_traits@D@std@@V?$polymorphic_allocator@D@pmr@2@@std@@QAE@XZ"
EH_RUNTIME = {"@__security_check_cookie@4": 0x5429EE, "___CxxFrameHandler3": 0x544722}


def verify_extents(image, obj):
    raw = Path(obj).read_bytes()
    machine, nsec, _, symoff, count, _, _ = struct.unpack_from("<HHIIIHH", raw)
    assert machine == 0x14C
    strings = raw[symoff + count * 18:]
    by_name, by_index = {}, {}
    i = 0
    while i < count:
        name, value, section, _, _, aux = struct.unpack_from("<8sIhHBB", raw, symoff + 18 * i)
        name = coff.coff_name(name, strings)
        by_index[i] = name
        if section > 0:
            by_name[name] = (value, section)
        i += 1 + aux

    def section(name, size, writable=False):
        value, sec = by_name[name]
        sh = 20 + 40 * (sec - 1)
        extent, ptr, reloc = struct.unpack_from("<III", raw, sh + 16)
        count, _, flags = struct.unpack_from("<HHI", raw, sh + 32)
        assert value == 0 and extent == size, (name, value, extent)
        assert bool(flags & 0x80000000) == writable, name
        refs = [(off, by_index[idx], kind) for off, idx, kind in
                struct.iter_unpack("<IIH", raw[reloc:reloc + 10 * count])]
        return bytearray(raw[ptr:ptr + size]), refs

    def verify(name, target, size, anchors, count, writable=False):
        body, refs = section(name, size, writable)
        assert len(refs) == count, name
        assert coff.pe_highlow_offsets(image, target, size) == {o for o, _, k in refs if k == 6}, name
        for off, symbol, kind in refs:
            assert kind in (6, 20) and 0 <= off <= size - 4, (name, off, kind)
            addend = struct.unpack_from("<I", body, off)[0]
            base = target + off + 4 if kind == 20 else 0
            struct.pack_into("<I", body, off, (anchors[symbol] + addend - base) & 0xffffffff)
        assert body == coff.pe_bytes_at(image, target, size), (name, hex(target))

    dispatch_funclets = [f"__unwindfunclet${DISPATCH}${n}" for n in (3, 4, 5, 7, 9, 10, 11, 13)]
    cleanup_base = 0x569930
    offsets = (0, 8, 19, 30, 41, 49, 57, 68)
    dispatch_info, dispatch_map = f"__ehfuncinfo${DISPATCH}", f"__unwindtable${DISPATCH}"
    anchors = {**EH_RUNTIME, STRING_DTOR: 0x449240, dispatch_info: 0x5AAB0C,
               dispatch_map: 0x5AAB30,
               **{name: cleanup_base + off for name, off in zip(dispatch_funclets, offsets)}}
    assert [by_name[s][0] for s in dispatch_funclets] == list(offsets)
    assert by_name[f"__ehhandler${DISPATCH}"][0] == 0x54 and by_name[dispatch_map][0] == 36
    destructors = {symbol for _, symbol, _ in section(dispatch_funclets[0], 126)[1]
                   if symbol.startswith(("??1?$WriteRubyText", "??1?$WriteTextCopy"))}
    assert len(destructors) == 4
    for name in destructors:
        verify(name, 0x46ADE0, 23, anchors, 1)
        anchors[name] = 0x46ADE0
    verify(dispatch_funclets[0], cleanup_base, 126, anchors, 12)
    verify(dispatch_info, 0x5AAB0C, 100, anchors, 9)

    ruby_calls = [name for name in by_name if name.startswith("??R?$WriteRubyText@")]
    assert len(ruby_calls) == 2
    for name in ruby_calls:
        cleanup, = (s for s in by_name if s.startswith(f"__unwindfunclet${name}$"))
        info, table, handler = f"__ehfuncinfo${name}", f"__unwindtable${name}", f"__ehhandler${name}"
        assert by_name[handler][0] == 13 and by_name[info][0] == 8
        roles = {**EH_RUNTIME, cleanup: 0x5698F0, info: 0x5AABFC, table: 0x5AABF4,
                 "??1?$lock_guard@Vrecursive_mutex@std@@@std@@QAE@XZ": 0x40B900}
        verify(cleanup, 0x5698F0, 52, roles, 5)
        verify(table, 0x5AABF4, 44, roles, 2)
    print("Dialogue EH exact: 226 dispatcher bytes, 96 shared ruby bytes (21 and 7 relocations).")

    scripts, = (s for s in by_name if s.startswith("?player_dialogue_scripts@"))
    verify(scripts, 0x5AFD00, 8, {}, 0, writable=True)
    verify("?text_clear_spaces@dialogue_frame@th20@@3QBDB", 0x570738, 70, {}, 0)
    print("Dialogue data exact: 8 portrait script bytes, 70 clear-string bytes.")


if __name__ == "__main__":
    unit = load_manifest("match-units.toml")["units"]["dialogue_frame_write_live_primary"]
    verify_build_receipt(unit)
    verify_extents(coff.verified_target(), ROOT / unit["object"])
