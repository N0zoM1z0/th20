# Replay reading and task initialization

`th20::ReplayRecord::read_file` (`0x00508B90`) matches 981 code bytes and
40 relocations. It reads a loose replay in two pieces, checking the file
header's magic, version and three structure sizes before loading the payload.
Demo playback gets the whole file from the resource archive and borrows the
packed pointer after the header. Both paths decrypt and expand the payload
into storage owned at `+0x248`. The reader wires each playback slot to the
stage state, button bank and auxiliary bank in that buffer. It does not parse
the two `USER` blocks. The stage loop uses six entries when the stored count
is eight or more. The path and string unwind matches at `0x0056A790` (60 text
and 52 metadata bytes).

`initialize` (`0x00508480`) matches 1,661 bytes and 103 relocations. Mode 0
captures configuration, the four component choices and state bytes, the random
seed, and the player table. Mode 1 restores the configuration, weapon choices,
seed and table and resets the active slot's two input cursors. It uses the
recorded spell index to choose the practice mode. Both install update
callbacks at priorities 21 and 46 and a draw callback at 91. Mode 2 only reads
the file. All four callback bridges match; the main playback, recording and
update-overlay bodies remain separate. The [rate display and music seek](REPLAY_RATE_OVERLAY.md) now match.

The snapshot constructors establish `Configuration` at summary `+0x20` and
the replay copy of `PlayerTable` at stage `+0x70`. The three recording allocations
match, including their sized-deletion funclets and metadata (153 text and 132
data bytes). The component setter includes all four jump targets and its
alignment byte. The folded random accessors and 20-byte slot indexer were
compared but receive no new coverage credit at shared addresses.

The factory and virtual lifetime are still open. Native traces are in
`.analysis/gpt62-replay-read/`; `owned-final.log` records the independent
comparisons against the canonical objects, including the unwind contributions.
See also [Replay record writer](REPLAY_RECORD_WRITE.md) and
[Title replay browser](TITLE_REPLAY_LIST.md).
