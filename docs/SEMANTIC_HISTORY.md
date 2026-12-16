# Semantic reconstruction history

Append-only records of accepted semantic batches, in the format described in
[SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md#batch-record). Current
declarations live in the linked sources; exact status lives in the ledgers.

### SoundInf levels and stream base — 2026-12-15

Question: are the separate globals `music_volume`, `effect_volume`,
`option_music_attenuation_5c0014` and `wave_file_base_offset` distinct
objects, or members of `process_sound`?

Observed: `process_sound` is the 0x57E8-byte `SoundInf` at 0x005BA830. The
four globals sit at 0x005C000C, 0x005C0010, 0x005C0014 and 0x005C0004, which
are `SoundInf`+0x57DC, +0x57E0, +0x57E4 and +0x57D4. The sources wrote the
same values through both names: `SoundInf::update_levels` stores
Configuration `value_7e`/`value_7f` into `music_level`/`effect_level` and the
music DirectSound volume into `field_57e4`. `OptionTaskInf::apply_volume`
writes the same three values through the globals. `CSound` reads
`music_volume` for the music buffer volume and `effect_volume` for effect
buffers. The stream reader adds `wave_file_base_offset` to every file
position; the only write is the constructor's zero. The game link had bound
these names to the container as member views.

Names:
- `music_level`, `effect_level` keep their names (structural role:
  configured 0-100 levels applied by `CSound`).
- `field_57e4` becomes `int32_t music_directsound_volume` (structural role).
  It is written as `5000*scale - 5000` or -10000 when muted, then scaled by
  9/10 in hundredths of a decibel, and it is signed. No reader is known in this
  build.
- `field_57d4` becomes `wave_file_base_offset` (lifecycle fact: cleared at
  construction, added to stream positions).
- Kept as observed, not renamed: both level writers choose between the muted
  value and the computed volume on `effect_level`, although the volume uses
  `music_level`.

Consumers outside `SoundInf` now use `process_sound.<member>`. This emits the
same absolute access as the former global, and the manifest relocations name
`process_sound` at 0x005BA830 with the member offset as addend.
`known-globals.csv` records the four addresses as members.

Layout: `offsetof(SoundInf, ...)` assertions for all four members.

Oracles: `SoundInf.hpp` include closure, 94 objects, 359/359 units exact. The
game relinks with 18 instead of 22 member views. `verify-game-pi.py` result
unchanged. The game starts and enters gameplay headless.

### WindowState frame loop — 2026-12-15

Question: which object owns the frame runners, present variants, the
seconds clock and the per-frame Graphics state that the sources reached
through `NativeWindowFrameScheduleView`, `NativeCardWindowTimeView`, two
Graphics view types and nine member-view globals?

Observed:
- Every runner and present function is a thiscall on `window_state`
  (0x005B6758). WinMain picks the runner:
  - 0x00419C20 when `flags.unlimited` is set;
  - 0x0041A030 when the device presents every vertical blank and
    `frame_skip` is zero;
  - 0x00419DE0 otherwise.
- Each runner updates the function chain and draws every
  (`frame_skip`+1)th frame.
- 0x004193E0 computes a sleep budget, polls the raster status for vertical
  blank, presents, resets the device on loss, then sleeps the adaptive
  amount. 0x004199A0 presents at once. 0x00419A50 sleeps to 1/60 s when
  `presentation_mode` is 1.
- The +0x2104 array holds four 12-byte entries. +0x2100 selects one; it is
  0 by default, 1 on the title screen and 2 from the fifth gameplay frame.
  Construction resets them with caps of 15, 12, 12 and 8.
- Each entry follows the frame's sleep budget down at once. After 15
  frames with spare time it climbs by 1 ms, up to the cap.
- The former member views are `Graphics` members:
  - 0x5C4F84 is `configuration.frame_skip` (7 readers);
  - 0x5C4F89 is `configuration.presentation_mode`;
  - 0x5C4E24 is `presentation` (the `Reset` argument);
  - 0x5C5B18 is `update_duration`;
  - 0x5C5AF8 is the `fog_enable_state` cache: `graphics_enable_fog` and
    `graphics_disable_fog` compare it, and each drawn frame stores 0xFF
    to it;
  - 0x5C586C is written 2 after a successful Reset and 3 when WinMain
    recreates the device. Ghidra shows four writes and no read.
- 0x00412540 is a zero-returning body, called at the end of each runner
  and shared by other zero-returning members.
- `FPSInf::sample_frame_rate` (0x004ABD50) reached its fields through
  `this+0x18` casts. They are `FPSInf` members at the same offsets.
  `replay_slowdown` reports `100 - presented/expected * 100`; the expected
  total grows by 60 per unpaused second, and the presented total by the
  measured rate, or 60 when the rate is above the minimum.

Names:
- `run_frame_scheduled`, `run_frame_vsync`, `run_frame_fixed_step`,
  `present_scheduled`, `present_immediately`, `present_paced`,
  `prepare_present` and `current_seconds` are behavioral.
- `end_frame` is structural only.
- `RepeatCounter{first, second, elapsed}` becomes
  `PresentSleep{maximum_ms, current_ms, stable_frames}`, `input_latch`
  becomes `present_sleep_profile`, and `repeat` becomes `present_sleep`.
- Graphics: `reset_countdown` becomes `device_reset_status` (writes only),
  `render_value` becomes `fog_enable_state`, and
  `create_surface_targets_4dbd70` becomes `create_surface_targets`. The
  view method 0x004DD840 becomes `Graphics::release_surface_targets`.
- FPSInf: `time_28`/`time_30` become
  `presented_frame_total`/`expected_frame_total`. `frame_seconds_4abd50`
  becomes `sample_frame_rate`, and `frame_pipeline_4ac0e0` becomes
  `capture_wall_clock`.
- Kept: `slow_frame_count` (incremented when the rate is above the maximum,
  so the name may be inverted), the scheduler constants and the
  `NativeGlyphCanvasView` cast in `present_scheduled`.

Source shape: `&present_sleep[present_sleep_profile]` and direct `FPSInf`
members emit the same bytes as the former byte-offset casts.
`current_seconds` still addresses `window_state` absolutely, as the
original does. `scripts/rename-symbols.py` carried the symbol renames
through the manifest and ledgers, including `__ehhandler$` names; the nine
data views became `process_graphics` relocations.

Layout: assertions for `present_sleep_profile`, `present_sleep`,
`presentation`, `device_reset_status`, `fog_enable_state`, the two
Configuration bytes and the FPSInf totals.

Oracles: include closure of `WindowState.hpp`, `Graphics.hpp`,
`NativeCardClockViews.hpp`, `NativeWindowFrameClockView.hpp` and the removed
`NativeWindowFrameScheduleView.hpp`. That is 188 objects, all exact after
two missing includes were fixed. Relink: member views 18 to 9, aliases 158
to 148. `verify-game-pi.py` unchanged. A headless run reaches gameplay.

### WindowState render scale and present-sleep profile — 2026-12-15

Question: are `native_loading_flag_5b8858`,
`native_screen_draw_extent_{x,y}_5b87f{8,c}` and `native_texture_scale_5b8818`
separate globals?

Observed:
- They are `window_state` +0x2100, +0x20A0/+0x20A4 and +0x20C0.
- `native_loading_flag_5b8858` had a definition in `LoadingInfRuntime.cpp`,
  which the game link overrode by member view.
- +0x2100 is the `present_sleep_profile` named in the previous batch. The
  title, loading, pause and replay-result code that "set the loading flag"
  select profile 1 and restore the saved profile afterward.
- `compute_layout` writes the render scale (1, 1.5 or 2) and the
  640x480 target multiplied by it to +0x20C0 and +0x20A0/+0x20A4.
- Text, ASCII, screen-effect, texture-load and title code read them.

Names: the views become `window_state.present_sleep_profile`,
`window_state.scaled_width`/`scaled_height` and `window_state.scale`.
`saved_loading_flag` in PauseInf becomes `saved_present_sleep_profile`.

Layout: `offsetof(WindowState, scale) == 0x20c0` added.

Oracles: closure of `WindowState.hpp`, `PauseInf.hpp` and
`NativeScreenShakeChannels.hpp` plus the 21 edited sources. That is 105
objects, 439/439 units exact. Relink: member views 9 to 5. PI result
unchanged.

### Graphics render targets, flags and remaining views — 2026-12-15

Question: what are the last five `process_graphics` member views, and what
do the `GraphicsFlags` bits, the three surface resources and +0xB18 hold?

Observed:
- Views:
  - `source_texture_surface_5c4ee4` is +0x1A4.
  - `title_practice_effect` is +0x1C4.
  - `native_game_state_5c5858` is +0xB18.
  - `shared_text_animation_file` is +0xB40 (also separately defined in
    `LoadingInfRuntime.cpp`).
  - `native_renderer_async_mode_5c5888` is the `GraphicsFlags` word at
    +0xB48.
- `create_surface_targets` fills +0x1A4 from `GetBackBuffer`, and
  +0x19C/+0x1A0 from level 0 of textures 0 and 1 of the +0xB40 file. That
  file is text.anm, loaded by LoadingInf, which also binds the five surface
  sprites.
- The begin-frame, depth-clear and back-buffer passes select these three
  surfaces as render targets.
- TitleInf spawns a particle effect into +0x1C4 with the title transition
  animation; GameController start cancels it.
- +0xB18 is set to 1 by every scene case that creates a game controller
  afresh, and to 0 by scene 12, which recreates it with the current restart
  mode. 0x0049C000 returns it to the replay stage record (`new_game`), ECL
  variable -9927 and the loading delay. `loading_mode` was the same function
  under a second name.
- GraphicsFlags, from all absolute accesses (Ghidra xrefs) and `this`-relative
  source uses:
  - bit 0: set after `CreateDevice` with hardware vertex processing;
  - bit 1: set by `initialize_graphics_device`;
  - bit 2: A8R8G8B8 texture support;
  - bit 3: set when WinMain recreates the device and cleared after the next
    frame; PauseInf opens the pause menu on it;
  - bits 5-6: 1 on WM_CLOSE or scene release. The loaders stop on a nonzero
    value, and the graphics node requests scene 3 once worker 0 has
    finished;
  - bit 9: makes `request_scene` substitute scene 2. Only LoadingInf
    clears it; no writer of 1 is known;
  - bit 12: legacy joystick present.
  - Bits 4, 7, 8, 10, 11 and 13 have no user beyond the constructor.

Names:
- Members: `scene_target`, `overlay_target`, `back_buffer`,
  `title_transition_effect`, `new_game` and `text_anm`, with the
  `text_anm_file()` getter.
- Flags: `hardware_vertex_processing`, `device_initialized`,
  `argb_textures`, `device_recreated`, `shutdown_request`,
  `redirect_scene_requests` and `legacy_joystick_present`. The other bits
  keep their numbers.
- 0x0049C000 becomes `starting_new_game()`.

Layout: assertions for `back_buffer`, `title_transition_effect`, `new_game`,
`text_anm` and `flags`.

Oracles: closure of `Graphics.hpp` and `TextLine.hpp` plus edited sources:
177 objects and 658 units, all exact after one missing declaration was
fixed. The bit-field reads (`flags.shutdown_request != 0`) emit the same
shifts and masks as the word expressions. Relink: no member views remain
(22 at the first link), aliases 147. PI result unchanged; a headless run
reaches gameplay.

### Pooled float constants as literals — 2026-12-15

Question: are the extern `native_*` float and double constants (170 names)
named objects in the original, or compiler literals?

Observed: most of them resolve to MSVC literal-pool symbols
(`__real@40000000` and similar). Several unrelated names point at one
pooled constant: 0x0056C8D0 (2.0f) had six (`native_two`, `native_double`,
`native_font_size`, `native_screen_half_2`, `native_camera_half_divisor`,
`native_texture_nominal_scale`). Their names were address-based guesses,
not semantics. A literal compiles to a reference to the same pooled
constant, so the manifest relocation moves to the `__real@` symbol at the
same address.

Method: `.analysis/claude-literalize.py` replaced every constant in one
source file, moved that file's relocations and replayed the file's units. It
kept the file only when every unit stayed exact. A second pass split the
rejected files by bisection over their constants; it was stopped early to
save time, with 70 files still unprocessed.

Result: 108 source files now use literals; 19 definitions lost their
last user and were removed. Constants that stay named because the target
needs them:
- Call arguments where MSVC pushes a literal as an immediate but the
  original loads the value from memory (`native_one`, `native_two`,
  `native_pi` in the shape and ribbon dynamics). The original source used a
  named value there.
- `1.0 / 60.0`, which a literal pair constant-folds; the frame scheduler
  keeps its named operands.
- Every name used by a file whose bisection had not finished.

Oracles: each kept file replayed exact on its own (all edits were private to
the file). Relink: aliases 147 to 120; PI result unchanged; a headless run
plays to Game Over normally.

### Original class names — 2026-12-15

Question: what did ZUN call the classes the sources named descriptively?

Observed: [ORIGINAL_NAMES.md](ORIGINAL_NAMES.md) collects the target's own
names:
- 100 RTTI type descriptors, matched to source classes through the vtables
  of 83 classes;
- 158 debug-allocator labels of the form `src\game\card.cpp:641 CardInf`,
  which also give the original file layout;
- lambda scopes such as `CalcMain@StoneYellowMarisa2Inf`.

The user chose to adopt the original names.

Names: 55 classes were renamed. Examples: GameController → GameInf,
Animation → SprtInf, AnimationFile → SprtGroupInf, Vector3 → FVector,
TaskInfo → TaskInf, Card → CardInf, EclManager → SptInf, Dialogue → MsgInf,
FunctionChainController → FuncCtrlInf. The `th20::Enemy`, `EnemyController`
and `EffectInfo` aliases now use the global `EnemyInf`, `EnemyCtrlInf` and
`EffectInf` directly. The classes stay in namespace `th20`; RTTI shows them
at global scope, which is a later step.

Kept for later:
- merging `AnimationHandle` with the existing exact `SprtID` operators;
- folding the animation pool owner and its views into `SprtCtrlInf`;
- the method names from lambda scopes;
- file names.

Ledgers: `.analysis/claude-rename-classes.py` renamed decorated names in the
manifest and ledgers, covering scope prefixes, operator codes (`??D`),
back-references (`@1@`, `@12@`) and nested scopes. One lambda's content hash
changed with its translation unit and was updated.

Oracles: whole-graph replay, since `SprtInf` and `FVector` reach every
translation unit. All objects were rebuilt and all 3815 units compared exact.
Relink, PI result unchanged, and a headless run reaches gameplay.

### Original method names from lambda scopes — 2026-12-15

Observed: RTTI names lambdas by their enclosing method:
`CalcMain`, `CalcSub` and `OnStoneAttack` on StoneYellow{Reimu,Marisa}2Inf;
`Calc` on TrophyInf and NoticeInf; `JPrintf(const FVector&, string_view, ...)`
on AsciiInf; and `Start(int, char*, int, int)` on CardInf.

The same lambdas sit in our `update_main`, `update_passive`, `update_phase`,
`update`, `render_japanese_format` and `start_spell`, and the signatures
agree. The three Stone methods are virtuals of StoneBaseInf, so all
overrides take the base name.

Names: those methods now use the original names. ItemInf::update_main and
WeaponStoneInf::update_main keep theirs, since no evidence names them.

Oracles: 137 stale objects rebuilt; all 3815 units exact; PI unchanged.

### SprtID handle type — 2026-12-15

Question: are `AnimationHandle` and the separate `SprtID` struct one type?

Observed: their word assignment (0x004117A0) and word equality (0x00449430)
resolve to the same addresses. The allocation label `effect.cpp:430 SprtID`
allocates an array of the handle, and RTTI shows `getSprt(SprtID)` taking
it. SprtID's own handle-to-handle comparisons (0x00449400, 0x00449460) and
mask (0x004495A0) operate on the same four-byte value.

Result: one `SprtID` type, declared in AnimationHandle.hpp with all members.
SprtID.hpp now forwards to it, and the duplicate word assignment and
equality definitions in SprtID.cpp were removed.

Oracles: 697 stale objects rebuilt; all 3815 units exact; PI unchanged.

### SprtCtrlInf sprite manager — 2026-12-15

Question: are `AnimationPoolOwner`, `AnimationRendererStorage`,
`NativeAnimationResetHooks` and the eighteen pool views one object?

Observed: every view was reached by casting `current_animation_pool`, or by
casting `this` inside another pool method. The method names do not collide.
The allocation label `core\main.cpp:173 SprtCtrlInf` and the RTTI scope
`SprtCtrlInf::getSprt(SprtID)` name the owner. The capture view's
`pending[4]` overlay at +0x18 is the same storage as the constructor's ten-word
`records_18[4]`. The constructor marks each record free with -1 in the first
word; the window frame queues texture-to-texture copies there.

Result:
- One `class SprtCtrlInf` in SprtCtrlInf.hpp holds the layout and all 113
  methods, grouped as pool/handles, device-loss resets, files and
  textures, surface copies, text, quads, and detailed modes and shapes.
- `current_animation_pool` is a `SprtCtrlInf*`. The handle lookup
  takes its original name `getSprt`.
- The copy records became `SurfaceCaptureRequest capture_requests[4]`.
- Thirteen view headers were removed, along with every cast of
  `current_animation_pool` and of `this` to a view type.

Profile: EffectLineStone, EffectLineStone2 and EffectShortLine now need the
full class, whose `Worker` member uses `std::jthread`. Their units had
`/std:c++17`; with `/std:c++20` all 19 units stay exact, so the profile
follows the rest of the game.

Oracles: all stale objects rebuilt; all 3815 units exact; PI unchanged; a
headless run reaches gameplay. View-overlay uses fell from 582 to 364.

### SprtInf, SprtID and SprtGroupInf views — 2026-12-15

Question: which classes own the fourteen remaining animation views?

Observed:
- The receivers are animation pointers (`child`, `animation`,
  `handle.resolve()`, or `this` inside the SprtInf VM), handle values
  (`menu_animation`, `phase_animation`, `animations[0].handle`) and file
  pointers.
- The handle-refresh view's only data member was the SprtID itself at +0.
- `NativeVectorInterpolationConfigView` is `Interpolation<FVector>`.

Result:
- SprtInf, SprtID and SprtGroupInf now declare these methods directly.
- The vector interpolation setter is the template member
  `begin_with_tangents`, specialized for FVector.
- `SprtInf::configure_45d150` takes `&base.interpolation_8c` instead of a
  byte-offset cast.
- Six header shells were removed.

Oracles: all 3815 units exact after one back-reference name was taken from
the rebuilt object; PI unchanged.

### Card, front, replay, stage and glyph views; folded getters — 2026-12-15

Question: which classes receive the seventeen Card-named views, the glyph
canvas view, the bomb player and enemy views, and the window/matrix getter
views?

Observed:
- The card views are called on `card(0)`, `context->card()` or `this` inside
  CardInf.
- The address globals 0x005C06A4, 0x005C60FC and 0x005C069C are the named
  globals `current_front`, `current_replay_record` and
  `process_stage_resource`. The "card" HUD, play and UI views are therefore
  FrontInf, ReplayInf and BackGroundInf methods: header inline bodies
  emitted beside card.cpp code.
- The HUD animation view is SprtInf; the queue view is AsciiInf; the canvas
  view is the AflDIB allocated in the glyph text core.
- Ghidra shows the window draw getters return WindowState +0x20 (0x0041CAD0),
  +0x24 (0x0041CAF0), +0x18 (0x00424010) and +0x1C (0x00421810), that is
  offset_x, offset_y, playfield_width and playfield_height. The old view
  labels had y and height swapped, so ScreenDrawFlash202's rectangle is
  (offset_x, offset_y, offset_x+width, offset_y+height).
- The canvas width getter 0x00415800 applied to `process_graphics` reads
  +0x104, which is `presentation.Windowed`. It is the same address as
  `Graphics::windowed()`, so present_scheduled waits for vertical blank only
  in full screen.
- The matrix `data()` getter returns `this`.

Result:
- All these views are folded into their owners.
- WindowState gained `playfield_width_value()` and `playfield_height_value()`.
- Matrix4 gained `as_d3dx()` for the original call before each D3DX multiply.
- The four address globals were removed.
- Methods of global classes (ReplayInf, PlayerInf, EnemyCtrlInf) are now
  defined outside namespace th20.

Oracles: all 3815 units exact; PI unchanged; link aliases 120 to 109.

### Library code behind three views — 2026-12-15

Question: what are the sound command indexer, the spawn-stem comparison
views and the window host view?

Observed:
- `SoundInf::commands` is `std::array<SoundCommand, 32>`. The 23-byte
  indexer at 0x004260D0 computes `this + index*0x10C`, which is
  `std::array::operator[]` as /Ob0 emits it.
- The spawn-stem chain is MSVC's string equality. 0x00446DE0 forwards to
  0x0044B400, which calls `char_traits::length`, `_Myptr` and 0x00447200.
  That function checks the size, returns true for zero length, then
  compares via 0x0044BE00 (`memcmp`). The 14.44.35207 headers spell exactly
  this in `operator==`, `basic_string::_Equal`, `_Traits_equal` and
  `_Narrow_char_traits::compare`.
- The window host getter 0x0040C300 is `WindowState::window_handle`, called
  on `window_state`.

Result:
- The callers now write `commands[index]`, `stem != expected_stem` and
  `window_state.window_handle()`.
- The five units for these bodies are the STL instantiations emitted in the
  calling translation units (SoundInfEnqueue323, AnimationFileSpawn922).
- The hand-written stand-ins and their headers were removed.

Oracles: all 3815 units exact; link aliases 109 to 105; PI unchanged.

### Self-casts and the last small views — 2026-12-15

- 357 casts of `this` to the member function's own class were redundant, a
  leftover of the folded views. They now read `this->member`; `this->` stays
  where a local shares the member's name.
- `NativeDiagnosticFileAllocator::release_file_entry_447330` is a
  DiagnosticAllocator method.
- `NativeScreenInf` and `NativeFrameDeviceClockView` were aliases of
  ScreenInf and FPSInf; the sources use those names.
- `NativeScreenMemoryView` had no user and was removed.

The only overlay views left are `NativeGlyphQueueView` and the
`NativeWindowFrameClockView` header name. The glyph queue view is a thiscall
wrapper over the `std::pmr::list` at 0x005B66E0. Its 56-byte submit body
calls `std::_Unfancy`, which `list::push_back` does not, so the original
wrapper type is not yet identified.

Oracles: all 3815 units exact; PI unchanged.

### Address suffixes on descriptive names — 2026-12-15

Many recovered functions carried a descriptive name plus the original
address (`release_scene_task_4217c0`, `select_renderer_group_449e40`,
`progress_save_manager_5c6108`). The address stays recorded in the ledgers.
Where the base name was free across src and unique among suffixed names, the
suffix was dropped: 245 identifiers, applied in the sources and as whole
words in the manifest and ledgers (decorated names delimit identifiers, so
the rename is exact there).

Bases that collide are left for individual naming. Examples are the
`draw_shape_43xxxx` primitives, `restart_state_41db40..41dbc0` and generic
bases such as `update` or `draw`, along with the `native_*` pooled
constants.

Oracles: all objects rebuilt; all 3815 units exact; PI unchanged.

### Member, constant and protocol names, rounds 1-3 — 2026-12-15

Question: what does each offset-named member, address-named function and
pooled constant hold or do?

Proposals with a producer or consumer citation for every row are in
[semantic-name-proposals/](semantic-name-proposals) (`names-*.tsv` round 1,
`round2-*.tsv`, `round3-*.tsv`). Applied:
- about 1,400 member renames across the player, enemy/ECL, animation,
  laser/bullet, HUD, dialogue, system and text classes, including the bit
  views of `AnimationFlags`, `EnemyStateFlags`, `FrontFlags` and `CardFlags`
  (for example `state_bits.camera_fade_enabled`,
  `script_bits.rectangular_hitbox`, `fields.keep_stage_background`);
- the 291 Ghidra-style `local_XX` names in the ANM interpreter
  `SprtInf::update`;
- shape and cache methods (`draw_shape_43b960` is `draw_simple_fan`,
  `restart_state_41db40` is `invalidate_blend_mode_cache`), goto labels
  of the ANM interpreter, and the non-numeric `native_*` globals and strings;
- the 112 pooled float/double names (`native_two`, `native_pi_56e0f0`, ...)
  became 91 constants in `th20::constants`, declared once in
  `FloatConstants.hpp` with their original addresses. Names state the value
  (`constants::two`), or the role where one exists (`card_tick_seconds`).
  Names that shared one address merged, so link-time aliases went from 105
  to 85;
- raw `this + 0x...` accesses in `SprtCtrlInf`, `AflDIB`, the stage
  background and the FPS clock name their members.

Fields nothing reads are named for that (`unread_*`, `unused_*`) without an
offset. `PlayerShotData` gained the two option script tables at 0x88/0xA8
the option code read through byte offsets.

Pitfalls met and fixed: a renamed member shadowed by a local or parameter
of the new name (laser curve paths, hit records, AflDIB, ribbon trail), a
renamed base member hidden by a derived member of the same name (green
stones), a bit-field alias turned into a plain byte (`scale_mode : 8` keeps
its bit-field), and integer copies of float members that must stay integer
copies (`reinterpret_cast<std::uint32_t&>(viewport_origin_x)`).
`scripts/semantic/check_shadowing.py` lists candidate shadowing sites.

Oracles: all objects rebuilt; all 3,815 units exact; game links and runs to
player select; PI unchanged (the documented `native_quad_vertices` static
colors).

### Overlay views, library identities and Native types — 2026-12-15

Question: which real owner, library function or record does each remaining
overlay view, address-named adapter and `Native*` type stand for?

- Views folded into their owners: particle accessors, the five stage-clear
  and two enemy-reader views, the Reimu bomb views, the surface getters and
  the fade helper (`SprtInf`, `SprtGroupInf`, `PlayerRecord`, `GameInf`,
  `EnemyCtrlInf`, `Motion`, `HitInf`), the viewport/clip methods (the empty
  `NativeGraphicsModeAction` base of `Graphics`), the texture creators
  (`SprtCtrlInf`), and the random pulse (`GameRandom::random_byte`).
  Several were duplicates of existing functions at the same address:
  `mesh_x/mesh_y` are `WindowState::offset_x_value/offset_y_value`,
  `select_card_table` is `PlayerTable::restore_stage`, the damage-handle
  setter is `DamageHandle::set_position`.
- Library and compiler identities: the 35-byte tangent adapter is UCRT
  `tanf`, the snapshot formatter is `sprintf_s`, the strided construction
  loop is the compiler's vector constructor iterator (`??_H`, emitted for a
  real `ColoredVertex vertices[4]`), and `NativePointerArray::slot` is the
  ICF-folded `std::array<T*,N>::operator[]` (0x00414580). The FrontInf
  constructor's `{nullptr}` aggregate initialization reproduces the
  first-element store plus zero fill.
- Records typed: `FloatRect` for screen rectangles, `TextRect`/`TextExtent`
  for glyph text, the player shot header's option script and option offset
  tables, the replay stage spell times, card flag bits (`info_at_bottom`,
  `keep_stage_background`) and the stage background spell table base.
- 22 `Native*` record types got plain names (`AnmGroupHeader`,
  `RibbonSegment`, `GlyphRenderJob`, `HandleGeneration`, ...).
- Three diagnostic source variants that duplicated linked bodies
  (`StageResourceObjectDraw.for.cpp`, two `*Cxx14.cpp`) were removed.

Kept on purpose: `GlyphTaskListAccess::push_back` (0x004162F0) is the
original STL's `list::push_back(T&&)`, which calls `std::move` as a function;
this compiler's STL treats `std::move` as an intrinsic and emits a 33-byte
body, so the 56-byte original is written out. The card spell background
entry keeps its byte-offset form (`CARD_SCRIPT_ENTRY`): natural indexing
emits 22 more bytes.

Oracles: all objects rebuilt; all 3,815 units exact; game links and runs;
PI unchanged; link-time aliases 85 to 78.

### Comments, file names and link-time aliases — 2026-12-15

- Comments in 527 sources were rewritten to describe the code: byte and
  instruction counts, relocation and matching-status notes, ledger IDs and
  defensive sentences went; behaviour, units, unknowns, one address per
  declaration and the reasons for unusual expression forms stayed.
  `check_comment_only.py` confirmed that no code token changed.
- 279 sources and headers were renamed: no `Native` prefixes, byte-size or
  `Boss` suffixes (`AnimationUpdate39470.cpp` is `AnimationUpdate.cpp`,
  `NativeGlyphCanvasStorage.hpp` is `AflDIB.hpp`). Decimal protocol numbers
  stay (`AnimationDrawStripMode11.cpp`, `BulletCommand11.cpp`). Nine headers
  that no longer declared anything were removed.
- Names that were one object under two spellings merged: `process_front` is
  `current_front`, `process_bullet_visual_random` is `progress_random`,
  `next_text_outline_scale` is `next_glyph_outline_scale`, the two
  DirectInput error strings are one, and the role-named popup and front
  constants use the shared `constants::` storage
  (`negative_half_playfield_width`). `stage_background_path`,
  `ecl_resource_path` and `build_front_message_path` were one function:
  `resource_path` in `GameResourceIo.hpp`.
- Functions the source declared but never defined are now defined
  (`sound_log`, `PlayerInf::state_value`, `PlayerOption::previous_position_ref`,
  `HandleGeneration::slot_matches`); the link folds identical code as the
  original's did. `EclScriptInterpolation` no longer hides its
  `Interpolation<float>` base methods, and the replay component states are
  read through `ReplayInf::info()`.
- Five historical verifier scripts and four host test sources that named
  deleted sources were removed.

Oracles: all objects rebuilt; all 3,815 units exact; game links and runs;
PI unchanged; link-time aliases 78 to 57; the debt report is zero in every
source category. The Lunatic all-clear replay gives the original's state
sequence (153,333 runs; 7 load-wait runs differ in length, as between two runs
of the original).

### Numbered bits and flag methods — 2026-12-15

The last placeholders were numbered bit-fields and methods that named a flag
by its bit (`SessionFlags::bit4`, `DialogueFlags::flag_1`,
`Session::set_flag3`, `SprtID::set_flag_4b4_recursively`,
`set_animation_flag_byte_01_one`). Proposals with their evidence are in
[round4-bits.tsv](semantic-name-proposals/round4-bits.tsv); examples:
`Session::mark_high_score_beaten`, `continuing`, `demo_playing`,
`GameInf::stage_clearing`, `DamageRegionFlags::bomb_damage`,
`marks_enemy`, `SprtID::suspend_recursively`/`resume_recursively`,
`enable_drawing_recursively`, `SprtGroupInf::spawn_front`,
`set_animation_blend_additive`, and the text `outline_disabled` parameter.
Bits nothing reads are `unused_*`. Six source files that carried bit numbers
in their names were renamed to match.

Oracles: all 3,815 units exact (closure rebuilt); game links and runs; PI
unchanged.

### Long-offset members and the last link-time aliases — 2026-12-15

TH08's own debt scanner, run over this repository's `src/`, found 45
`field_`/`timer_` names with five- or six-digit offsets that this
repository's report missed (its pattern stopped at four hex digits; fixed).
They are named now ([round5-long-offsets.tsv](semantic-name-proposals/round5-long-offsets.tsv)):
the shot controller's `main_shot_timer`, `secondary_shot_timer`,
`startup_timer`, `pattern_timer`, `last_shot_identifier`,
`active_shot_count`, `shot_data`, `spread`; the score manager's
`continue_flag_count`/`continue_flag_stack`; the ASCII manager's `spacing`
and `frame_count`.

Link-time aliases went from 57 to 0:
- 25 named constants that share an address with a compiler literal in the
  original are defined in `FloatConstants.cpp`; the six that had role names
  but several unrelated users (`front_hide_y` is also the green stone
  scale) are value names (`constants::one_hundred_sixty`). The PI check
  records them as duplicated read-only constants, as it does for compiler
  literals.
- The mode 4/5 quad preparation and the two corner setups were the same
  functions as the mode 6/7 preparation and the corner projections; the
  callers use those.
- `build-game.py` counted only external symbols as defined, so TU-local
  definitions (anonymous-namespace classes, lambdas, their `std::forward`
  instantiations) were given aliases that bound nothing; it now counts both.
- `GlyphTaskListAccess::push_back` calls `std::list::_Emplace` directly.

Oracles: all objects rebuilt; all 3,815 units exact; both debt scanners at
zero in every category; game links with no alias; PI unchanged; the
Lunatic all-clear replay gives the original's state sequence (153,333 runs;
8 load-wait runs differ in length).

### Protocol domains and the unread-name check — 2026-12-15

Question: which numeric values do the game's scripts and services
interpret, and does every `unread_*`/`unused_*` name hold?

Observed: every switch in `src/` with numeric case labels, every literal
sound-effect and scene id at its call, every opcode or display-mode
comparison, the state transitions written outside the switches, and the
fields named `*state`, `*mode`, `*phase`, `*kind` that hold numbers. Nine
read-only agent reviews named each value from its handler; the tables are
`docs/semantic-name-proposals/protocol-*.tsv` (one row per value, with the
handler as evidence).

Names: 1,428 values in 118 domains, among them `ecl_opcode` (300 opcodes;
the core VM handles 0–97 and passes the rest to `EnemyState::execute_opcode`),
`ecl_variable` (115), `anm_opcode` (163), `anm_variable` (36),
`anm_draw_mode` (49), `easing_mode`, `anm_blend_mode`, `std_opcode`,
`std_camera_motion`, `msg_opcode`, `ending_opcode`, `scene`, `sound_effect`
(42, mapped to their `.wav` files), `display_mode`, `bullet_command` (shared
by bullets and the three laser interpreters), `bullet_aim_mode`, item, laser,
stone and player states, fonts, and the menu states and entries of the title,
pause, option, key-config, help and notice screens. Later domains cover
item, shot, option and sweep states, sprite update, scale, filter,
placement and retirement modes, hit shapes, replay and practice modes,
stage-number markers (`stage_number::extra`), loading and startup-dialog
states, and sound fades. Dispatchers name their labels; in the function
around a switch on a plain variable, the values written to and compared
with it and its `set_X`/`change_X` calls are named too; `setters*.tsv` lists
the transitions made from other classes and the value fields named
everywhere (`.animation_mode`, `.color_mode`, `session.mode()`). Seven
switches stay numeric because their values are indices or random picks
(`keep-*.tsv`). The `ascii_font` sheets drawn with point sampling were first
named `*_filtered`; filter mode 1 is D3DTEXF_POINT, so they are
`*_point_sampled`. Values no
code sets are recorded as such (`scene::never_requested_scene`,
`player_state::clearing_lasers`); ANM 10030–10032 and ECL -9965/-9964 repeat
other ids and carry an `_alt` name.

The unread-name check (`scripts/semantic/check_unread_names.py`) found four
names contradicted by a read: the player's `unused_countdown` is decremented
and tested (`never_started_countdown`: it is zeroed and never set), the
`unread_handle` and the bomb's `unused_animation` are retired
(`never_spawned_handle`, `never_spawned_animation`), and the configuration's
`unused_three_way_option` is validated on load (`reserved_option`). Two
protocol names were corrected the same way (`ecl_variable::constant_zero`,
`scene::never_requested_scene`). After the fixes no `unread_*`/`unused_*`
name is read.

Naming the replay modes showed two accessors named after a guess:
`GameInf::restart()` returns the replay mode that `create_game_controller`
stores and `create_replay` receives (`!replay_mode_value()` is a live game),
so it is `replay_mode_value()` over the member `replay_mode`; and
`ReplayInf::is_paused()` tests for playback, so it is `is_playing_back()`.

Layout: no change. One header with every domain made the dispatcher
translation units large enough that MSVC ordered the string literals of
`StageClear.cpp` differently: the `fronttr.anm` literal gained alignment
padding the original packs, and `stage_clear_initialize` failed its literal
check. The domains now live in seven subsystem headers and each source
includes only the ones it names; the unit is exact again.

Guards: `scripts/final-check.py` now runs the debt report with `--fail`,
`apply_protocols.py --check` (headers and includes current, no numeric label
in a planned switch or its state variable, no unclassified numeric switch)
and the unread-name check.

Oracles: all objects rebuilt; all 3,815 units exact; PI unchanged (the five
baseline initialized-data differences); game links with no view or alias;
tracking valid; TH08's scanner and this repository's report are zero; the
smoke run reaches Player Select. The Lunatic all-clear replay was run on the
link after the dispatcher batch and again on the final link (SHA-256
`a9021e39...1331`): both give the original's state sequence (153,333 runs;
9 load-wait runs differ in length). The later edits changed only names, but
the relinked executable's bytes differed, so the earlier result was not
carried over.

### Numbered file, function and type names — 2026-12-16

Question: which digits left in file, function and type names are protocol
values or offsets that now have names?

Observed: 58 source files and about 40 functions carried digits. The digits
in `Vector2`, `Matrix4`, `Color3`, `Win32*`, `D3D`, `Cp932` and
`Identifier32` are part of the meaning. `Stone*Reimu2`/`Marisa2`,
`EffectLineStone2` and `EffectShortLine3` are ZUN's names (RTTI and the
allocation labels `weapon<colour>2`, `efflinestone2.cpp`,
`effshortline3.cpp`). The rest named a value that now has a name: bullet
command slots (`command_slot`), ANM draw modes (`anm_draw_mode`), laser kinds
(`laser_kind`), item types, an ANM interrupt label or a member offset.

Names ([round6-numbered-names.tsv](semantic-name-proposals/round6-numbered-names.tsv)):
`Bullet::advance_command0..11` are named by their slot
(`advance_initial_speed_transition`, `advance_repeated_speed_angle`,
`advance_homing_velocity`, `advance_edge_lifetime`, ...); the draw-mode
methods by their mode (`draw_snapped_quad`, `draw_billboard`,
`draw_billboard_fog`, `prepare_billboard`, `draw_rotated_3d_quad_fog`,
`draw_world_matrix_quad`, `draw_screen_strip`, `draw_screen_fan`);
`LaserType0..3Parameters` are `Line`, `Infinite`, `Curve` and
`BeamLaserParameters`; the item rewards are `item_award_power`,
`item_award_point`, `item_award_big_power`; the interrupt helpers say they
send a label (`interrupt_sprite_label2`). Source files follow
(`BulletRepeatedSpeedAngle.cpp`, `AnimationDrawBillboardFog.cpp`,
`CurveLaserParametersCopy.cpp`, `BulletTimeScale.cpp` for the former
`BulletTimer4D8.cpp`). `AnimationPolygonWidths8.cpp` was empty after its two
constants moved into `FloatConstants.cpp`; it and its verifier are removed.

Docs: 282 links in the evidence notes that still named sources renamed in
this phase now point at the current files (the old-to-new map comes from
Git's rename records); links to sources that were merged or deleted stay as
written in their dated notes.

Oracles: all objects rebuilt; all 3,815 units exact; PI unchanged; game
links 1,005 objects with no view or alias; both debt scanners zero;
tracking valid; the smoke run reaches Player Select; the Lunatic all-clear
replay gives the original's state sequence (153,333 runs; 8 load-wait runs
differ in length).

### Flag bits, priorities and file slots — 2026-12-16

Question: what did the structural scanners miss? TH08's playbook names flags,
selector bits, scheduler priorities and resource slots as protocol work the
scans do not see.

Observed: about 700 raw masks on flag words (`state_word |= 0x10u`,
`(bits >> 10) & 1u`, `game_flags.bits &= ~(1u << 26)`), several bit-field
views whose used bits sat inside filler groups (`low:3`, `middle:6`,
`upper:16`), 134 function-chain priorities passed as numbers, the ANM file
slots, about 150 input masks passed to the `*_INPUT` macros and query
methods, and 273 tests of the ANM instruction's variable-operand bits. Four
read-only agent reviews named each bit from its setters and readers.

Names: 246 bits in 43 flag domains (`flags-*.tsv`), each a mask and a `_bit`
position: `anm_state_flag`, `enemy_state_flag` (`boss`, `damaged_this_frame`,
`marked_for_release`, ...), `enemy_script_flag`, `bullet_flag`,
`bullet_command_flag` (one bit per bullet command opcode, also for lasers),
`laser_flag`, `player_flag`, `game_flag` (`stage_clearing`,
`stage_in_progress`, ...), `spell_flag`, `session_flag`, `front_flag`,
`input_button` (with `confirm`, `cancel`, `any_menu_button` and
`system_buttons` combinations), `boundary_edge`, `timer_flag`,
`motion_flag`, `shot_anchor`, `texture_record_flag`, and
`anm_variable_operand::first..tenth`. Value domains `update_priority`,
`draw_priority` and `anm_file_slot` name the priorities and slots. Bits no
source sets say so in their evidence; the operand bit that sets the unread
script flag is `enemy_script_flag::sets_unread_script_flag`.

Layout: the filler groups of the sprite, enemy, bullet, laser, game,
spell-card, session and HUD flag views are split into the named bits with
anonymous padding (`std::uint32_t : 25;`); unreferenced filler fields
elsewhere are anonymous padding too, and the duplicate partial views of the
session and ANM script byte merged into one. `AnimationWord04Bits` and
`AnimationFlagByte02/09/0B` are `AnimationStateBits`,
`AnimationVisibilityBits`, `AnimationScriptBits` and
`AnimationPlacementBits`. The debt report gained `placeholder-bits` and
`offset-type`, and `apply_protocols.py --check` covers flag targets and call
arguments.

Direct3D and Win32 constants: 141 `SetRenderState`, `SetSamplerState`,
`SetTextureStageState` and `D3D_SET_*` calls passed states as
`static_cast<D3DRENDERSTATETYPE>(0x13)` and values as numbers, and 29
`SetFVF` calls passed vertex formats as hex. `scripts/semantic/name_d3d_states.py`
reads the pinned SDK's d3d9types.h and writes the SDK names
(`D3DRS_SRCBLEND, D3DBLEND_SRCALPHA`, `D3DTSS_COLOROP, D3DTOP_MODULATE`,
`D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1`). The key-config table lists
`VK_*` virtual keys instead of hex. The screen effect's four parameters are
documented per mode; they stay neutral because their roles change with the
effect (in the envelope, `param1` is a strength, not a duration). Stale
comments that still described offset-style names were corrected.

Oracles: all objects rebuilt; all 3,815 units exact; PI unchanged; game
links 1,005 objects with no view or alias; every guard and TH08's scanner
at zero; tracking valid; the smoke run reaches Player Select; the Lunatic
all-clear replay gives the original's state sequence (153,333 runs; 9
load-wait runs differ in length).

### Audit against TH08's closures — 2026-12-16

Question: does the semantic pass meet TH08's six closures when the source is
read by hand rather than only scanned?

Observed: the guards were at zero, but the debt report only recognised
offsets with two or more hex digits after a storage word. It missed members
told apart by a single index whose users name them (`slot0..7`,
`animation_0..2`, `surface_sprite_0..4`, `worker_0/1`), an offset suffix
after a two-word stem (`resource_token_b5c`) and a pure-hex suffix
(`unread_ac`). Value-named float constants were used 744 times, the most
common being `four_hundred_forty_eight` for the playfield height. Callbacks
of the function chain returned bare `chain_action` numbers. File magic,
LCID, SPI and font-weight values were numbers. 124 comments described fields
by byte offset. The documentation folder held 1,255 pages, mostly
matching-era notes, with no engine guide and a source map that still
described frontiers.

Names: `InputBindingSlots` holds `shot, bomb, focus, pause, up, down, left,
right` (InputDeviceFrame.cpp reads each into its `input_button`); keyboard
defaults are `'Z'`, `'X'`, `VK_SHIFT`, `VK_ESCAPE` and the arrows. Laser
sprites are `body_animation`, `origin_animation` (drawn at the emitter while
`start_offset` is zero) and `endpoint_animation`. `Graphics` surface sprites
are named for the pass that draws them (`scene_`, `overlay_`,
`front_surface_sprite`, `game_frame_sprite`, `menu_frame_sprite`); its
threads are `sub_thread` (`StartSubThread` loaders) and `snapshot_thread`.
`ScreenInf`'s parameters are unions of their per-mode roles (`duration` or
`envelope_strength`; `color`, `flash_count`, `shake_start_amplitude` or
`envelope_rise`; `flash_color`, `shake_end_amplitude` or `envelope_hold`;
`envelope_fall`). `Context` members are `bullets`, `spell_card` and
`weapon_stones`. Float constants whose uses all share one meaning are
`playfield_width/height`, `negative_playfield_width/height`,
`half_playfield_height`, `screen_width/height` and `unset_value`,
`unset_value_limit`, `unset_origin_limit` for the -999 marker; generic
values (`two`, `sixteen`, `pi`) keep value names. File tags are
`four_cc(...)` constants (`archive_magic` THA1, `anim_include_magic`,
`ecl_include_magic`, `ecl_file_magic` SCPT, `replay_file_magic` t20r,
`replay_user_block_magic`, `progress_file_magic` TH02,
`progress_profile_magic` CR, `progress_metadata_magic` ST).

Protocol: `set_blend_mode`, `set_display_mode` and `screen_effect_default`
arguments use `anm_blend_mode`, `display_mode` and `screen_effect`. A walk
from every `register_update`/`register_draw` call through the callbacks and
the task methods whose result they return named 156 returns as
`chain_action` (`break_chain` while paused, `restart_chain` for replay and
ending fast-forward, `shutdown` when a screen effect ends, `exit_game` from
the graphics update). Before-insert and shutdown callbacks are excluded:
their results are not chain actions. ANM interrupt numbers, renderer groups,
ANM layers and bullet sprite-type ranges stay numeric; the reasons are in
[SEMANTIC_INDEX.md](SEMANTIC_INDEX.md#values-that-stay-numeric).

Representation: two raw byte views had escaped the `raw-offset` rule, which
only knew hex offsets on a byte pointer. `GameInf::load` waited on
`reinterpret_cast<const std::uint8_t(*)[0x28]>(pool)[0] + 0x18`, which is
`capture_requests[0].file_index`, and the graze feedback wrote the alpha byte
through `reinterpret_cast<std::uint8_t*>(&color.value) + 3`, which is
`color.channels.alpha`. Both now use the members and stay exact. The
remaining byte arithmetic reads instruction streams and file formats (ECL
and MSG arguments, the save checksum, RIFF chunks) and stays byte-oriented.

Comments: 119 of the 124 comments that described a field by byte offset now
name the member (`// Sets movement_scale (0x00479080).`); the other five are
Direct3D or virtual-table slots and a size sum. Stale remarks about offset
labels, provisional names and unknown layouts were corrected, and the
comment-only check confirmed that the 92 edited files changed no code.

Guards: the debt report gained `numbered-member`, catches offset suffixes
after any stem and recognises the two byte-view forms above;
`scripts/semantic/check_chain_returns.py` fails on a numeric function-chain
result. Each new rule was checked against a planted regression.

Documentation: [PROJECT_GUIDE.md](PROJECT_GUIDE.md) explains the frame, the
function chain, scenes, scripts, gameplay and replays.
[ORIGINAL_SOURCE_FILES.md](ORIGINAL_SOURCE_FILES.md) maps the 156
allocation labels to 78 original files: each file's functions form one
contiguous block, and the blocks are in path order (`core/`, `effect/`,
`game/`, `pack/`, `script/`, alphabetical inside), so the labels bound the
original file of every function between them.
`scripts/semantic/original_source_files.py` regenerates the table.
[SOURCE_MAP.md](SOURCE_MAP.md) translates file prefixes to classes and
original files; [README.md](README.md) indexes the remaining pages. The
1,229 matching-era notes moved to [evidence/](evidence/) with every link and
ledger citation rewritten; ROADMAP.md, which described the matching phase,
is removed.

Oracles: two full rebuilds (`b76a09e5`, `9071350f`), all 3,815 units exact
each time (nine shot-allocator units whose objects have no receipt were
cold-built separately); PI unchanged (five baseline initialized-data
differences); the link has no view or alias; every guard and TH08's scanner
at zero; tracking and the reference review valid. The Lunatic all-clear
replay on the final build gives the original's state sequence (153,333
runs); the ten runs that differ in length are stage-start load waits with the
player held at its spawn point.
