# Replay stage initialization

The native 315-byte ReplayInf::begin_stage at 0x0050A6B0 prepares the
recording or playback state when the current scene reuses its replay task.
Recording allocates a new stage snapshot, publishes it at the current
stage index, records the script RNG's last value, seeds the progress RNG,
clears the script RNG counter, and stores the signed stage number and the
native new-game bit. Playback resets the selected stage's stream cursors,
restores both RNG seeds from its state and clears the same counter.

The two modes preserve their distinct native order of operations. The
scene loader now calls the real ReplayInf member and current replay
pointer rather than the borrowed card-facing view. Its existing 4119-byte
body retains all native relocation targets. The complete new function
matches with independently established calls and allocation label.
Evidence: .analysis/gptweb-replay-begin/bind.py.
