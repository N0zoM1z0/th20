# Session practice-spell selection

The original 78-byte PlayerTable member at 0x0050A820 writes field_204
and clamps it to [-1, 9999] with the existing signed integer clamp.
The 39-byte Session member at 0x0050A7F0 forwards through its embedded
PlayerTable at +0x88. The 42-byte mode setter at 0x0050A4A0 resets
the practice spell to -1 unless the previous mode equals two, then
stores the new mode at +0x70. This ordering matters when entering or
leaving spell practice. Both wrapper identities follow from the existing
Title and replay callers, and the inner member's field and clamp agree
with the independently established PlayerTable layout.

All three complete bodies and their three call relocations match. The
new nonvirtual declaration leaves both owner layouts unchanged.
