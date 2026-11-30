# Laser Controller update and referenced lifetime

The Controller update at `0x004CF680`, unlink at `0x004CFB80` and game
allocator reference release at `0x004C7F20` reproduce their complete
694/39/103-byte bodies. These three game-owned contributions total 836
bytes, 273 instruction heads and 49 relocation fields. The profile is pinned
MSVC 19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl
/EHsc. All match on the first source candidate.

## Controller frame protocol

The update selects the Controller's view on the current Animation pool,
then traverses `active` with the existing `IntrusiveIterator<Laser>`.
MSVC emits the original eight-byte iterator preclear. Ghidra's provisional
unique_ptr interpretation of `0x0040F160` resolves to the established
`IntrusiveLink<Laser>::node_access()` reference accessor.

For a nonzero retirement phase in Laser flag bits one and two, the update
increments the actual two-bit field. A resulting value at least two enters
retirement; initial three wraps to zero and continues through the ordinary
state checks. The maintained `frame_flags` union view preserves that wrap
without changing the existing raw word or bit-four view.

Retirement, state one and a nonzero virtual +0x1C update result each invoke
virtual +0x24, unlink the Laser, then release its pointer by reference.
These are three original paths with their own calls and early continues.
Flag bit three instead calls virtual player collision +0x4C in mode one
and continues. A successful ordinary update post-increments Laser age at
+0x28 and sets flag bit zero. The Controller returns one after iteration.
Its surviving iterator handles current-node removal through the existing
detach notification protocol.

Unlink detaches the Laser's +0x08 node and decrements Controller +0x28.
It preserves the original unchecked argument and wrapping count behavior.
The newly needed Laser detach, remove, detach_inner, previous_value and
set_iterator template bodies match their existing physical folds in full:
55/47/216/17/22 bytes. Their targets come from independent canonical
DamageRegion template roles, including the setter's existing folded owner.
They receive no additional code credit.

## Referenced release and virtual destruction

The allocator receives a reference to the caller's Laser pointer, checks its
value, and calls `std::destroy_at` before locking. It then takes lock slot
one, reloads that pointer through the original reference, calls scalar
operator delete, and unlocks. The caller's pointer is not cleared. The
existing by-value `release_object` has a different argument and reload
contract; the new shared `release_referenced_object` retains this observed
lvalue protocol. Its name and const qualification are inferred; reference
passing, both loads and the absence of a pointer write are native observations.

The complete 31-byte STL `destroy_at<Laser>` wrapper at `0x004B9B60` invokes
the virtual deleting destructor at +0x84 with flag zero. Its 14 instruction
heads and lack of relocations match the pinned SDK-generated contribution.
This is library code and receives no authored credit.

## Complete EH and verification

The Controller owns an eight-byte iterator cleanup at `0x00569BC0`, followed
by five original INT3 bytes, and a 39-byte handler at `0x00569BCD`. The full
13-byte cleanup contribution and complete handler match. The handler is
three bytes shorter than those of the larger Laser command methods because
its smaller frame uses a short displacement; no comparison is truncated.
Both compiler contributions receive no authored credit.

The whole cleanup/handler pair is uniquely located by its independent
non-relocation bytes. Complete 44-byte EH metadata is independently located
at `0x005AADAC`, then both pointer fields and all PE HIGHLOW positions are
checked. Ghidra has no instruction definitions for the cleanup; the proof
decodes all eight verified target bytes and includes the five-byte padding.
The handler's external tail jump is bound to the established frame handler.

Six new canonical units use the just-built fresh object. The changed
`LaserParameters.hpp` and `DiagnosticAllocator.hpp` include closures contain
445 existing units across 123 sources, captured before editing. All pass
filtered cold replay. Combined with the six new units, 451/451 units pass
across 124 fresh objects. Complete Line/Curve EH metadata and the family
+0x10/+0x18/+0x1C/+0x20/+0x4C vtable checks also pass. Remaining stale
providers are pre-existing and outside this closure.

Private evidence is `.analysis/gpt61-laser-controller/`: attested lifetime,
unlink, STL and EH listings; the earlier attested update listing in
`.analysis/gpt61-laser-draw/draw.asm`; complete proofs in
`accept_controller.py`/`acceptance.log`; EH anchors, folded template proofs,
captured dependencies and replay logs. Canonical products are
`build/gpt61-laser-controller/Frame.obj` and its adjacent receipt.
