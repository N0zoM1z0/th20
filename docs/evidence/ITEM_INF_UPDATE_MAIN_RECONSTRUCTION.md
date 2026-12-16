# Item frame update

[`ItemInf::update_main`](../../src/ItemInfUpdateMain.cpp) at `0x004C25A0` is
byte-exact: 4,757 body bytes and a 4,820-byte contribution including alignment
and the 15-entry reward table at `0x004C3838`. The locked MSVC x86 build
matches all 289 relocations and all 1,125 body instructions. The iterator's
unwind contribution matches separately: 55 text bytes at `0x00569A40` and
44 metadata bytes at `0x005AAC4C`, with seven relocations. The seven emitted
float constants match the original read-only data.

## Recovered control flow

Advance the active-list observer in the `for` increment and finish its
lifetime before speed recovery and the attraction-flag clear. A delayed
state-1 item with a positive countdown always skips the rest of the frame,
regardless of whether that decrement triggers `spawn_effect`. State 1 and
state 4 re-read the player's state and position before the bomb and dialogue
gate. The native vertical threshold uses an ordered greater-than test; it
must not be rewritten as the complement of a less-than-or-equal test.

The state chain and nested pickup branch reproduce the original unreachable
jumps at `0x004C26D5`, `0x004C283F`, and `0x004C3585` without explicit dead
branches. State-1 and state-2 off-screen retirement are separate call sites.
The pickup path bypasses animation updates and retires the item directly.

Two original computations have no downstream consumer in this routine. The
state-1 gravity path calls `Timer::at_least(32)` at `0x004C293A` without acting
on the result. An empty conditional reproduces the call and the following
register allocation; a discarded expression adds a NOP or changes that
allocation. In the collision path, two default `Vector3` constructions at
`0x004C306B` and `0x004C3073` precede four native writes of the live item
position plus or minus half an extent of zero. The later distance tests use
the item position, not those stack vectors. The maintained source preserves
those observed computations rather than replacing them with padding.

## Reward table and verification

The original selector is `item.type - 1`. Types 2 and 15 share the 453-byte
reward helper at `0x004C4960`; types 8, 1 and 3 dispatch to `0x004C47C0`,
`0x004C4B90` and `0x004C4DA0`, respectively. Types 9 and 13 share one stone
reward, while type 14 uses the default path. Keep the physical case order
and the live PlayerRecord lookups inside the reward blocks.

Run `scripts/repo-python scripts/compare-coff-function.py --unit item_main_update_4757`
and `scripts/repo-python scripts/verify-item-update-extents.py` after building
this provider. Evidence is under `.analysis/gpt62-item-update/`, including
`native.tsv`, `canonical-replay.log` and `owned-positive.log`. The only
production source change is `src/ItemInfUpdateMain.cpp`; no shared-header
closure or whole-graph cold replay was needed. The [four reward helpers](ITEM_REWARD_HELPERS_RECONSTRUCTION.md)
also match their separate native extents.
