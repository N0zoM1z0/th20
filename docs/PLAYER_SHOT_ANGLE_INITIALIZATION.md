# PlayerShot random-angle initialization

Four natural C++ contributions reproduce 495 complete native bytes, 127
instruction heads and 30 independent relocations in the locked Japanese TH20
Steamless target. The canonical provider uses MSVC 19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Fresh locked builds and complete canonical replay pass all 606 affected units
in 157 providers. Three authored callbacks add 354 exact bytes; the 141-byte
RNG utility matches in full while its origin remains under review.

| Head | Bytes | Recovered operation |
| --- | ---: | --- |
| `0x00500FE0` | 86 | Set angle to centered random radians times 0.5, minus pi/2 |
| `0x00501040` | 86 | Use the same expression with scale 0.2 |
| `0x00501110` | 182 | Use the Player-to-Shot direction, add signed two-degree spread, set speed 16 |
| `0x00504A60` | 141 | Generate the centered-radian value with the native denominator |

## Native expressions and ownership

The random helper evaluates
`float(next()) / (float(modulus) / (pi * 2) - pi) - pi`.
The subtraction inside the denominator is present in the target. It differs
from the existing `GameRandom::radians()` owner at `0x004297D0`, which calls
signed_unit and multiplies by pi. Keep these as distinct methods. The unsigned
conversions retain the compiler's existing 16-byte correction table at
`0x0056CDD0`; pi and two reuse their canonical roles. The random utility's
original authorship remains under review.

Both scaled callbacks take exactly one draw from process_bullet_random and
set Motion angle. Their multiplier and negative-pi/2 remain separate float
operations. The player-aim callback calls the existing direction_from owner
at `0x004FF3F0`, which computes Shot minus Player and returns pi/2 for
coincident XY positions. It then calls signed_unit, multiplies by
`(pi / 180) * 2`, adds the aim and sets angle. The nested Player and position getters preserve that order.
It subsequently calls Motion::set_speed with 16. All three callbacks return
zero with RET 4; none adds an exception graph or owned table.

The compiled eighteen-entry member-pointer prefix independently and uniquely
locates `0x00573178`: all 72 bytes and seventeen HIGHLOW sites agree. Entries
16/17 are the half-scaled and player-aim callbacks. The folded no-op role is
rechecked from the retained complete 15-byte Record-private.obj contribution.
Complete initialize-array bounds remain open.

## Evidence and publication scope

Evidence is `.analysis/gpt61-shot-angle-initialize/`: frozen `inputs/`,
`native.txt`, `helpers.txt`, both attested query logs, `prove.py`, `proof.log`
and `items.json`. The source is `inputs/Angles.cpp`, built into
`build/gpt61-shot-angle-initialize/Angles-private.obj` with its receipt.
The attested query also captures two adjacent callbacks for the next review;
those are not part of this proof.

The canonical owner is `src/PlayerShotAngleInitialization.cpp`, built as
`build/gpt61-shot-angle-publication/Angles.obj`. PlayerStorage.hpp gains three
nonvirtual declarations and GameRandom.hpp gains one; neither layout changes.
Captured include closures select 602 old units in 156 providers. With the four
new units, all 606/606 pass after fresh builds in 157 providers. The new
canonical provider preserves the complete private runtime, omitting only the
72-byte analysis prefix.

Every old provider retains its complete runtime sections and relocation
identities. Six live contexts are refreshed and conserved: Movement, StateFrame,
Infinite, Line, Particle and VM. All 1,818 protected files retain their hashes,
and four original isolated ABI baselines retain all captured header hashes.
Evidence is `.analysis/gpt61-shot-angle-publication/`: `old.json`, `items.json`,
`contexts.json`, `build.log`, `replay.log`, `driver.log`, `canonical-proof.log`,
`products-proof.log` and `accept.log` for GPT61/SHOT-ANGLE-INITIALIZE-01.

The next callback is `0x005011D0`, with its related position-X addition at
`0x00506030` already captured in the attested helper export. Its Motion
interface and larger adjacent initializers need review before a further
shared-header change. The eighteen-entry prefix remains the proved scope.
