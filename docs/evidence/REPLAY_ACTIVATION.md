# Replay activation and input chunk lifetime

The virtual activation entry at 0x00508F70 was absent from the provisional
inventory. Native ReplayInf's vtable slot at 0x005732E8 points to this
598-byte body, which returns at 0x005091C5. The complete 38-relocation
contribution now matches as ReplayRecord::enable, preserving the existing
source owner spelling until the RTTI/lifetime migration.

Activation enables update, extra update and draw nodes in that order and
resets replay input view zero. Recording mode releases the current stage's
old chunks, creates a fresh chunk, and captures the PlayerTable, fixed
point and focus byte. Playback mode restores the recorded PlayerTable,
position and focus, repopulates the position history, resets the stage's
two cursors and starts its frame count at zero, rebuilds the option
animations and clears the stopped bit. Both paths reset the global replay
frame counter. The mode-0 branch additionally resets that counter before
the common exit, as in the native source. The 59-byte disable override
only disables the extra update and draw nodes.

The 85-byte chunk-release loop saves each successor before destruction.
ReplayInputChunk's destructor detaches its intrusive link. The complete
68-byte destructor plus compiler-owned five-byte tail matches, as do its
shared 29-byte unwind handler and 36-byte FuncInfo, the generated
destroy_at bridge (16 bytes), and scalar deleting wrapper (49 bytes).
DiagnosticAllocator::release_object<ReplayInputChunk> matches the 97-byte
release body, destroying outside the lock and releasing storage under
lock slot 1. The two generated helpers and shared metadata are not counted
again as authored game code.

The 44-byte begin_playback member is distinct from the existing
reset_cursors member at 0x00509E10: initialization starts at -1, activation
starts at zero. Clearing the stopped bit is a separate 32-byte member.
The Player restoration helpers are documented in PLAYER_REPLAY_STATE.md.
No RTTI or full ReplayInf lifetime credit is assigned to this activation
checkpoint; the native owner constructor/destructor still need integration.
