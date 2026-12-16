# Enemy State frame and life phase

`EnemyState::tick` at `0x004A8260` matches its 1,258-byte body and complete
1,280-byte contribution, including the aligned five-entry facing table at
`0x004A874C`. All 79 relocations agree. Its Pattern advancement helper at
`0x004A5320` is separately exact over 35 bytes.

The State guard precedes script advancement and the damage frame. A nonzero
result from either returns `-1`; only the successful path reaches mesh and
animation updates. The ordinary animation path resolves each handle, adds
its offset and live parent position, then dispatches five facing modes. The
viewport-relative path only forwards the State motion position. After Pattern
advancement the frame decrements the two positive countdowns, increments both
age timers, and clears the script-advance bit. A separate block for the Pattern
call retains the original NOP before the countdown work with `/fp:precise`.

The 427-byte life phase at `0x004AA250` also matches, with 15 relocations. The
setter at `0x00412DA0` writes Health `+0x10`, the scaled-health threshold; it is
not the initial-health setter at `0x00411570`, which writes `+0x04`. The new
threshold method independently reproduces the folded setter without counting
its bytes again. The native loop counts consumed entries before the active
life record; that count does not participate in phase selection. A successful
transition credits the Enemy's Context record, consumes the life gate, resets
the timer, and returns the inline script name.

The State tick owns no unwind metadata. The complete native decoding, literal
and relocation comparisons, and affected-only replay are in
`.analysis/gpt62-state-tick/` and `.analysis/gpt62-enemy-damage/`. The next
open contribution in this call chain is [mesh deformation at `0x004A4190`](ENEMY_MESH_LIFETIME_RECONSTRUCTION.md#origins-and-whole-deformation).
