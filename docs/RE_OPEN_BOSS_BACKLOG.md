# TH20 — open reconstruction frontiers

Use the [handoff](RE_HANDOFF.md) for the next bounded checkpoint and the
[canonical ledgers](../config/matches.csv) for accepted coverage. The evidence
notes below retain earlier experiments; their old status statements may have
been superseded.

## Large open functions

| Native function | Current frontier |
| --- | --- |
| Dialogue VM `0x004B0720`, 9,433 bytes | The maintained root is five bytes short: it lacks an unreachable duplicate exit after case 18. A second `break` reproduces the bytes in a private probe but is not maintained source. The task helpers and [separate stage conclusion](DIALOGUE_STAGE_CONCLUSION.md) are exact. [VM evidence](DIALOGUE_EXECUTE_FRAME_FRONTIER.md). |
| Enemy integer operand reader `0x0049ABC0`, 4,157 bytes | Missing the five-byte unreachable exit after `-9892`. The related float reader and two integer helpers are exact. [Reader evidence](ENEMY_ECL_VARIABLE_READ_FRONTIER.md). |
| PlayerShot initializer `0x00504E90`, 2,949 bytes | The private 2,972-byte contribution including its switch table agrees outside relocation fields. Independent bindings for the zero-only callback table and the origin vector remain open. [Initializer evidence](PLAYER_SHOT_INITIALIZATION_FRONTIER.md). |
| Stone attack initializer `0x00512FB0`, 1,847 bytes | The private `StoneEnemyInf::Start` probe matches the full contribution and related callback support. Publication needs the real by-value EnemyID and erased callback ABI. [Ownership evidence](STONE_ENEMY_RECORD_RECONSTRUCTION.md#initializer-inputs-and-callback-abi). |
| Line and Infinite Laser rectangle counters `0x004CBFA0` and `0x004CB970`, 1,772 and 1,570 bytes | Both match in private ordinary COFF. The maintained providers still use the mixed-language diagnostic link and do not have canonical units. [Ordinary-COFF probes](LASER_LINEAR_RECTANGLE_HITS_FRONTIER.md#ordinary-coff-probes). |
| Enemy mesh deformation `0x004A4190`, 1,649 bytes | The root is nonexact; the native 101-byte radius-to-byte calculation stores a local with no identified reader. Do not add inert storage just to reproduce it. Constructor and retirement have separate exact proofs. [Mesh evidence](ENEMY_MESH_LIFETIME_RECONSTRUCTION.md). |
| Player initializer `0x004F9520`, 1,620 bytes | The private initializer, filename unwind and lifetime match. Integrate the native global `PlayerInf` owner and validate actual consumers of its changed declarations. See `.analysis/gpt62-player-load/next-owner.md`. |
| Stage early background draw `0x00472D10`, 1,063 bytes | The current candidate has one extra compiler NOP at `+0x203`; the documented 280 native instructions and 61 relocation roles otherwise align. See `src/StageResourceRenderPasses.cpp` and the [boundary ledger](../config/functions.csv). |

## Related smaller frontiers

- [ASCII text render](ASCII_TEXT_RENDER578_CONVERSION_CONTROLS.md), 578 bytes,
  and [centered narrow text](ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md),
  586 bytes, retain float conversion and ordering differences. The
  [294-byte submit](ASCII_TEXT_SUBMIT294_CLEANUP_CONTROLS.md) is exact.
- [Ascii SDK copy chain](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) and
  [PMR glyph offset growth](GLYPH_OFFSET_PMR_FIVE_PARENTS_NATIVE_FRONTIER.md)
  remain separate from the accepted queue, glyph core and compositing functions.
- [Renderer list constructor and reset](ANIMATION_RENDERER_LIST_HELPERS_40_42_NATIVE_FRONTIER.md)
  remain open despite both list-update parents matching. Three
  [Vector2 array constructors](ANIMATION_VECTOR2_ARRAY_60_64_61_NOEXCEPT_FRONTIER.md)
  still need the proper shared ABI without regressing existing consumers.

## Already closed

Do not reopen these on the strength of older frontier descriptions:
[Player state frame](PLAYER_STATE4043_NATIVE_FRONTIER.md#complete-ordinary-coff-resolution),
[Window D3D9 reset-state initializer](WINDOW_DEVICE_RESET_STATES_BOSS1954_FULL_SOURCE_FRONTIER.md#exact-closure),
[particle-grid update](ANIMATION_PARTICLE_GRID_UPDATE_2884_TYPED_OWNER_SOURCE_FRONTIER.md),
[Renderer ANM group parser](ANIMATION_FILE_GROUP336_NATIVE_FRONTIER.md),
[Front frame](FRONT_FRAME_EXACT.md) (the 6,073-byte function formerly described
as a Card battle controller), and [Enemy damage frame](ENEMY_DAMAGE_FRAME_FRONTIER.md).
For other exact roots, use the [evidence index](EVIDENCE_INDEX.md).
