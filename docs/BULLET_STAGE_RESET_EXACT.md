# Bullet stage-reset storage and range protocol

The two 2,001-entry members of `BulletController` are actual
`std::array<Bullet,2001>` and `std::array<AnimationHandle,2001>` owners. Their
previous raw-array wrappers reproduced construction but hid the SDK iterator
protocol used by stage reset at `0x00483AD0` (592 bytes).

## Storage ownership

The locked TH20 Steamless target and MSVC 19.44.35211 C++20 profile reproduce
these complete existing contributions directly from the SDK array types:

- Bullet array construction at `0x0047B790`: 44 bytes.
- Handle array construction at `0x0047B7C0`: 78 code bytes, 83 owned bytes.
- Bullet array destruction at `0x0047C2A0`: 78 code bytes, 83 owned bytes.

`BulletPool` and `BulletHandles` are now aliases for those types. An explicit
instantiation retains the generated destructor in its canonical translation
unit. Controller size remains `0x286DA8`, with pool at `+0x60`, handles at
`+0x284E08` and free list at `+0x286D4C`.

The existing 131-byte disable method keeps its raw-pointer traversal through
MSVC's `_Unchecked_begin` and `_Unchecked_end`, as other native SDK consumers
already do. Those complete 14/19-byte methods occupy the same physical heads
as the former wrapper methods. The three constructor/destructor unit names
and every affected relocation now identify the actual array owner. This
migration adds no authored exact credit.

Replacing only a wrapper's raw member with `std::array` is insufficient: it
introduces extra 23-byte constructor and 20-byte destructor forwarding bodies.
Using direct array aliases removes those invented owner boundaries.

## Exact reset protocol

The attested listing is `.analysis/gpt61-bullet-reset/native.asm`. Reset first
retires animation file slot 7, clears all `0x284DA8` Bullet storage bytes, sets
`next_bullet` to the first element and marks element 2000 with state 5. It then
fills all handles with a value-constructed zero handle and resets the free
list. Each visited Bullet receives its link, increasing index and free-list
membership. Finally it resets the active list, vector `+0x4C` and four counters.

The range uses an SDK array iterator, `counted_iterator` and a `subrange` ending
at `default_sentinel`. Its count is the signed minimum of pool size and 2000;
the smaller-size path makes a second live `size()` call. Braced construction
preserves the observed left-to-right evaluation. The parenthesized trial was
580 bytes and evaluated the sentinel first. Braces restore the complete
592-byte instruction layout. Three explicit out-of-line `std::move`
instantiations restore the original 8-byte forwarding boundaries in the
44-byte counted-iterator and 72-byte subrange constructors.

`src/BulletStageReset.cpp` now supplies eighteen accepted canonical units,
comparing all 1,122 bytes. The 592-byte game-specific reset adds authored exact
credit; the seventeen SDK contributions remain library credit. Reset has
182 instruction heads and 27 independently reviewed relocations. Every local
jump and PE HIGHLOW site agrees.

`AnimationHandle(std::uint32_t)` is now defined in `AnimationHandle.cpp`. Its
24-byte body shares the existing PackedColor physical head at `0x004142A0`,
without duplicate credit. The handle fill chain matches the already owned
123-byte `fill_n` body; an explicit out-of-line pointer `std::forward`
instantiation also restores its 24-byte `_Seek_wrapped` helper. The complete
array/iterator/forwarding chain is checked in `prove-reset.py`. The one-byte
sentinel at `0x0056F348` has four callers outside reset; the separate
sentinel-terminated range at `0x004ED640` corroborates its role.

Ghidra's MFC names for several range helpers are false library identifications.
The typed SDK bodies explain their complete instructions.

Six additional SDK dependencies are accepted from the same fresh provider:
`_Seek_wrapped` at `0x004185E0` (24 bytes), array `begin` at `0x004849B0`
(30), iterator construction at `0x0047B710` (33), const-iterator construction
at `0x0047B6F0` (31), const-iterator advance at `0x0047C6F0` (30) and iterator
advance at `0x0047C710` (22). All 170 bytes, complete relocations and local
control flow agree. `prove-extra.py --canonical`, `extra-proof.log` and
`extra-replay.log` preserve that proof. Their six individual canonical
comparisons reused the unchanged fresh provider without another compiler run.

The generic shared list reset/prepend implementations still have
register-order differences;
their original ABI and link operations are independently reviewed, but those
two helpers receive no new exact credit. The existing
[prepend investigation](INTRUSIVE_LIST_PREPEND_66_SHARED_CALLER_FRONTIER.md)
and [constructor/reset investigation](ANIMATION_RENDERER_LIST_HELPERS_40_42_NATIVE_FRONTIER.md)
retain the specific ModRM differences and prior natural-source trials.

## Scoped validation

The storage migration first replayed its 133 affected units in 53 providers.
Its complete runtime comparison reviewed one CString move:
`LaserCurveCancelRectangle.obj` changed from 68 to 67 bytes by placing its
60-byte diagnostic before `bullet\0` and removing one zero alignment byte.
Both payloads, symbol offsets, all code and every reference agree; changed
payload and wrong-reference probes are rejected. Evidence is in
`storage-replay.log`, `storage-products-check.log` and
`storage-runtime-differences.json` under `.analysis/gpt61-bullet-reset/`.

The value-taking handle declaration affects 1,269 existing units in 433
captured providers. Every scoped comparison passes from a fresh locked build.
The twelve new-source units also pass from one fresh provider; the six
additional SDK units reuse that provider. Combined acceptance covers
1,287 units in 434 fresh providers, without a whole-graph replay.

All old runtime bytes, data and relocation roles are retained after the
storage checkpoint. The only added runtime section is the complete 24-byte
handle value constructor at the existing PackedColor head. The target and
478 unaffected canonical files retain their hashes. All eight nonexact
frontiers retain their complete candidate code and relocation roles; their
new object/receipt pairs are in `build/gpt61-bullet-reset/`.

Evidence in `.analysis/gpt61-bullet-reset/`:

- `reset-consumer-replay.log`: 1,269 complete existing-unit comparisons.
- `reset-new-replay.log`, `canonical-proof.log`, `extra-proof.log` and
  `extra-replay.log`: complete new code, dependencies and control flow.
- `reset-products-check.log` and empty `reset-runtime-differences.json`:
  complete retained runtime contents and protected-file hashes.
- `reset-frontier-recheck.log`: all eight bounded nonexact contributions.

The captured include scopes and prior product copies remain in
`reset-affected-before.json`, `reset-before/` and
`reset-protected-before.json`. All compiler, replay and Ghidra jobs from this
batch have finished. Future source-only additions should reuse unchanged
consumer evidence and select only their actual affected providers.

## Next lifetime boundary

The locked PE's three BulletController vtable entries at `0x0056FC5C` are
`0x0047C790`, `0x004216A0` and `0x00484260`. TaskInfo's table at `0x0056D4C0`
contains `0x0041FE50`, `0x00421680` and `0x00421760`. The table identities
already come from accepted constructor/destructor relocations;
`.analysis/gpt61-bullet-reset/lifetime-next.txt` records the bounded data read.

Bullet's enable slot therefore reaches the existing complete 53-byte callback
body, while the base enable slot reaches the distinct complete 20-byte
wrapper. These observations leave the source override spelling open; they
do not support removing Bullet's override as an inherited-base cleanup. The
49-byte deleting-wrapper candidate at `0x0047C790` is a useful next Ghidra
query, followed by its destructor. Original override spelling and lifetime
ownership remain open.
