# Ribbon and polygon native container recovery

The actual one- and three-segment Ribbon arrays now provide their standard
MSVC unchecked begin/end and index functions; both index specializations
match the same original 23-byte head. The 60-element point and radius
arrays and 60/64-element packed-color arrays have their real element types.
The complete maintained two-dimensional polar calls replace unrelated
Vector3 and Motion receiver casts without changing the native call target.

The original four 31-byte palette forwarding bodies are precisely the
installed MSVC standard-library array fill members:

| Address | Actual member | Fill destination |
| --- | --- | --- |
| 0x0045DD00 | std::array<float,60>::fill | 0x0045D360 |
| 0x0045DD20 | std::array<PackedColor,60>::fill | 0x0045D430 |
| 0x0045FFA0 | std::array<float,62>::fill | 0x0045D360 |
| 0x0045FFC0 | std::array<PackedColor,61>::fill | 0x0045D430 |

The real source parents at 0x0045EC10, 0x0045DBF0 and 0x0045FC90
produce the complete original 88-, 123- and 120-byte contributions.
Each 31-byte standard-library member has its original single REL32
to the typed std::fill_n instantiation; all seven canonical comparisons
pass with the locked compiler and complete extents.

Retire the old game-authored credit for these four library functions:
the physical heads, source mappings and canonical units remain, while
the authored ledger decreases by four heads and 124 bytes. This is an
origin correction, not a loss of matching code.
