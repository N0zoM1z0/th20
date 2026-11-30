# Laser update parents

Infinite and Line's vtable +0x1C updates reproduce their complete native
235-byte and 268-byte bodies at `0x004CF940` and `0x004CFA30`. All 503 bytes,
147 instruction heads and 16 relocation fields agree under pinned MSVC
19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc.
Both methods use plain RET, without an EH region or owned trailing table.

## Motion, collision and animation sequence

Both updates call virtual +0x18 first and return one if it reports removal.
Otherwise they call +0x4C player collision with mode zero, then set the first
Animation's X scale from Laser +0x78 divided by sprite +0x4C, and Y scale
from Laser +0x74 divided by sprite +0x48. The sprite lookup occurs separately
for each division. `Animation::set_scale_x` is `0x004777F0`; `set_scale_y` is
`0x004777C0`. Existing independent caller bindings establish these axes.

The first animation always updates. The second updates only when Laser
+0x80 compares equal to the external zero at `0x0056E0E8`, retaining native
unordered float behavior. Line then updates its third Animation and
post-increments Timer +0x48 through `0x00423540`, including the dummy zero
argument. Both clear Laser flag bit five and return zero.

The natural source compiled exactly on its first candidate. Concrete update
overrides preserve the existing vtable order and object layouts. Animation
offsets are +0x770/+0xD54 for Infinite and +0x74C/+0xD30/+0x1314 for Line.

## Validation and retained evidence

The two new units use their just-built fresh object. The two changed headers'
captured include closure contains 31 existing units across 19 sources. Scoped
cold replay passes all 31; the combined result is 33/33 units across 20 fresh
objects. The Line root's complete EH metadata also matches, and both
34-entry constructor vtables retain the +0x10/+0x18/+0x1C/+0x4C roles.

Private evidence is `.analysis/gpt61-laser-update/`: attested `update.c`,
`linear.asm`, full-contribution and independent relocation proofs in
`accept_updates.py`/`acceptance.log`, captured affected sets, replay logs and
metadata/vtable checks. The canonical object and adjacent receipt are
`build/gpt61-laser-update/Updates.obj` and `Updates.receipt.json`.

## Curve's remaining float Timer wrapper

The separately reviewed Curve update at `0x004CF5F0` returns minus one on
removal, updates two animations, then advances Timer +0x48 using the product
of Laser +0x84 and +0x88. Its callee `0x004C9100` is a complete 33-byte
thiscall wrapper forwarding a float to the exact scaled `Timer::add` at
`0x004530F0`; the attested listing is `timer-scale.asm`. This is distinct
from the 59-byte unscaled advance at `0x00454110`.

The current Timer header declares only integer `operator+=`. Recovering the
float overload and Curve update together will require reviewing that shared
header's captured consumers. Neither function receives exact credit here.
