# Ending scene lifetime and frame update

The 696-byte `EndingMsgInf` constructor at `0x0049ECD0` creates two banks of
five text animations. Plain lines start at script 76 and ruby lines at 81.
Each handle is resolved independently for the two text-size bytes and the
render flag. The 219-byte destructor joins the pending-file Worker before
retiring either bank. The compiler then destroys the Worker subobject.

The outer `EndingInf` is a global RTTI class and derives from `TaskInfo`.
Its constructor, destructor, allocator and factory match. The destructor
removes both registered callbacks, releases the message, clears four animation
file slots and releases the script buffer before unpublishing the task. The
factory at `0x004A1010` returns the task pointer even though the Graphics caller
ignores it. The folded `enable` body at `0x004A0A70` retains the existing credit
under `ItemRewardPopupQueue`.

The 326-byte outer update at `0x004A0440` requests scene 16 on script completion
unless this is an override ending. Fast-forward requires a ready script and
uses input view 2, with mask `0x200` or 20 held frames on button 0. It returns
scheduler result 6 on the intervening frames of a 12-frame cycle.

The locked build reproduces `__autoclassinit2` for both allocations with
`class` and `/sdl`; an otherwise equivalent `struct` does not emit the native
preclear. Value-initializing the command flag aggregate reproduces the separate
address-and-store sequence. The two deleting destructors and the message
`destroy_at` bridge compare without adding separate exact credit. The owned
RTTI/vtable and unwind verification is under `.analysis/gpt62-ending-dispatch/`.

## Scene initialization

`EndingInf::initialize` at `0x004A0600` registers its two chain nodes, starts
the transition animation and publishes the first script. The complete body
matches 876 bytes with 65 relocations. A normal clear selects a message from
the result of `Session::select_ending` (`0x004BD4E0`): a no-continue clear
uses the two PlayerRecord choices, and a continuing clear uses slots 16–17.
A title viewer request supplies a one-shot override index and does not mark
the record. Its native producer writes the override at `0x0052AC2D` after
the trophy check, then calls the same Ending factory.

The signed 32-byte array at `ProgressMetadata` +`0x16` stores the viewed and
mode flags. The 157-byte read at `0x004A0DF0` checks integrity under lock 20
before bounds-checking the index. Setup uses the original unchecked indexing
for updates. The emitted STL methods and the empty draw callback share native
heads with other users or are library-owned; they add no duplicate credit.
The array layout leaves the neighboring music and trophy fields untouched.

The first resource directory entry supplies a byte offset relative to the
loaded buffer. Expressing it as an embedded entry array recovers the native
base-before-index evaluation; pointer indexing the record itself emits the
same instructions in the opposite order. The title override word, file label,
transition constants and progress reader EH were compared separately.
The declaration and layout edits select 141 providers from the captured
include closures, including the new initialization provider. All 734
comparisons passed; unaffected providers were not replayed.
