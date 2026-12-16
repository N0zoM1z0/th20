# StageResource Background VM — 8,572-byte source frontier

## Native boundary and owner

The native VM entry is `0x004751B0`, with function extent `0x004751B0..0x0047732B` (8,572 bytes). Ghidra reports 8,557 instruction addresses within that extent; the remaining 15 bytes are retained as part of the native function range and are not separately attributed here. The original caller is the Background update path at `0x00472100`, which supplies the `0x3310`-byte ScriptState subobject at Background owner `+0x10`.

The production view is `StageBackgroundScriptState` (an alias over the established `StageBackgroundFogOwner` layout) and the enclosing neutral `StageResourceOwner`. The original C++ class spellings remain unproven. The recovered owner layout is `0x336C` bytes; ScriptState is `0x3310` bytes. The instruction stream pointer is owner `+0x3330`; the primitive animation pointer and file header are `+0x3320` and `+0x3324`. `StageResourceFileHeader` is now a complete `0x90`-byte header view with signed `animation_count` at `+0x02`.

Each instruction begins with signed time at `+0x00`, opcode at `+0x04`, signed byte size at `+0x06`, and arguments at `+0x08`. The VM advances the cursor by the signed instruction size, preserving the original variable-length stream protocol.

## Restored boss behavior

`src/StageResourceScript.cpp` restores the main interpreter and camera update behavior as natural C++:

- Timer gating, instruction cursor updates, jumps, and variable-size instruction advancement.
- Camera position, direction, up-vector, FOV and fog interpolation.
- Camera motion modes, including their individual timer periods, wrap behavior and vector updates.
- Background clear color, animation script selection, stop/clear operations, mesh-reset dispatch, animation interruption, and primary rotation-flag dispatch.
- ECL interpolation easing uses explicit scalar SSE rounding after each operation. Reusing the generic `Easing.cpp` evaluation path produced native mismatches; the Background/ECL evaluation order is retained locally.
- Interpolation completion returns the selected endpoint and clamps Timer/duration without overwriting the interpolation object's stored `current` field. This endpoint detail was found by original-CPU differential testing.

The source entry now uses the native one-receiver `__fastcall` ABI. Its clock comes from `timer_clock_sources[0]`, the pointer at `0x005AEFE0`; the CPU test sets the corresponding production and original-image clock pointers to the same rate value.

## Adjacent owner leaves and origin boundary

Three neighboring game-owned helpers are kept as separate C++ source boundaries:

- `0x00477480`, 160 bytes: iterates `file->animation_count` primitive animations and then the eight inline ScriptState animations, forwarding each event to the already exact `0x00477450` bridge. `StageResourceOwner::interrupt_animations` now strictly replays the entire 160-byte body and both original E8 destinations (relocations at `+0x4D` and `+0x93`).
- `0x00477790`, 45 bytes: updates only bit 4 of the primary owner `state_flags` word at `+0x3344`. The owner now exposes both the complete `std::uint32_t state_flags` view and a layout-preserving one-bit `primary_rotation` field at bit 4. `StageResourceOwner::set_primary_rotation_flag` assigns the input directly to that bitfield; the locked MSVC 19.44 compiler naturally emits the original mask/shift, clear-bit, OR and store sequence. Canonical unit `stage_resource_primary_rotation_flag` strictly replays 45/45 bytes with no relocations. The shared-header change was followed by a targeted 9/9 exact-unit replay (six cold objects) across all configured StageResource header dependents, plus nine additional dependent translation-unit compile smoke tests.
- `0x004776C0`, 130 bytes: the existing exact fog-interpolation setter in `StageResourceFog.cpp`.

The primary owner pointer at `0x005C069C` is now represented as `process_stage_resource`. The Card UI dirty-bit view at the same address is a partial view of the same owner word at `+0x3344`: the UI path uses bit 0, while Background opcode 22 uses bit 4. This is an aliasing owner boundary, not two independent global objects.

These VM and owner helpers are classified as game-authored behavior rather than CRT, SDK, or compiler-generated code. The descriptive source class names remain reconstruction names, not claims about original RTTI or PDB spelling.

## Verification and remaining boundary

Run the focused original-CPU comparison with:

```text
scripts/repo-python scripts/run-stage-resource-vm-cpu.py
```

The current result is **47,942 checks, 0 failures**, comparing the complete `0x3310`-byte ScriptState, two external primitive Animation records, the shared ViewIndex owner and clear-color/rotation globals against the locked original PE. The test now constructs the actual `StageResourceOwner` and passes its real `script_state` subobject to the original `0x004751B0` routine; the owner pointer and nested animation array are no longer detached test allocations.

The same focused runner now also compares the surrounding parent update, the two-slot mesh deformation boss and the separate object/primitive updater. Their source reconstruction, origin boundary, exact test coverage and deliberate RenderMesh-initialization suppression are documented in `docs/evidence/STAGE_BACKGROUND_UPDATE_RECONSTRUCTION.md`.

The opcode 17 comparison sets both native mesh pointers to null and patches the original allocation threshold so RenderMesh creation is suppressed. It still exercises the original null-release path, both mesh state resets, Timer reset calls and shared `NativeViewIndexOwner::view_index_6c4` writes. It does not claim RenderMesh allocation or destruction equivalence. Opcode 19 now compares the original event writes across the primitive animation array and all eight embedded animations. Each Animation is prepared with the original `Animation::update` early-return bit, isolating the event bridge and owner traversal without claiming equivalence of the nontrivial 39KB Animation VM. Positive ANM rebind, non-null mesh destruction/recreation, nontrivial Animation::update paths, whole Background lifecycle, resource loading, draw integration and exact object-byte replay of the 8,572-byte boss remain open. This is semantic CPU-oracle evidence, not byte-exactness evidence. The extracted camera/interpolation helpers are source decompositions; no separate native function boundary is claimed for them.

## Direct native owner reconstruction (current source)

The interpreter now calls the established Timer, Vector3/Float/Fog
interpolation, animation and allocator owners directly, and keeps the
camera-motion switch in the interpreter. Its native integer return and
instruction/mesh parameter views replace the previous adapter-based
source decomposition. The 17 camera-motion constants and both allocation
labels were independently compared to the original image. The earlier CPU
results above apply to the prior source decomposition, not this revision.

The scoped ordinary COFF candidate contains 8,508 body bytes plus 144
switch-table bytes (native 8,572 plus 144), with the original 0x2FC frame.
All 191 direct call sites have the original ordered relocation roles,
independently identified from their maintained callees; the switch tables
have 23 and 13 relocation entries. Remaining body/register/evaluation
ordering and table target correspondence need further replay work. No
full-function exact match is claimed. All 43 already-matched units in the
16 affected header consumers replay; the current CPU fixtures and full
link have not been validated. The typed instruction stride helper folds
with the independently matched 0x00471160 head, adding no physical credit.

## Complete ordinary COFF match

Implicit list construction of the Vector3 arguments (rather than explicit
temporary construction) restores the original left-to-right address
calculation, subsequent right-to-left argument staging and temporary address
passed to the interpolation setter. Explicit no-op opcodes 15 and 16 account
for the original two redundant dispatch branches. The maintained C++20
source now matches 8,572/8,572 body bytes and 8,716/8,716 complete bytes,
including both contiguous switch tables. Strict replay covers 191 REL32
and 157 DIR32 fields, of which 38 are same-section table pointers or entries.
All external anchors come from the independently bound native owner graph,
the previously verified 17 camera globals and the original two allocation
labels. The 11-byte instruction advance folds with the existing primitive
stride. No special compiler profiles, assembly or padding were added.
Evidence: .analysis/gptweb-stage-vm-next/. This supersedes the previous
8,508-byte nonexact candidate. Full linked runtime execution remains open.
