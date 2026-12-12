# TH20 — open native reconstruction Bosses and source frontiers

This is a working priority map; the [current handoff](RE_HANDOFF.md) selects
the next bounded task. Historical measurements retain their evidence dates;
original native addresses/sizes and status are corroborated against
`config/functions.csv` and the original PE evidence named below.
For authoritative admission status, consult `config/match-units.toml`,
`config/matches.csv` and the [short handoff](RE_HANDOFF.md). A game
function is **not exact** merely because its caller or all children
are exact. Historical proof documents preserve their original
source/byte mismatches; some old status prose predates later commits.

## A. Major source-present, still NONEXACT game functions

Game loading is closed: [the complete 4,119-byte body and 4,152-byte owned
contribution](GAME_LOADING_EXACT.md) have canonical exact proof. Front frame,
drawing and enable are also accepted. The 5,993-byte Animation main Draw
dispatcher at `0x00443880` is now canonical exact under pinned MSVC `/Od /Ob1`;
its 6,316-byte contribution and all 235 relocations are accepted. It is no
longer open.
[Ascii queue/score roots](ASCII_SCORE_QUEUE_EXACT.md) are accepted;
the [deeper SDK copy-chain frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md)
remains private and nonexact.

The PlayerShot [1,652-byte beam hit](PLAYER_SHOT_BEAM_HIT_FRONTIER.md),
[853-byte firing update](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md#the-853-byte-controller-update),
[617-byte outer frame](PLAYER_SHOT_CONTROLLER_FRAME.md),
[record dispatch](PLAYER_SHOT_RECORD_DISPATCH.md) and
[acquisition](PLAYER_SHOT_ACQUISITION.md) are canonical, along with the frame,
motion and other hit callbacks. The remaining
[2,949-byte initializer / 2,972-byte contribution](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
has two unresolved data fields: the zero-only callback table and independent
origin. Its typed prefixes establish bases, not full table bounds.

The [663-byte Player death transition and eleven dependencies](PLAYER_DEATH_STATE_RECONSTRUCTION.md)
are canonical. The enclosing [4,072-byte state frame](PLAYER_STATE4043_NATIVE_FRONTIER.md)
remains nonexact because other independent call/data bindings are still open.

The [2,227B GDI text core](GLYPH_TEXT_CORE2227_STRICT_EXACT.md) and
[2,245B glyph compositor](GLYPH_MASK_COMPOSITE2245_STRICT_EXACT.md) are now
whole exact. The [151B insertion and allocator construction](GLYPH_QUEUE_FORWARDING_STRICT_EXACT.md)
are now exact as support code; the separate 35B offset wrapper remains open.

The former **508B/511B Renderer list-update pair is no longer open**:
[CORE/RECON-1110 whole native strict exact proof](ANIMATION_RENDERER_LIST_508_511_STRICT_EXACT.md)
recovered the original `/sdl` class-key preclear, with **82/82** prior
strict units preserved. Keep the original 40B list constructor and 42B reset
on their *separate* NONEXACT helper backlog; they were not credited here.
A [bounded 40B constructor double-tail probe](ANIMATION_RENDERER_LIST_HELPERS_40_42_NATIVE_FRONTIER.md)
now reproduces all 40 original code bytes in length/16 i386 instructions,
34/36 ordinary bytes, original folded E8; two ModRM bytes and the reason
for the same-address duplicate tail write remain open and are **not**
canonically accepted.

| Original physical Boss | What is recovered; genuine next work |
| --- | --- |
| **Renderer ANM resource group decoder** `0x0044EBF0`, **336B/83-i386** | `src/AnimationFileGroupParse336.cpp` now leaves the actual reader-size output uninitialized, as in native code. The earlier 336B candidate zeroed the wrong slot: native entry zero is at `[ebp-0x120]`, output is `[ebp-0x10C]`. Current candidate **326B/82**, with all six call/eight data roles and the remaining instruction/branch protocol preserved; the unmatched 10B zero store and four-byte frame allocation remain open. No inert local is added. The 1,022B loader and 269B preloader retain their exact evidence. [Native slot and source proof](ANIMATION_FILE_GROUP336_NATIVE_FRONTIER.md). |
| **ASCII text render and submit** `0x0044B020` **578B**, `0x0044FFF0` **294B** | `src/AsciiTextRender578.cpp` and `src/AsciiTextSubmit294.cpp` remain NONEXACT. The 578B renderer's 574B candidate has five SSE operand-byte differences; the 294B submit's 292B candidate lacks two original compiler NOPs after cleanup. Owned submit EH code and metadata are independently exact. [578B conversion controls](ASCII_TEXT_RENDER578_CONVERSION_CONTROLS.md), [294B cleanup controls](ASCII_TEXT_SUBMIT294_CLEANUP_CONTROLS.md). |
| **Centered narrow Renderer text** `0x0044ADD0` **586B/140-i386** | `src/AnimationRendererCenteredText586.cpp` remains NONEXACT. Native order is advance → strlen → length conversion → quarter span → sprite half → subtraction. Keep the real narrow-character ABI; neither the 582B typed-length control nor the same-length reordered formula restores that sequence. [Current expression-order controls](ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md#2026-11-26-expression-order-controls-after-the-narrow-abi-correction), [narrow CRT proof and separately exact 417B caller](RENDERER_TEXT_NARROW_CRT_ABI.md). |
| **200-particle virtual grid update** `0x0045C360`, **2,884B/768-i386** | The complete maintained body is **2,888B/770**, with the native **0x19C frame**, **99/99 signature-checked E8 destinations**, **25 data roles**, **6/99** physical E8 sites and total displacement delta **430**. The postfix `Timer::operator++(int)` ABI is corrected; the old 2,875B prefix candidate matched only 98/99 actual destinations. Four-byte local-slot displacement and x87/SSE materialization remain open. [Current source/native frontier](ANIMATION_PARTICLE_GRID_UPDATE_2884_TYPED_OWNER_SOURCE_FRONTIER.md), [Timer/lifetime proof](ANIMATION_PARTICLE_GRID_UPDATE_2884_ESI_POLAR_LIFETIME_CONVERGENCE.md). **SOURCE-PRESENT/NONEXACT**; exact child methods do not establish parent exactness. |
| **Enemy mesh lifetime** `0x004A4190`, **1,649B** | `src/EnemyMesh.cpp` has reconstructed behavior but is not whole strict exact. [Original work](ENEMY_MESH_LIFETIME_RECONSTRUCTION.md). |
| **Window D3D9 reset-state Boss** 0x0041A2C0, **1,954B/507-i386** | Maintained source is 1,911B/499-i386 with all 43 game E8 roles and 47 PE data-target roles in order, but the original GS-cookie/stack lifetime remains unmatched; NONEXACT. [Full source frontier](WINDOW_DEVICE_RESET_STATES_BOSS1954_FULL_SOURCE_FRONTIER.md). |

## B. Large dispatcher and state-machine work

The [Enemy ECL dispatcher](ENEMY_41967_DISPATCH_STRICT_EXACT.md),
[Bullet extended commands](BULLET_12140_STRICT_EXACT.md) and
[Animation VM update](ANIMATION_UPDATE_VM_RECONSTRUCTION.md) are closed.
The former Enemy inline-case and host studies remain linked from the
[dispatcher checkpoints](ENEMY_41967_DISPATCH_TABLE_FRONTIER.md).
The [626-byte dialogue command and 156-byte allocator](FRONT_INF_DIALOGUE_COMMAND626_SOURCE_FRONTIER.md)
are separate open callees.

The 10,889-byte [PauseInf menu dispatcher](PAUSE_MENU_RECONSTRUCTION.md)
at `0x004E2260` is canonical exact. The 8,686-byte
[StoneMenuInfo dispatcher](STONE_MENU_UPDATE_FRONTIER.md) at `0x005167B0`
is also canonical exact, as is its [3,704-byte draw method](STONE_MENU_DRAW_RECONSTRUCTION.md)
at `0x005189C0`. The [9,433-byte Dialogue VM](DIALOGUE_EXECUTE_FRAME_FRONTIER.md)
at `0x004B0720` has maintained source and 27 exact tasks, completions and
helpers. Its root is five bytes short: the private two-`break` case-18 probe
matches, but is not maintained source. Opcode 21's StageClear factory,
update and draw are exact; the separate `0x004BC570` transition is open.

The [4,673-byte Enemy damage frame](ENEMY_DAMAGE_FRAME_FRONTIER.md) at
`0x004A5DF0` is the next source-open focus. The frame and two phase methods
have attested receiver and extent evidence. The [Enemy ECL readers](ENEMY_ECL_VARIABLE_READ_FRONTIER.md)
are separate: `read_float` is exact, while `read_integer` lacks a five-byte
unreachable jump after operand `-9892`. The [Item frame and reward paths](ITEM_INF_UPDATE_MAIN_RECONSTRUCTION.md)
are exact.

## C. Smaller outstanding ABI and ownership frontiers

- **Player state-frame bindings** at `0x004F7430`: the complete maintained 4,072B contribution matches ordinary bytes, but independent relocation bindings, especially the zero-vector anchor, remain open. The 4,043B code body is source-present/authored and NONEXACT. The outer ShotController and death calls now have independent callee proofs. [Native scope and next evidence](PLAYER_STATE4043_NATIVE_FRONTIER.md).

These should be addressed *alongside* major Bosses, not instead of them.

- The **104B polygon draw wrapper** has an original saved-ESI lifetime
  mismatch despite surrounding 233B/827B/1,204B exact parents.
  [Scoped proof](ANIMATION_POLYGON_MOTION_CALLERS_76_104_FRONTIER.md).
- **Three separate 75B Vector2 array constructors** retain a
  `struct`/`class`/`noexcept` and shared-header ABI issue; changing
  the global declaration affects a huge existing exact include closure.
  [Whole original evidence](ANIMATION_VECTOR2_ARRAY_60_64_61_NOEXCEPT_FRONTIER.md).
- **35B PMR glyph offset vector insertion**, 108B/488B growth and
  original 158B glyph task-node constructor differ under modern STL.
  Preserve genuine PMR allocator/ownership behavior.
  [35B](GLYPH_MASK_EMPLACE35_NATIVE_FRONTIER.md),
  [growth](GLYPH_OFFSET_PMR_FIVE_PARENTS_NATIVE_FRONTIER.md),
  [158B node](GLYPH_QUEUE_NODE_CTOR158_NATIVE_FRONTIER.md).

## D. Recent large exact closures — do NOT rework as pending

- **Player main frame, 3,111B**, and **movement, 555B** are now whole strict exact. Preserve their separate C++20/C++14 profiles and complete call/data proofs. [Main frame](PLAYER_MAIN3111_STRICT_EXACT.md), [movement](PLAYER_MOVEMENT555_STRICT_EXACT.md).

- **Window frame scheduler** 0x004193E0, **884/884B strict exact**:
  239 i386, 32 E8 calls, 21 PE HIGHLOW fields and 672 ordinary bytes.
  [Whole proof](WINDOW_FRAME_SCHEDULER_BOSS884_STRICT_EXACT.md).
- **Window frame pipeline and controllers:** the 113B pipeline, 164B/385B
  Presenters, 370B/433B/583B controllers, 574B screenshot scene, 31B repeat
  selector, 346B clock, 32B dispatch and 88B pending-capture leaf are exact.
  The separate 1,954B D3D9 reset-state Boss remains NONEXACT (listed in A).
- **Graphics D3D9:** 846B camera matrix, 194B device transform, 284B viewport
  clip switch, 136B resource release and 53B worker-close leaf are exact.
- **Card:** 875B update, 797B draw, 645B clock plus 37B callback, 121B
  registration plus two 13B callback bridges, 32B HUD leaf and 38B/41B archive
  selectors are exact. The [1,896B Card start](CARD_START1896_STRICT_EXACT.md)
  is now exact, including its owned exception code and metadata. The 602B
  finish was already [whole exact](CARD_FINISH_602_STRICT_EXACT.md); the
  6,073B battle controller remains open.
- **Animation resources/rendering:** 1,022B loader, 269B preloader, 182B
  find/wait, 40B file lookup, 417B formatted-text caller and the four
  BGRA/ARGB texel helpers are exact. The adjacent 586B narrow text caller
  and 294B submit remain open.
- **Textures and surfaces:** 2,745B texture finalizer, 562B uploader, 439B
  surface copy and 581B surface effect are exact.
- **Filesystem and provenance:** the 157B game-file existence helper is exact.
  The four texel helpers' 692B are reclassified as custom game code, not
  counted twice. See the [evidence index](EVIDENCE_INDEX.md) for the complete
  proof map and additional exact leaves.

## Safe continuation contract

The canonical status source is the live CSV/TOML, not this dated list.
Use the original immutable target with hash checks and exact physical
E8/PE HIGHLOW proof before accepting an original body. Keep meaningful
C++ with correct owner, ABI, original branches, EH and return semantics;
no padding, asm, fabricated locals, shortened extent or false authored
credit. `git status` dirt belongs to the active agent and must be
resolved, not ignored. Commit stable source work with the session's requested prefix;
only replay source units actually touched, never a full cold replay.
For documentation/ignored-artifact-only cleanup there are **zero affected
native units** and no reason to rebuild MSVC objects.
