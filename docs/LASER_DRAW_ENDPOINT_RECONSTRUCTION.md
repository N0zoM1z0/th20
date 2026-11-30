# Line Laser endpoint and remaining draw parents

`LaserLineInf::endpoint(Vector3&)` reproduces the complete 110-byte body at
`0x004D6BD0`, including all 34 instruction heads and its independent polar
call to `0x00439330`. Pinned MSVC 19.44.35211 with C++20 /Od /Ob0 /GS /Gy
/Zl /arch:SSE2 /fp:strict /sdl /EHsc matches on the first source candidate.
The contribution ends with RET 4 and owns no trailing table or padding.

## Native output contract

Line's draw parent calls this helper at `0x004D0316`, passing the reference
returned by the third Animation's `position_ref()`. The helper computes a
polar offset using Laser angle +0x70 and current length +0x74, explicitly
writes output Z to zero, then adds Laser position X and Y separately. It
does not add Laser position Z. This differs from the base
`point_at_distance`, which adds the full Vector3 position after polar.

The maintained method preserves the original three writes and takes no
extra length argument. Its descriptive source name is provisional. The
established `polar(Vector3&, float, float)` ABI supplies the sole relocation;
the native body has no PE HIGHLOW fields.

The new unit uses its just-built fresh object. The changed Line header's
captured include closure contains 19 existing units across 11 source
providers, including both updates emitted by `LaserLinearUpdates.cpp`.
Scoped cold replay passes all 19; the combined result is 20/20 units across
12 fresh objects. Line root EH metadata and the constructor vtable checks
also pass. Canonical products are `build/gpt61-laser-draw/Endpoint.obj` and
its adjacent receipt.

## Draw parent evidence and next interface work

Independent vtable reads put the actual +0x20 draw parents at `0x004CFBB0`
(Curve, 1,287 bytes), `0x004D01D0` (Infinite, 189) and `0x004D0290` (Line,
226). Adjacent `0x004CF680` is instead the controller update iterator;
`0x004CFB40` copies a Line object, and `0x004CFB80` unlinks a controller
entry. Address adjacency must not substitute for the vtable evidence.

Both linear draw parents set the first Animation position, rotate it by
the Laser angle plus half pi, and submit it through `0x0044C570`. They draw
the second Animation only when Laser +0x80 equals the external zero.
Line additionally places and submits its third Animation at the endpoint.

The exact 26-byte submit wrapper is currently declared only on the
`NativeSurfaceSprite` view local to `GraphicsPasses.cpp`. It forwards its
Animation pointer to `current_animation_pool->draw`. Before reconstructing
these parents, move that shared member contract to its Animation owner and
review the affected header consumers and existing canonical symbol bindings.
Curve additionally needs its angle divide/copy and strip-UV helper contracts.

Private evidence is `.analysis/gpt61-laser-draw/`: attested `parents.c`,
`linear-parents.asm` and `line-position.asm`, complete contribution proof
`accept_endpoint.py`/`acceptance.log`, captured affected sets, replay logs,
metadata and vtable checks. The three draw parents remain uncredited.
