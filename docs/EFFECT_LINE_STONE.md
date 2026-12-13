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
