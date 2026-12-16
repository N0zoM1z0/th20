# Laser Controller draw

`LaserController::draw()` reproduces the complete 263-byte body at
`0x004D00C0`, including all 84 instruction heads and 16 relocation fields.
The natural loop matches on its first candidate under pinned MSVC
19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc.

The Controller selects its view on the current Animation pool, then invokes
the established renderer classification member at `0x0044F3D0` with group
12 and that same view index. It traverses `active` with the shared intrusive
iterator. For every Laser whose state is not one, it calls virtual draw at
+0x20. It destroys the iterator and returns one, including for an empty
list. The drawing predicate is solely the state comparison.

This connects the complete [family draw parents](LASER_FRAME_PARENTS_RECONSTRUCTION.md)
to the Controller. The implementation shares the existing Controller frame
translation unit and uses the existing renderer owner declaration; the
Controller layout and three TaskInfo virtual slots retain their prior ABI.

## Folded EH ownership

The iterator cleanup is eight bytes at `0x00568380`, with five original
INT3 bytes included in the complete 13-byte contribution. The handler is
39 bytes at `0x0056838D`. Both match completely, with one and four
relocation fields respectively. Their complete 44-byte metadata is at
`0x005A9E30`. All HIGHLOW positions and both metadata pointer fields agree.
These compiler contributions receive no authored credit.

The masked whole cleanup/handler pair has two native candidates:
`0x00568380` and `0x005692B0`. Complete metadata matches at `0x005A9E30`
and `0x005AA800` respectively, so a byte-pattern search alone is ambiguous.
Existing canonical EH bindings for Enemy/PlayerShot lookup, Enemy identifier
lookup and renderer staging independently anchor `0x0056838D`. Only the
first complete graph intersects those established folds. The existing Enemy
lookup object's complete cleanup, handler and 44-byte metadata also match
that same graph. The new Controller root then strictly replays against the
independent binding; its EH
immediate is not used to choose the target. The second graph remains a
separate native copy. Ghidra lacks cleanup instruction definitions; the
proof decodes the complete verified cleanup bytes and retains its padding.

## Scoped validation and evidence

The changed Laser declaration's captured closure contains 101 existing
units across 52 sources. The shared Controller object is freshly rebuilt
for this change, and all nine of its old/new units are replayed together.
The other 95 existing units across 51 sources receive filtered cold replay.
All pass: 104/104 units across 52 fresh objects. Controller update and both
Controller EH graphs, Line/Curve EH metadata and family vtable checks also
pass. Other providers retain their existing evidence for unchanged inputs.

Private evidence is `.analysis/gpt61-laser-controller-draw/`: attested
`draw.c`, `draw.asm` and `eh.asm`, independent folded EH selection and
metadata proof, `accept_draw.py`/`acceptance.log`, captured dependencies,
provider/consumer replay logs, `counterpart-proof.log` and final
metadata/vtable checks. The canonical
object and receipt remain `build/gpt61-laser-controller/Frame.obj` and its
adjacent receipt, shared with the exact update and referenced release.
