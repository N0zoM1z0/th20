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

The private candidate is `.analysis/gpt61-bullet-reset/src/BulletReset.cpp`.
It still needs the maintained value-taking handle constructor, independent
remaining role bindings and complete canonical acceptance. It has no exact
credit yet. Ghidra's MFC names for several range helpers are false library
identifications; the typed SDK bodies explain their complete instructions.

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
`storage-affected-before.json`, `storage-aliases.json` and
`storage-runtime-differences.json` and `storage-products-check.log`. The next checkpoint should add the real
handle value constructor and stage-reset source, derive that declaration's
include closure, and replay only the affected providers. Preserve the private candidate and current native range exports until that
comparison is finished.
