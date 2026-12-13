# Enemy controller frame

The complete maintained frame at 0x004A5040 selects the renderer view,
clears both per-frame counter words, decrements the phase timer and
publishes its seconds and hundredths. It iterates live enemies, releasing
those marked for removal or returning a nonzero tick result. Surviving
enemies clear state bit 2. After the iteration it updates the Stone
controller, sets Player entity bit 5 from the accumulated clock scale,
restores that scale to one, and advances the controller timer.

The native 734-byte member increments a local counter at 0x004A5239
initialized at 0x004A5080, but never reads it outside the increment.
The maintained natural source does not invent a use for that counter.
Its 715-byte contribution preserves the observed meaningful operations,
and is source-present without exact credit. The original signed phase
count at +0xCC is now represented as signed.

The 23-byte Timer division at 0x004A3F00, 39-byte Player entity flag
setter at 0x004AB850, and 103-byte referenced enemy release template
at 0x004A2720 match their complete native bodies. The release helper's
27-byte virtual destructor bridge independently matches the already
established physical head at 0x0041F880; no duplicate credit is claimed.
