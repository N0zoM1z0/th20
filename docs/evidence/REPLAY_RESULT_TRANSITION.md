# Replay result transition and panel

The playback sentinel reaches PauseInf::open_replay_result (0x004E5F30,
359 bytes, 35 relocations). This checks the replay-stopped bit before
entering mode 1 and substate 1, marks the game controller, builds the
result panel, replaces the menu animation, stops queued effects and
pauses music. It saves and resets the game clock and loading flag,
hides the dialogue and front animations, clears the practice flag and
marks playback stopped. It does not run the normal resume or practice
result transition.

PauseInf::build_replay_result_panel (0x004E60C0, 363 bytes, 19
relocations) spawns text animation 87, reads its actual sprite bounds,
and blits the surface using Graphics::viewports[1].adjusted_viewport.
The sprite destination takes extent_4c for the right edge and extent_48
for the bottom edge, with a one-pixel subtraction before converting to
LONG. The source viewport bounds do not receive the subtraction.

The six supporting authored members independently match: queue_pause_music
(29 bytes), mark_playback_stopped (32), clear_replay_front_panels (71),
clear_replay_front_handle (26), clear_replay_dialogue_handles (185), and
sprite_texture_index (48). The typed AnimationFile::file_index getter is
also byte-identical to the already matched folded first-word accessor at
0x0040C300 (16 bytes), with no duplicate byte credit.

The native narrow labels "front", "text" and "Pause" use established
immutable string identities. All eight complete contributions and their
75 relocations match with the locked ordinary C++20 profile.
