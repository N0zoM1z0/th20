# LaserController creation and frame entry points

The complete Controller allocation, initialization, creation wrapper and two
frame callbacks reproduce their five native entries in fresh pinned canonical
builds. They add 530 authored bytes. A separate 26-byte Game draw predicate
also matches, with origin still under review.

| Entry | Address | Bytes | Heads | Relocations |
| --- | --- | ---: | ---: | ---: |
| Typed Controller allocation | `0x004C80E0` | 67 | 22 | 3 |
| Controller initialization | `0x004D3CA0` | 186 | 59 | 15 |
| Controller creation wrapper | `0x004D7E40` | 92 | 32 | 6 |
| Update callback | `0x004D5B10` | 150 | 43 | 13 |
| Draw callback | `0x004D5BB0` | 35 | 12 | 3 |
| Game draw predicate | `0x00485AE0` | 26 | 11 | 0 |

## Allocation, initialization and cleanup

The neighboring 67-byte allocator creates the real 88-byte LaserController;
it is distinct from the unresolved 60-byte RuntimeState allocation. The shared
DiagnosticAllocator template emits the native null branch, 31-byte compiler
preclear and existing 179-byte user-provided Controller constructor. This
constructor does not require a second whole-object value-initialization clear.

Initialization finds or loads file slot 7 as `bullet.anm`. Failure appends the
original message and returns -1 before registering callbacks or publishing
the Controller. Success registers disabled update/draw nodes at priorities
37/39, publishes the pointer to the selected Session Context, selects that
same context on the Controller, resets its active list and returns zero.
The existing Renderer lookup/preload views now have one shared declaration.

The wrapper preserves `laser.cpp:163 LaserInf`, rejects allocation failure,
and returns the Controller only after successful initialization. Its original
failure path conditionally releases the Controller, clears the local pointer
and returns null. The native unreachable two-byte jump at `0x004D7E73` is
included; Ghidra omits this head, while complete decoding and COFF replay
retain it. No ownership work is folded into the constructor.

The complete 97-byte polymorphic release, 27-byte destroy-at helper, 31-byte
preclear and 22-byte Context setter match their existing physical folds.
These aliases add no duplicate coverage. The Context setter writes the real
+0x14 pointer; its machine body folds with the existing Window setter.

## Callback gates and clock behavior

The update callback returns one when the existing Game suppression predicate
is nonzero or Game flag bit 11 is set. With animation freezing active, it
saves the float clock value, sets the shared clock to zero, runs Controller
update, restores the saved value and returns the update result. The ordinary
path returns Controller update directly. Restoration follows the native normal
return path; no additional exception cleanup is introduced.

The draw callback returns one when Game flag bit 2 is set; otherwise it returns
Controller draw. The new integer predicate exposes that actual bit without
changing Game storage or virtual dispatch.

## Independent evidence and remaining helper boundary

Complete masked code searches followed by full known-relocation replay locate
the allocation, callbacks, predicate, initializer and wrapper uniquely. They
are bound in dependency order, independently of each new incoming call field.
Existing constructor, scheduler, Session, Renderer, clock and logging units
supply their external roles. Each source literal is independently located by
its complete payload. The original Japanese error text is retained as data;
UTF-8 source and CP932 execution encoding reproduce its original bytes.

The generic list reset remains NONEXACT: its complete 42-byte emission differs
at +0x22, storing through EDX from EAX instead of through EAX from EDX. Both
registers hold `this`. C++14 retains the same difference. Existing independent
Enemy/DamageRegion reset consumers establish the native boundary. The shared
template body remains unchanged, and this helper receives no exact unit or
credit. The RuntimeState +0x30/+0x34 pointer question is also unchanged.

## Validation scope

The real nonvirtual API additions affect captured include closures for
`LaserParameters.hpp`, `Context.hpp` and `GameController.hpp`. Together with
the two Renderer source edits, they select 575 existing units in 190 sources.
Six new units add one provider, selecting 581 units in 191 source providers.
All 581 complete canonical comparisons pass after serial low-priority builds.
The run produced 192 objects because the new Game predicate initially had a
separate output. Its unit now uses the existing freshly built GameController
provider and passes a separate comparison without another build. The final
graph has 191 selected providers. The selected header closure had no stale
providers before the change.

The dependency-ordered canonical proof also checks all four Renderer units,
existing folded helpers and complete literal payloads. Twenty-one supporting
code/data, dispatch, lifetime and EH proofs pass from the fresh objects. Both
nonexact rectangle candidates are separately rebuilt and retain their full
1,808/1,606-byte contributions and relocation records. The locked target and
880 unaffected canonical objects/receipts retain their hashes.

Private sources, attested listings, complete dependency-ordered proof,
original reference review context, captured selections and replay log are in
`.analysis/gpt61-controller-creation/`. The new Controller provider uses
`build/gpt61-controller-creation/Creation.obj`; the Game predicate uses its
existing GameController provider. Existing objects retain their canonical
paths and fresh receipts after scoped builds.
