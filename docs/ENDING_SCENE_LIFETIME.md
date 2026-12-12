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

Scene initialization at `0x004A0600` still needs reconstruction. Its caller
proof does not establish its registrations, progress-record updates or resource
selection as exact.
