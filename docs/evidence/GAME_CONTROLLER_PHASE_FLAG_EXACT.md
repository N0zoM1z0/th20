# GameController phase-cancellation flag — exact reconstruction

The native 26-byte helper at `0x00534300` reads the GameController flag word
at `+0xE8`, shifts right by six and masks to one bit in EAX. The body alone
does not establish a 32-bit return contract. Its sole attested caller is the
WeaponStone frame at `0x00532B38`, which consumes AL through `MOVZX EAX,AL`.

`GameController::flag_6_set()` is a natural C++ member returning
`(game_flags.bits >> 6) & 1u`, with a byte return matching that protocol.
The scoped MSVC x86 `/Od /Ob0 /GS-` COFF contribution passes the complete
26/26-byte canonical comparison with no relocations. The owner
class and flag-word offset are independently established by the existing
GameController storage reconstruction. The source origin remains unknown,
so this is not entered as authored exact coverage. The
[complete frame evidence](WEAPON_STONE_FRAME_EXACT.md) records the ABI change,
unchanged callee bytes and full captured-header consumer comparison.
