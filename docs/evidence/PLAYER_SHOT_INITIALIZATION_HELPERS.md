# PlayerShot initializer helper owners

Eight initializer helpers and two Player dependencies now have complete
maintained C++ matches under locked MSVC 19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. Their 453 bytes include
an already folded 17-byte getter head. Nine new physical helper units add 436
authored bytes. Together with five callbacks adding 186 bytes, this publication
accepts fourteen authored roots / 622 bytes without duplicate folded credit.

| Native head | Bytes | Recovered operation |
| --- | ---: | --- |
| `0x005061C0` | 73 | Clamp PlayerRecord +0x9C to [0,100], write back, return |
| `0x005064F0` | 73 | Clamp PlayerRecord +0xA0 to [0,100], write back, return |
| `0x005062F0` | 28 | Select an option and return its previous fixed position |
| `0x00506310` | 37 | Select an option and convert its +0xD4 Angle to float |
| `0x00506BC0` | 43 | Store the group Shot pointer through its array owner |
| `0x005069A0` | 50 | Return controller +0x1255C bit 3 as a bool |
| `0x00506BA0` | 25 | Store DamageRegion +0xB4 |
| `0x00506D20` | 25 | Store DamageRegion +0x90 |
| `0x005060A0` | 82 | Select primary or secondary option storage |
| `0x0041CAF0` | 17 | Read Player's Shot animation-file pointer at +0x24 |

Each body is independently located by complete byte and relocation comparison.
The pointer-array indexer also matches the existing folded 22-byte head at
`0x00414580`; it receives no second physical contribution.

## Two distinct Player interfaces

The option selector uses secondary storage at Player +0x123C for signed indices
at least 100, subtracting 100, and primary storage at +0x684 otherwise. Both
arrays use the existing PlayerValues index owner. The previous-position and
angle bridges must call this selector. Existing Player::option binds to the
38-byte primary-only getter at `0x005357C0` and remains unchanged. The first
helper probe had matching ordinary bytes but failed complete comparison because
it reused that wrong call identity.

Likewise, the initializer's animation-file lookup reads Player +0x24, whereas
the established animation_file_ref reads +0x1C at `0x00421810`. A separate
shot_animation_file getter and typed +0x24 pointer model the observed owner.
Its 17-byte physical head is shared with the already reconstructed interpolation
word getter. A private build of the entire existing Player provider preserves
all runtime sections and relocation identities after the constructor initializes
the typed pointer to nullptr; the primary getter remains at +0x1C.

## Initializer comparison and publication

With these independently matched owners, the new private initializer agrees on
124 of 126 relocation fields and 2,964 of its complete 2,972 bytes, including
the owned switch table and padding. Exactly eight bytes remain excluded: the
zero-only callback-table reference at contribution +0x1B7 and origin reference
at +0x21D. This diagnostic is not complete exact acceptance. The beam's origin
binding, which depended on this initializer, is deliberately not reused here.

Evidence is `.analysis/gpt61-shot-initialize-helpers/`: attested native listings,
`inputs/`, `prove.py`, `prove-initialize.py`, `initialize-proof.log`,
the rejected primary-file binding log, and Player control inputs/proof. Keep
Helpers-private.obj, Initialize-private.obj and Player-control.obj with receipts
under `build/gpt61-shot-initialize-helpers/`. Earlier private initializer inputs
and products remain unchanged. The two unresolved data identities remain
necessary for accepting the initializer.

## Canonical shared-interface publication

Canonical providers are Helpers.obj, Callbacks.obj and Hits.obj under
`build/gpt61-shot-publication/`, from PlayerShotInitializationHelpers.cpp,
PlayerShotBasicCallbacks.cpp and PlayerShotBasicHits.cpp. The five callback
bodies reproduce 31/59/29/21/46 bytes; the state-2 member retains both observed
zero-return paths. Their signatures preserve RET 4, RET 0 and RET 16 respectively.
The partial callback data prefixes are analysis evidence and are not published
as complete game arrays.

Four changed shared headers and the typed Player constructor select 719 old
units in 156 captured providers. With fourteen new units and three providers,
fresh locked builds and complete canonical replay pass 733/733 units in 159
providers. All 156 old providers conserve their complete runtime sections and
relocation identities, including Player construction and EH metadata. Three
affected nonexact contexts conserve complete runtime and valid receipts. The
new helper provider also conserves the complete private runtime, including the
17-byte getter and library indexer. Target and 1,186 unaffected/protected files
retain their hashes, as do all captured headers of four original isolated
baselines. The unchanged graph outside this closure reuses existing evidence.

Publication evidence is `.analysis/gpt61-shot-publication/`: `items.json`,
`build.log`, `replay.log`, `products-proof.log` and `accept.log`. Counts are
computed from the individual extents: the earlier private prose totals of
553 and 536 bytes were each 100 too large; the correct helper totals are 453
including the folded getter and 436 excluding it. Individual function sizes
and byte comparisons were unchanged.
