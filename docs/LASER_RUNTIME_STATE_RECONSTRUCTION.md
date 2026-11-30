# Laser-owned runtime state and allocation boundary

`LaserRuntimeState::LaserRuntimeState` at `0x004C8240` now matches its complete
118-byte body. The two Vector3 constructors, Vector2 constructor, four float
stores, two integer stores and final four-byte aggregate flag clear all agree.
Its original 0x3C layout and three independently bound constructor relocations
are preserved. The three exact hit-record producers identify the final word
at +0x38 through real flag masks; see
[the record construction and virtual output protocol](LASER_HIT_RECORD_RECONSTRUCTION.md).

The shared allocation factory at `0x004C7FD0` remains nonexact. Its native
67-byte body requests 0x3C bytes, calls the shared 31-byte compiler
`__autoclassinit2` at `0x0040C080`, and invokes this constructor. Line and
Infinite store the result at Laser+0x6D8; the Laser destructor releases it.
The current natural allocation specialization is 57 bytes and omits the
preclear call.

Private controls in `.analysis/gpt61-laser-runtime/` narrow that question:

- A defaulted constructor with member initializers retains the 118-byte
  constructor but emits direct memset in a 73-byte factory.
- An explicit class with aggregate integer flags retains the constructor
  but produces a 57-byte factory.
- A direct pointer tail permits the class preclear and 67-byte factory, but
  fails ten constructor bytes. The record producers independently use that
  tail as flags, so the pointer hypothesis is not maintained.
- A nested aggregate pointer tail preserves the constructor but still omits
  the native factory preclear.

The complete class/initialization rule behind the original preclear is still
unresolved. The maintained source keeps the observed aggregate integer flags
and explicit constructor, without an added zeroing helper or pointer view.
`LaserRuntimeState` remains trivially destructible; the generic release path
retains its ordinary destroy-at protocol and shared allocator lock.
