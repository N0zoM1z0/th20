# Replay rate overlay and music seeking

`ReplayRecord::draw_overlay` (0x00508360, 278 bytes, 15 relocations) draws
the recorded playback-rate sample at (383, 450, 0) only during playback
with a live game controller. It renders the unsigned sample through the
original "%3d" formatter, using red-tinted text below 30, a lighter tint
below 50, and white otherwise. It restores white after submitting the text.
Recording does not draw this indicator.

`SoundInf::seek_music` (0x004E68C0, 49 bytes, one relocation) snapshots the
current stream pointer and forwards the double-precision playback position
to the existing exact `StreamingSound::seek_seconds` (0x0045BEB0). The
native wrapper does not check for a null stream.

The overlay's numeric position comes from two unique immutable float
payloads at 0x00573708 and 0x0057370C. The latter is also independently
anchored by the Stone menu. The 30 and 50 thresholds already have exact
literal bindings; the standalone "%3d" is in the replay.cpp string group
at 0x005734A8, between the replay allocation and writer diagnostics. The
other byte occurrence is a suffix of the score-ranking format, not the
standalone format.

Both maintained C++20 providers pass complete scoped ordinary-COFF replay.
The remaining update overlay at 0x005081E0 uses a separate PlayerTable
frame-count clamp at 0x0050A050 to resynchronize music after fast-forward;
that clamp and update still need canonical source.
