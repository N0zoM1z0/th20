# StageResource object-layer draw checkpoint

This records the previous local focus at 0x00474880. Its codegen work is closed
in the local exact ledger. See [current handoff](../RE_HANDOFF.md) and
[open work](../RE_OPEN_BOSS_BACKLOG.md) for the next reconstruction tasks.
The earlier focus gate required a Factory accepted receipt; such a receipt
has not been obtained because the last confirmed Factory replay-worker
configuration did not include TH20. This document does not change Factory's
acceptance rules or claim external acceptance.

## Maintained source and evidence

- `StageResourceOwner::draw_objects_for_layer`, source
  `src/StageResourceObjectDraw.cpp`: complete 1,119-byte local exact unit
  `stage_resource_object_draw_layer`, 48 independently anchored relocations.
- `advance_stage_record<StageResourcePrimitiveHeader>`, source
  `src/StageResourceCursor.hpp`: complete 11-byte body at 0x00471160. The const
  instruction specialization emits the same native body.
- Typed instance visibility, signed layer and primitive tag, parameter block,
  rebased object-table entry, packed overlay, script scalars, per-word
  instruction operands and render counters are in `src/StageResource.hpp`.
  The primitive type-0 payload has the observed 0x1C extent; unknown variable
  records retain the common header. Integer address-space advancement preserves
  the native signed byte step. These source models preserve observed native
  offsets without claiming exact original C++ spelling.
- The SDK D3DXMatrixIdentity contribution is provided by its actual header.
  The draw path retains the observed write-only DepthWriteState local and the
  natural shared goto edge. Prior reference/for/continue variants did not
  match the complete native body.

The focused CPU oracle last completed 48,070 checks, including 128 instruction
selector cases, with zero failures. Scope includes the tested stage VM,
record construction and selector, culling and draw behavior; it is not a
whole GPU/ANM integration test. See `scripts/run-stage-resource-vm-cpu.py`
and the [background VM evidence](STAGE_BACKGROUND_UPDATE_RECONSTRUCTION.md).

The early background pass at 0x00472D10 is now exact as well. MSVC /Od emits
a NOP after a discarded call that ends a block; the native fog clear has none
because its HRESULT feeds an empty `FAILED(...)` condition (the same pattern
as the Timer predicates in PLAYER_MAIN3111_STRICT_EXACT.md). Moving the
rectangles into branch scopes, same-line `else`, profile changes and
`__forceinline` helpers (not inlined under /Ob0) all kept the NOP. Avoid repeating already
validated object-layer refactors as new physical coverage.

For a fresh targeted replay:

    scripts/repo-python scripts/replay-exact-units.py --source src/StageResourceObjectDraw.cpp

Historical detailed source experiments remain in Git at the native baseline
`36c45d77` and in the focused evidence notes.
