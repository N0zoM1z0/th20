# Target architecture and reconstruction boundaries

The executable identity is pinned in [target provenance](TARGET_PROVENANCE.md)
and `config/target.toml`. Current local exact status is in [the handoff](RE_HANDOFF.md);
dated investigations are indexed in [evidence](EVIDENCE_INDEX.md).

## Native executable

| Property | Observed value |
| --- | --- |
| Format | PE32 / i386 / Windows GUI |
| Image base | `0x00400000` |
| Entry point | `0x005435E0` |
| Image size | `0x001F9000` (2,068,480 bytes) |
| Mapped .text virtual interval | `0x00401000..0x0056B47A` inclusive |
| Linker generation | 14.44 |
| Rich header | Absent in game; present in companion custom.exe |
| Sections | .text, .rdata, .data, .fptable, .rsrc, .reloc |

Imports establish Win32, DirectInput, DirectSound, Direct3D9/D3DX, XInput, WinMM,
COM and GDI+ dependencies. A CodeView path ends in `bin/Release/th20.pdb`. Debug
allocator labels name the original files under `src/core`, `src/game`,
`src/effect`, `src/pack` and `src/script`, and RTTI names 100 classes; both are
collected in [ORIGINAL_NAMES.md](ORIGINAL_NAMES.md). The labels also place
functions in their original files: each file's code is one contiguous block,
linked in path order ([ORIGINAL_SOURCE_FILES.md](ORIGINAL_SOURCE_FILES.md)).

## Maintained owner graph

The source uses canonical typed owners rather than method-only facades, under
ZUN's original class names where the executable records them (SprtInf for an
animation, SprtCtrlInf for the sprite manager, SprtID for a handle, FVector,
GameInf, CardInf, SptInf for the ECL manager; see
[ORIGINAL_NAMES.md](ORIGINAL_NAMES.md)). Storage, construction, destruction,
resource interfaces and emitted code have independent acceptance boundaries.

| Area | Established structure | Open questions |
| --- | --- | --- |
| Animation (SprtInf, SprtCtrlInf, SprtGroupInf, SprtID) | AnimationBase 0x4C0, SprtInf 0x5E4, pooled record 0x600; the 65,536-record pool, files, textures, vertex staging and all draw modes; one SprtCtrlInf class owns every pool method | SprtCtrlInf+0x6000DFC..0x6000DFF; renderer-group and interrupt numbers stay numeric (script-local) |
| Animation callbacks (SprtFuncBaseInf) | Eight-byte base, five virtual slots; cdecl entry/script callbacks | Concrete owner names of lambda adapters |
| ECL (SptInf, SptResourceInf, EclResourceInf) | Runtime, manager and loader; stack/frame/async, indexed selection and instruction resolution; `ecl_opcode` and `ecl_variable` enums | None known |
| Enemy (EnemyInf, EnemyCtrlInf, StoneEnemyCtrlInf) | EnemyState, movement, parameters, handles, defeat and the stone enemies | `BulletDrops` modes 2 and 3 |
| Scheduler (FuncCtrlInf, funcChainInf) | Controller, nodes, sorted registration and dispatch; `chain_action` results | None known |
| Player/Bomb/Bullet/Laser/Item/Hit | Typed ownership, pools, Context publication, damage and spawning | Laser `state = 3` from `cancel_self`; whether `player_state::clearing_lasers` is reachable |
| Archive/File/Progress (ScoreInf) | PMR/heap ownership, cipher/LZSS, file I/O, typed records and serialization | Reserved header words keep neutral names |
| Graphics/mesh (Graphics, RenderMeshInf) | Device, render targets, viewports, scene switch, meshes and render-state caches | None known |
| Sound (SoundInf, CSoundManager, CStreamingSound) | Command ring, preload, streaming and levels | None known |
| Game and Front (GameInf, FrontInf, MsgInf) | Game loading/frame/stage, HUD, dialogue | None known |
| Platform/UI | Window frame loop, input, menus, AsciiInf text | None known |

SprtInf +568 points to the actual virtual callback base. +5DC is an
`AnimationEntryCallback`; +5E0 is an `AnimationScriptCallback`. +5C8 is generic
`void* user_data`, because native producers publish different real owners.
The two parent pointers +558/+55C serve distinct operations. Vertex storage has
independently established 20-, 24- and 28-byte layouts; they are not interchangeable.
See [source ownership](SOURCE_MAP.md) for maintained files and focused evidence.

## Whole-function status

The main Animation VM (39,470B at 0x0042B5D0), Enemy opcode dispatcher
(41,967B at 0x0048C010), Bullet extended commands (12,140B at 0x0047DCF0)
and Animation Draw (5,993B at 0x00443880) are all maintained canonical local
exact functions. Their complete COFF extents include the original tables
and other owned contributions. The earlier partial-source frontier records
are historical. The quad-submit and Bullet emitter bosses, ECL Runtime
tick, Dialogue VM and Player state frame are also locally exact.

See [source ownership](SOURCE_MAP.md) for the current providers and
[the remaining work list](RE_OPEN_BOSS_BACKLOG.md) for all open authored
functions. Exact callees do not establish whole-program linkage.

The SprtCtrlInf allocation and still-unresolved original
SprtCtrlInf+0x6000DFC..0x6000DFF field are documented in the focused
[Animation pool lifetime proof](evidence/ANIMATION_POOL_LIFETIME_RECONSTRUCTION.md)
and [native knowledge base](KNOWLEDGE_BASE.md), not necessarily repeated in
the short current handoff. Do not invent an owner field or padding from
negative searches. Ghidra function bodies can omit valid listing
instructions; only the complete original PE control flow/tables establish
whole native extents.

The whole game links, is position independent (a reordered link behaves the
same) and replays a full Lunatic all-clear frame by frame identically to the
original; see [GAME_LINK.md](GAME_LINK.md),
[POSITION_INDEPENDENCE.md](POSITION_INDEPENDENCE.md) and
[REPLAY_TESTING.md](REPLAY_TESTING.md). The current phase is semantic
readability ([SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md)).
Function-level evidence documents are dated records and use the class names
of their time; [ORIGINAL_NAMES.md](ORIGINAL_NAMES.md) maps old names to current ones.
