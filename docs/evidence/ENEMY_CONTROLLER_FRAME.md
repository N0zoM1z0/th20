# Enemy controller frame

The complete maintained frame at 0x004A5040 selects the renderer view,
clears both per-frame counter words, decrements the phase timer and
publishes its seconds and hundredths. It iterates live enemies, releasing
those marked for removal or returning a nonzero tick result. Surviving
enemies clear state bit 2. After the iteration it updates the Stone
controller, sets Player entity bit 5 from the accumulated clock scale,
restores that scale to one, and advances the controller timer.

The 734-byte native member also initializes a frame-local tally at 0x004A5080
and increments it at 0x004A5239 on both the removal and survivor paths, before
advancing the iterator. The complete flow establishes that this is a count
of visited enemies, not a count of survivors or an additional controller
field. No subsequent instruction reads the tally outside its own increment.
The maintained C++ retains that actual original loop bookkeeping without
inventing a later consumer. This is the observed initialization and increment,
not an extra local introduced to tune unrelated stack slots.

The complete body now matches all 734 bytes and 40 relocations. The
iterator cleanup text at 0x00569740 (52 bytes) and its unwind table and
FuncInfo at 0x005AAA04 (44 bytes) also match. The original signed phase
count at +0xCC remains signed. The older 715-byte source omitted the tally
and is superseded.

The 23-byte Timer division at 0x004A3F00, 39-byte Player entity flag
setter at 0x004AB850, and 103-byte referenced enemy release template
at 0x004A2720 match their complete native bodies. The release helper's
27-byte virtual destructor bridge independently matches the already
established physical head at 0x0041F880; no duplicate credit is claimed.
