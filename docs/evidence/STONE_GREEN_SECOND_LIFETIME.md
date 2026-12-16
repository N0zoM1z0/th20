# Green second-variant stone creation and shared behavior

Both native global green second-variant classes now have complete source
definitions and factory entry points. The 98-byte Reimu and 101-byte
Marisa constructors use the existing 0x98-byte layouts, defaulted
construction, and the real radius initialization. The 141-byte allocation
instances value-initialize the object with the native zeroing call, and
their shared 52-byte unwind and 44-byte metadata match. The two 21-byte
factories use the original diagnostic labels and return the base pointer.

The scalar float interpolation constructor does not throw; the Weapon
base constructor remains potentially throwing. This recovers the native
constructor and allocation cleanup behavior without added fields or
synthetic code. The 151 directly affected existing units all compare
exactly after rebuilding their nine providers.

All 30 virtual slots of each derived vtable and their derived RTTI
regions match their independently identified native targets. The base
descriptor still uses the maintained Weapon spelling for the original
StoneBaseInf identity. The shared main, focused and unfocused shooting,
passive initialization, phase exit and cancellation, passive query and
script variant bodies are compared for both classes. Folded physical
heads receive credit once. The native recursive flag-set handle wrapper
also matches.

The shared focused and unfocused position selectors at 0x005301C0 and
0x00530370 are maintained natural C++. The resource view has 0xA0-byte
stone records, two focus states, and groups of one, two, three and four
Vector2 offsets. Default-first switch source reproduces the native
meaningful instructions in order, but omits four unreachable duplicate
exit jumps. Both complete compiled extents are 384 bytes, against the
400-byte native contributions including their four-entry switch tables.
These two physical roots are source-present without exact credit.

Independent comparison: .analysis/gptweb-green-close/bind-green.py.

The later [shared option position checkpoint](STONE_OPTION_OFFSET_EXACT.md) closes both complete 400-byte switch contributions, superseding the previous nonexact status.
