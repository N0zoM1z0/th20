# Replay playback and recording frame callbacks

The native callback at 0x00507B70 (1,019 bytes, 36 relocations) reads three
16-bit input lanes from the current stage. It copies the old replay state,
updates the three lanes and their input history, and advances the byte-rate
sample every 30 frames. A three-word all-ones sentinel clears replay input,
opens the result menu, and sets the recording index to -1. The original
first slot-frame check precedes the negative-index guard; the maintained
source preserves that evaluation order and does not introduce a new guard.

The recording callback at 0x00507F80 (606 bytes, 33 relocations) copies
live input into the replay history, handles the configured held-button
step mode, writes rounded estimated FPS samples at 30-frame intervals,
and rolls over the input chunk at its 36,000-button limit. The independent
109-byte auxiliary writer at 0x00509EE0 advances the byte cursor and
returns whether it has reached 1,200 entries; the caller ignores this
return value. The 25-byte playback-stopped query at 0x004E6790 reads bit 1
of replay_flags.

The clock receiver is the native device-clock view; its estimated FPS is
the float at +0x38, already observed in WindowFrameDeviceClock437.cpp.
The typed 17-byte getter matches the physical head at 0x0049BE00, which
also serves Motion::vector_38_x, so no additional authored byte credit is
assigned. Likewise the stage array index at 0x00486E30 shares an existing
folded body. The input states are the established process_button_states
array at 0x005B88B0, not separate globals per lane. The result-menu call
uses the established PauseInf member at 0x004E5F30; its own source
reconstruction is described in [Replay result transition](REPLAY_RESULT_TRANSITION.md).

The ordinary COFF provider uses the locked C++20 /Od /Ob0 profile. Complete
comparison of all four authored contributions checks 70 relocations.
