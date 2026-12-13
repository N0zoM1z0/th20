# Stone line effects

## First variant

The native global EffectLineStoneInf callback has 80 Vector2 points,
80 packed colors, two angle scalars, a timer and the trailing token.
The constructor at 0x00460180 matches its 117-byte body and initializes
both typed arrays. Their 75-byte constructors (80-byte contributions
including compiler tails), shared unwind handler and metadata match.
The 20-byte shared destructor, 49-byte deleting wrapper, array accessors,
six-slot vtable and derived RTTI were also verified.

The 810-byte update at 0x00460240 extends the line once per timer change,
fades its alpha lanes from frame 50, and follows the current player.
It uses the actual random stream, the two-dimensional polar helper and
normalized angle addition. The 477-byte configuration at 0x00460620
initializes the color gradient and starts the animation's fade.
The 165-byte draw submits the active prefix of the points and colors.
The 47-byte factory forwards the original allocation label and arguments.

All five authored bodies match the locked compiler, including every
relocation. The allocator at 0x00460040 is source-present, but its
ordinary template instantiation is 143 bytes rather than 156: the
compiler does not emit the original __autoclassinit2 preclear with the
currently established member types. The trailing token has not been
shown to be a pointer, so it remains an integer. No allocator exact
credit is claimed.

## Second variant

The independent global EffectLineStone2Inf has the same first 0x3E4
bytes of storage, then a Vector3 origin and a byte controlling whether
the animation follows the player. The 141-byte constructor establishes
these fields. The 964-byte configuration at 0x00460B60 fills the line
in reverse order, generating both the complete cumulative trajectory
and the color gradient. The 369-byte update fades the alpha lanes from
frame 70 and follows the player only when the byte is nonzero.
The second variant's 47-byte factory at 0x00460F30 also matches.

Both variants' draw members match the same physical 165-byte head at
0x00460570; the second symbol receives no duplicate authored credit.
Both derived vtables, RTTI, array constructors, deleting wrappers and
folded accessors were independently checked. The second allocation
instance is also source-present without exact credit, for the same
missing native compiler preclear. Neither derived class invents an
unproven pointer member to force that preclear.
