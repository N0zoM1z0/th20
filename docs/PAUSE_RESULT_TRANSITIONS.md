# Pause and stage-result transitions

The ordinary pause entry (0x004E5D60, 440 bytes), stage result entry
(0x004E5BD0, 400 bytes), practice/result entry (0x004E59E0, 492 bytes)
and pause exit (0x004E58F0, 135 bytes) now have complete matching bodies.
The old borrowed screen-transition view is replaced by the actual
PauseInf receiver at its known call sites. The 20-byte HUD visibility
query reads the same owner's mode at +0xD0.

Entry commits elapsed play time, updates the controller's result flag,
selects the correct menu and freezes the game clock. The normal pause
selects animation 144 or 145, drains sound commands and hides the
dialogue and front panels. Stage results preserve the queued music name
and elapsed time and start the result music, except in spell practice.
The practice/result route preserves its distinct menu state, capture
request and loading flag. The exit restores game speed, loading state
and the dialogue/front animation flags; the dialogue's complete
185-byte recursive restore is also reproduced.

The typed sound elapsed-time wrapper (33 bytes) forwards to the
existing streaming sound timing member. The renderer's 149-byte
sprite capture adapter reads the exact sprite bounds and converts them
to integer coordinates before queueing the request. Its queue has four
40-byte records, and a negative file index denotes an available slot.
The maintained queue implementation has the original first-free-slot
semantics, but omits the unreachable duplicate jump in the native
208-byte root at 0x004E6530. It is source-present without exact credit.

All eight compared contributions use the pinned C++ compiler and
independent relocation bindings. The affected providers are replayed
with the concrete PauseInf type, without a whole-project cold replay.
