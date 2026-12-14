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
COM and GDI+ dependencies. A CodeView path ends in `bin/Release/th20.pdb`; source
strings name `src/game`, `src/pack` and `src/script`. These are discovery evidence,
not proof of optimization flags or subsystem ownership.

## Maintained owner graph

The source uses canonical typed owners rather than method-only facades. Storage,
construction, destruction, resource interfaces and emitted code have independent
acceptance boundaries; a complete declaration may still have undefined methods.

| Area | Established structure | Remaining integration boundary |
| --- | --- | --- |
| Animation | Base 0x4C0, Animation 0x5E4, pooled record 0x600; complete 65,536-record pool lifetime, real values/links/vertices, descriptors/binding, template lifetime and File destruction | Remaining render/text frontiers and full renderer resource integration |
| Animation callbacks | Eight-byte base, five virtual slots; cdecl entry/script callbacks | Remaining concrete owners, lambda adapters and native RTTI name identity |
| ECL | Runtime 72, Manager 112, Loader 564; actual stack/frame/async and indexed selection, whole Runtime tick, buffer registration and instruction resolution | Full resource/startup graph and whole-program linkage |
| Enemy | Actual EnemyState/Enemy, movement, parameters, handles and whole defeat; independently identified 0xB4 StoneEnemyController, exact 0x34 StoneEnemyRecord constructor/factory and source-present nonexact record-append wrapper | Enemy dispatch is exact; remaining Stone append, zero-vector fallback and resource/VM integration |
| Scheduler | Actual controller/nodes, observed lists, sorted registration/dispatch and scalar allocation/release | Unlocked removal emission and process-global startup |
| Player/Bomb/Bullet/Item/Hit | Typed ownership, pools, Context publication, SHT/damage consumers, Hit allocation/lifecycle and Item spawning | Whole damage query, full gameplay, resource callbacks and remaining controller factories |
| Archive/File/Progress | Real PMR/heap ownership, cipher/LZSS, file I/O, typed records, load/parse/serialization and destruction; **whole original 1,036B compressor and 706B decoder are already strict exact** | Remaining File write/SaveManager emission, integration and startup |
| Graphics/mesh | Actual Graphics, device/format accessors, RenderMesh, owned mesh allocation/retirement, real 28-byte quad vertices; **2,725B texture/sampler-state** and **1,163B blend-state** D3D9 renderer bosses each whole strict exact, with real PE switch tables | 3,159B quad submission is **whole strict exact** (3,180B including genuine NOP/case table); the separate 5,993B Animation Draw dispatcher is **local strict exact**; renderer creation, mesh/resource integration and full-program linkage remain open |
| Sound | Actual SoundInf storage and loading/preload protocol | Full runtime startup and resource-owning integration; the 244B notification worker is exact |
| Game and Front | Typed GameController lifetime, complete loading/frame/stage startup; Front storage, creation, stage loading/retirement, frame, drawing, score publication and enable | Whole-program startup/linkage, Front resource-owning lifetime, remaining Dialogue and menu protocols |
| Platform/UI | Verified window/input/value/menu components; complete AsciiInf and Dialogue storage/construction, exact follow-box geometry and callback routing | Ascii enqueue/grouped-score and Dialogue VM are locally exact; remaining text/render paths, OS resources and global initialization |

Animation +568 points to the actual virtual callback base. +5DC is an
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

The Renderer allocation and still-unresolved original
Renderer+0x6000DFC..0x6000DFF field are documented in the focused
[Animation pool lifetime proof](ANIMATION_POOL_LIFETIME_RECONSTRUCTION.md)
and [native knowledge base](KNOWLEDGE_BASE.md), not necessarily repeated in
the short current handoff. Do not invent an owner field or padding from
negative searches. Ghidra function bodies can omit valid listing
instructions; only the complete original PE control flow/tables establish
whole native extents.

The whole game links and runs headless to Stage 1 gameplay; see
[GAME_LINK.md](GAME_LINK.md). Historical
semantic fixtures describe dated investigations; that portable suite is retired.
Current validation uses affected native comparisons and the retained oracle/tool
checks, with startup, resource lifetime and runtime integration still open.
