# PlayerShot random-angle initialization

Four natural C++ contributions reproduce 495 complete native bytes, 127
instruction heads and 30 independent relocations in the locked Japanese TH20
Steamless target. This private proof uses MSVC 19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Canonical publication is the next step; this checkpoint adds no exact credit.

| Head | Bytes | Recovered operation |
| --- | ---: | --- |
| `0x00500FE0` | 86 | Set angle to centered random radians times 0.5, minus pi/2 |
| `0x00501040` | 86 | Use the same expression with scale 0.2 |
| `0x00501110` | 182 | Aim from Shot toward Player, add signed two-degree spread, set speed 16 |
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
at `0x004FF3F0`, then signed_unit, multiplies by `(pi / 180) * 2`, adds the aim
and sets angle. The nested Player and position getters preserve that order.
It subsequently calls Motion::set_speed with 16. All three callbacks return
zero with RET 4; none adds an exception graph or owned table.

The compiled eighteen-entry member-pointer prefix independently and uniquely
locates `0x00573178`: all 72 bytes and seventeen HIGHLOW sites agree. Entries
16/17 are the half-scaled and player-aim callbacks. The folded no-op role is
rechecked from the retained complete 15-byte Record-private.obj contribution.
Complete initialize-array bounds remain open.

## Evidence and next action

Evidence is `.analysis/gpt61-shot-angle-initialize/`: frozen `inputs/`,
`native.txt`, `helpers.txt`, both attested query logs, `prove.py`, `proof.log`
and `items.json`. The source is `inputs/Angles.cpp`, built into
`build/gpt61-shot-angle-initialize/Angles-private.obj` with its receipt.
The attested query also captures two adjacent callbacks for the next review;
those are not part of this proof.

Publish the three Shot declarations and one RNG declaration, then derive the
replay scope from captured PlayerStorage.hpp/GameRandom.hpp include closures.
Keep existing runtime sections and relocation identities conserved, refresh
valid affected private contexts, and compare the new canonical provider in
full before accepting authored credit for the three callbacks.
