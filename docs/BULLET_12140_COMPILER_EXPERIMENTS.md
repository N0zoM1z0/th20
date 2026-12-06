# Bullet::run_extended_commands compiler experiments

Target: `0x0047DCF0`, 12,140-byte original body, 34 primary opcode cases.
The function remains NONEXACT; this document records compiler experiments,
not exact credit.

## Pinned-MSVC probe

The focused translation unit is compiled alone with `/Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc`. No full cold replay is involved.

| Probe | Complete COFF contribution | Delta from original body + 212 table bytes |
|---|---:|---:|
| Initial natural C++ candidate | 12,448 bytes | +96 bytes |
| Signed index / cached opcode / single switch guard / native 64-bit shift | 12,380 bytes | +28 bytes |
| Explicit shared-pointer `get()` access | 12,388 bytes | +36 bytes |

The first revision made four compiler-visible corrections:

- `field_38` is compared as signed for the native `< 24` guard (`jl`, not `jb`).
- The opcode is materialized once and reused by the zero guard, 64-bit mask,
  and primary switch.
- The duplicate `opcode > 33` pre-check is removed; the switch default
  performs the native command-index advance.
- The explicit `opcode < 64` branch is removed. The natural 64-bit shift
  emits the original `__allshl` runtime call instead of an extra bounds path.

The subsequent metadata access change uses `metadata.get()->...` and
`spawned_metadata.get()->...`, rather than `shared_ptr::operator->`. Under
the pinned `/Ob0` profile this emits `_Ptr_base<EtamaArgInf>::get` calls,
which share the original 16-byte getter body at `0x0040C300`.

## Current verification

- `verify-bullet-command-call-coverage.py`: 34/34 primary command IDs remain
  represented in the natural C++ switch.
- The current focused object is 12,388 bytes with 314 COFF relocations and
  208 REL32 call sites.
- `verify-bullet-run-extended-candidate-roles.py` maps known source symbols
  and folded getter aliases against original PE E8 targets. Unknown symbols
  are reported separately; the script deliberately does not grant exact credit.

## Remaining source/compiler frontier

The next work is the command-9 style-animation path and its helper ownership:
`GameRandom::signed_unit`, `Motion::set_position`, `add_angles`,
`Angle::operator=(float)`, the `HitCtrlInf` construction path, and the
ECL-record storage address path. Each must be tied to the original call-site
dataflow before changing C++ expressions. The parent remains NONEXACT and
must not be promoted until all 12,140 body bytes, complete contribution,
and relocation roles pass the canonical comparator.
