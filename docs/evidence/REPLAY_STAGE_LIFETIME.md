# Replay playback slot lifetime

ReplayStageSlot's inline storage at +0x18 is an IntrusiveLink of its own
slot type, not an opaque byte range. The constructor at 0x005076B0
initializes the six scalar fields, constructs the five-pointer link
and initializes its owner value to the slot itself. The destructor at
0x00507A30 detaches that link using the existing intrusive protocol.

The full 108-byte constructor and 65-byte destructor (70 bytes with
the compiler-owned tail) match their ordinary COFF contributions.
The destructor's 29-byte exception handler and 36-byte FuncInfo match
the shared native empty-unwind metadata. The link construction,
initialization and detachment calls use already established folded
native heads; they do not add duplicate coverage.

The stage array's construction and destruction now have real element
lifetimes. The full ReplayInf owner and its array helpers are a
separate integration checkpoint.
