# PlayerShot final reviewed random initializers

Two natural C++ callbacks reproduce 164 complete native bytes, 45 instruction
heads and eleven independent relocations in the locked Japanese TH20 Steamless
target. The canonical MSVC 19.44.35211 x86 profile is C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Fresh locked builds and complete canonical replay pass 334/334 affected units
in 100 providers, adding both authored roots / 164 exact bytes.

| Head | Bytes | Recovered operation |
| --- | ---: | --- |
| `0x00501770` | 78 | Advance Motion angle by signed_unit times (pi / 18) |
| `0x005017C0` | 86 | Set angle to centered_radians times 0.25 plus negative pi/2 |

The first callback preserves the existing Motion::advance_angle owner and its
Angle normalization. It accumulates a ten-degree random deviation; it does not
replace the previous angle. The second reuses GameRandom::centered_radians,
including that helper's native denominator subtraction, and replaces the
angle. Both use one draw from process_bullet_random, return zero and retain
RET 4. Pi/18 remains a separate division before multiplication by the draw.
Neither callback has an owned exception graph or switch table.

The compiled thirty-two-entry member-pointer prefix independently and uniquely
locates `0x00573178`, with all 128 bytes and 31 HIGHLOW fields matching. It now
covers every nonzero pointer through entry 31. Entry 30 repeats the existing
byte-114 callback. The folded no-op is rechecked from the retained complete
15-byte Record-private.obj contribution. Subsequent zeros do not establish
array bounds or identify the separate zero-only callback table.

Evidence is `.analysis/gpt61-shot-last-initialize/`: frozen `inputs/`, attested
`native.txt` and `query.log`, `build.log`, `prove.py`, `proof.log`, `items.json`
and `prepare.log`. The private pair is
`build/gpt61-shot-last-initialize/Last-private.obj` with its receipt; the source
is `inputs/Last.cpp`.

The canonical owner is `src/PlayerShotRandomTailInitialization.cpp`, built as
`build/gpt61-shot-last-publication/Last.obj`. PlayerStorage.hpp gains two
nonvirtual declarations. Captured includes select 332 old units in 99 providers;
with the two new units, fresh builds and complete replay pass 334/334 units
in 100 providers. All 99 old providers conserve complete runtime sections and
relocation identities. Movement and StateFrame are refreshed and retain full
runtime and valid receipts.

The new provider preserves all private runtime except the 128-byte analysis
prefix. All 1,948 protected files keep their hashes, as do captured headers of
four original isolated ABI baselines. Evidence is
`.analysis/gpt61-shot-last-publication/`: `old.json`, `items.json`,
`contexts.json`, `replay.log` (including fresh builds), `contexts.log`,
`driver.log`, `canonical-proof.log`, `products-proof.log` and `accept.log` for
GPT61/SHOT-LAST-INITIALIZE-01.

All nonzero functions in the reviewed initialize prefix are now canonical.
The main initializer still needs independent identities for its zero-only
callback table and shared origin. A bounded probe of natural readonly data
producers is the next useful action; additional zero words are not evidence
of array bounds.
