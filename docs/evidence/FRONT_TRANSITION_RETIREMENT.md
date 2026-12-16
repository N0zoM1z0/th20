# Front transition retirement

The native 568-byte member at 0x004B6220 retires the stage front.
It releases file slot 6 during ordinary transitions, but detaches its
animations and preserves the prefetched message bytes when the relevant
session flags are set. It destroys any dialogue, disables the update
callback, retires the active stage handles, clears the pending handle
array and resets the three boss panels and phase-time field. The original
low front-flag lanes are set with the mask 0xE0.

The complete locked MSVC contribution matches with 30 independently
bound relocations, including both session predicates, the message-buffer
publication, and the native array access and handle-retirement helpers.
This is distinct from the smaller existing release_stage_resources
member at 0x004B64A0.
