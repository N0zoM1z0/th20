# Base defaults, Line cloning and Beam creation

The maintained Base methods now reproduce its native 34-entry dispatch
array, and the Curve and Beam arrays retain all 34 independently bound
method fields each. Base's empty distance callback is distinct from the
four derived polar implementations. Line's +0x80 method establishes a
pointer-returning clone interface. Beam's complete allocation, construction,
retirement and bit-zero setter now agree with their native contributions.

| Contribution | Address | Complete bytes | Origin |
| --- | --- | ---: | --- |
| Base link detach (+0x24) | `0x004D2410` | 24 | Authored |
| Base five-argument cancellation default | `0x004C9DA0` | 15 | Under review |
| Base six-argument default head | `0x004CB500` | 15 | Under review |
| Base seven-argument star default | `0x004CEBA0` | 15 | Under review |
| Line clone (+0x80) | `0x004CFB40` | 56 | Authored |
| Beam retirement (+0x44) | `0x004C9350` | 39 | Authored |
| Beam bit-zero setter (+0x0C) | `0x004D7D20` | 42 | Authored |
| Typed Beam allocation | `0x004C8020` | 92 | Authored |

## Real Base defaults and derived ownership

Base +0x04 points to the existing empty RET 8 head at `0x00414B60`.
Line, Infinite, Beam and Curve instead use the 66-byte polar method at
`0x004D67E0`. The four derived overrides now own their real behavior;
Line is the canonical physical-unit owner and the other complete aliases
add no duplicate coverage. Infinite's position setter is also distinct from
the 38-byte Base setter inherited by the other three families.

Base +0x24 detaches the actual intrusive link at +0x08 and returns zero.
Its full code and the three new 15-byte null-result heads have unique whole
patterns in the locked image. The typed detach/remove/inner helpers agree
with the existing complete DamageRegion specializations. The remaining
defaults reproduce their observed zero/no-op results and exact RET cleanup
widths. Generic physical heads retain their existing origin classifications;
the three newly registered generic defaults receive no authored credit.

Line, Infinite and Beam have explicit declarations for their actual native
overrides, including the subsequently completed shape methods and Infinite
command dispatcher. This preserves the foreign implementation boundaries
when Base becomes concrete. Their empty +0x24 overrides match the shared
13-byte null-result head. The declaration-only methods gain no source credit.

## Pointer-returning Line clone

Line +0x80 allocates another `0x18F8`-byte Line, unconditionally copies that
entire extent with memcpy and returns the new pointer. Base and the other
families return null from this slot. `Laser::clone()` therefore replaces the
former integer/void placeholder. The original null behavior, shallow copy
and copied link/resource words remain intact.

The complete `laser.h:315 LaserLineInf` diagnostic is located uniquely by
its contents, independently of the clone's incoming data field. The allocator,
global and memcpy bindings come from existing independent units. All 56
bytes, nineteen instruction heads and four relocations match.

## Beam initialization and source origin

The native 92-byte Beam allocator performs compiler preclear and language
value-initialization before the 122-byte constructor. A first-declaration
defaulted constructor with the existing float and two array member defaults
reproduces both contributions through the shared allocation template.
The canonical constructor object now owns that explicit template instance.
Controller's kind-three branch calls it directly and retains the complete
492-byte code/table contribution, all 21 relocations and four diagnostics.

The constructor remains exact and is now compiler-classified, removing its
former 122-byte authored credit. Its 48-byte destructor and 49-byte deleting
wrapper also retain their complete original contributions.

Beam retirement tests only its second argument: zero sets retirement phase
one while preserving all other flags; both paths return zero. The setter
assigns the unsigned one-bit view of Type3 flags at +0x38, truncating the input
and preserving the upper 31 bits. The old raw-OR source differed in three
register bytes. Reversing the operands changed evaluation order but still
failed. The natural bitfield assignment reproduces all 42 native bytes.
The existing aggregate flag view, layout and whole-word copy remain available.

The existing [216-byte Type3 assignment](LASER_PARAMETER_FLAG_ASSIGNMENT_EXACT.md)
also passes fresh replay with the added bitfield view. Its complete aggregate
and raw-word copies remain intact.

## Compiler, evidence and replay scope

All units use pinned MSVC 19.44.35211 x86 with their existing profiles.
Base, derived methods, Beam construction and setters retain `/Od /Ob0 /GS
/Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`; command steppers keep
`/fp:strict`. No alternative source body or explicit preclear is introduced.

Private listings, failed OR source, complete independent code/array/literal
proofs and source selections are in `.analysis/gpt61-laser-base-dispatch/`.
The only new canonical object is
`build/gpt61-laser-base-dispatch/Derived.obj`, with its receipt; the other
providers retain their existing canonical paths. The changed Base/family
headers and existing providers affect 130 existing units in 58 providers.
Eight new physical units and the moved polar provider select 138 units in
59 source providers for fresh canonical replay. All 138 units passed, including
complete owned extents and relocations; fourteen supporting code/data/dispatch
proofs passed against the new canonical objects. Heavy jobs ran serially at
reduced scheduling priority.
