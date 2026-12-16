# PauseInf native task lifetime

The native pause and result owner is the global class PauseInf
(RTTI `.?AVPauseInf@@`). Existing th20::PauseInf references use its
compatibility alias. The original task global at 0x005C60BC is now
one typed current_pause pointer, shared by the actual game, front,
player-state and replay callers. The game loading path calls the
typed create_pause factory rather than an opaque TaskInfo view.

The constructor at 0x004E1CE0 matches all 428 bytes. It constructs both
timers and both cursors, initializes the animation handles and scalar
state, zeroes the complete 200-byte replay slot region, initializes
the name and sound buffers, constructs the flags and publishes this
in current_pause. The first 25 replay pointer slots are used by the
menu and destructor; the purpose of the second half is not yet
established. Its representation as 50 pointer slots reproduces the
native aggregate initialization and preserves all observed offsets.

The destructor at 0x004E1E90 matches 215 code bytes, plus five
compiler-owned trailing bytes. It removes both callback nodes,
releases each of the first 25 replay records and clears the global.
The 135-byte allocator creates the full 0x2D8-byte task. The 89-byte
initializer registers disabled update and draw callbacks at priorities
15 and 95 and resets the two timers; the 13-byte update bridge
returns the task's update result. The 78-byte factory preserves the
original initialization failure cleanup.

The native scalar deleting wrapper (49 bytes), the folded enable
override (20 bytes), the derived RTTI and three-slot virtual table
(112 bytes), and all constructor, destructor and allocation unwind
code and metadata were independently checked against the locked
target. These compiler-generated and shared extents receive no
duplicate authored credit. All six new authored units use ordinary
locked MSVC COFF comparison. The 14 directly affected existing
providers, comprising 68 match units, were also rebuilt and replayed
with unchanged target anchors and the new concrete owner decorations.
