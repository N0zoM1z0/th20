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
- The current focused object has a 12,332-byte complete contribution: 12,120 body
  bytes plus the three real 34+8+11 switch tables. The native contribution is
  12,352 bytes; the body gap is 20 bytes and 8 instruction heads.
- `verify-bullet-command-candidate-roles.py` now verifies 210/210 REL32 targets
  in original call-site order, all 53 switch entries and alias partitions, 34/34
  primary opcodes, and reports the remaining stack/relocation/body differences.
- The current frame is 0x53C versus native 0x534; body DIR32 count is 43 versus
  38 native PE HIGHLOW fields. The parent remains NONEXACT and receives zero
  byte credit.

## Language-mode experiment

A minimal pinned-MSVC probe confirms that `/std:c++20` sequences the assignment
right operand before the left operand, while `/std:c++14` emits the legacy
left-first order seen in the native opcode-6 default-coordinate stores. The
full dispatcher cannot use `/std:c++14` with the installed 14.44 STL: even
with `_HAS_CXX17=1`, the PMR headers require C++17 language constructs. No
production language-mode change was made. Opcode 6 remains a compiler-order
mismatch, not a reason to use assembly or synthetic padding.

## Remaining source/compiler frontier

The remaining largest case-local differences are command 2 (57 bytes/8
instructions short), command 4 (62 bytes/8 instructions short), command 6
(31 bytes/4 instructions long), command 13 (29 bytes/7 instructions long),
and command 27 (59 bytes/5 instructions short). Continue by comparing their
native stack-slot lifetimes, exact call-site order and instruction sequences;
do not alter already converged cases. The parent remains NONEXACT until all
12,140 body bytes, complete contribution and relocation positions pass the
canonical comparator.
