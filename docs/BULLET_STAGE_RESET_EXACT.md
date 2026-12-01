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

## Reset investigation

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

The maintained candidate is `src/BulletStageReset.cpp`. Twelve fresh canonical
units compare all 952 bytes, including the full 592-byte reset and eleven
SDK contributions. Reset has 182 instruction heads and 27 independently
reviewed relocations. Every local jump and PE HIGHLOW site agrees. Acceptance
of the new authored bytes waits for the changed handle declaration's consumers.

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

The same fresh provider also proves six previously unclassified SDK heads:
`_Seek_wrapped` at `0x004185E0` (24 bytes), array `begin` at `0x004849B0`
(30), iterator construction at `0x0047B710` (33), const-iterator construction
at `0x0047B6F0` (31), const-iterator advance at `0x0047C6F0` (30) and iterator
advance at `0x0047C710` (22). All 170 bytes, complete relocations and local
control flow agree. `prove-extra.py --canonical`, `extra-proof.log` and
`extra-units.toml` preserve that proof. Register these six SDK units after the
live consumer replay, using the unchanged fresh provider and individual
canonical comparisons; another compiler run is unnecessary.

The generic shared list reset/prepend implementations still have register-order differences;
their original ABI and link operations are independently reviewed, but those
two helpers receive no new exact credit. The existing
[prepend investigation](INTRUSIVE_LIST_PREPEND_66_SHARED_CALLER_FRONTIER.md)
and [constructor/reset investigation](ANIMATION_RENDERER_LIST_HELPERS_40_42_NATIVE_FRONTIER.md)
retain the specific ModRM differences and prior natural-source trials.

## Validation and next action

Storage-only impact is 133 existing units in 53 captured providers; all pass
fresh canonical comparison. Complete runtime contents and roles are retained
with one reviewed CString storage move: `LaserCurveCancelRectangle.obj` changes
from 68 to 67 bytes by placing its 60-byte diagnostic before `bullet\0` and
removing one zero alignment byte. Both string payloads, their symbol offsets,
all code and every reference agree. The checker rejects changed payloads and
wrong reference offsets. The target and 1,238 unaffected canonical files
retain their hashes. Evidence
is `.analysis/gpt61-bullet-reset/storage-replay.log`,
`storage-affected-before.json`, `storage-aliases.json`,
`storage-runtime-differences.json` and `storage-products-check.log`.

The new handle declaration affects 1,269 existing units in 433 captured
providers and all eight retained nonexact frontiers. The separate new-source
replay passes 12/12 units from one fresh provider in `reset-new-replay.log`;
`canonical-proof.log` records the complete dependency and control-flow checks.
The old consumers are undergoing their scoped replay; the fresh handle
provider already retains every old runtime byte and role, adding only the
complete 24-byte value-constructor fold. The remaining consumer comparisons
and whole-product check must finish before final exact acceptance. Baselines are retained in `reset-before/`,
`reset-affected-before.json` and `reset-protected-before.json`. The intended
commands are the source-filtered replay from `reset-sources.txt`, followed by
`check-reset-products.py` and `recheck-reset-frontiers.py`. Heavy jobs remain
serial and run at reduced priority.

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
49-byte deleting-wrapper candidate at `0x0047C790` is a useful next Ghidra query, followed
by its destructor. Wait for the live compiler work before running that
analysis or proposing lifetime source.
