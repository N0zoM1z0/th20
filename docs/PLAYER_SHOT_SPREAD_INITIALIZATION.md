# PlayerShot length and random launch initialization

Six natural C++ private members reproduce 1,017 complete native bytes,
292 attested instruction heads and 60 independently bound relocation fields.
Internal branches, RET 4 and every PE HIGHLOW site agree under locked MSVC
19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
There are no owned tables, shared tails or EH contributions. Canonical
publication is pending.

| Head | Bytes | Recovered operation |
| --- | ---: | --- |
| `0x005005D0` | 140 | Zero Shot width and resolved region length, set region +0xA0 to 1 |
| `0x00500660` | 140 | Same length protocol, with region +0xA0 set to 4 |
| `0x005006F0` | 150 | Add a signed random five-degree offset through Angle |
| `0x00500790` | 299 | Aim at the nearest target within 600, with a five-degree offset |
| `0x005008C0` | 130 | Add a signed random four-degree offset through Angle |
| `0x00500950` | 158 | Add a signed random offset scaled by record +0x68 |

The two length initializers request sound 20 at the current Player's x
position, resolve the Shot's DamageHandle, conditionally update the region,
and clear Shot flag bit zero even if the region is absent. The scalar meaning
of region +0xA0 remains unnamed. The nearest-target member retains the real
EnemyHandle and unchecked resolution protocol; no target selects negative
pi/2 without consuming a random draw.

The five-degree member retains a named Angle result and its native security
cookie. The four-degree and record-scaled members convert temporary Angle
results directly. The latter reads record +0x68 as angular spread. A private
union aliases that float as `launch_spread` and `hit_radius_growth`, preserving
the existing hit callback's interpretation and the 0x78-byte record layout.

## Evaluation order and independent constants

The 299-byte member keeps the position getters nested in direction_xy's
arguments. The compiler queries Enemy position, queries Shot position, draws
and scales the random value, then calls direction_xy and adds the offset.
Precomputing both position references gives the same extent but changes 75
bytes and moves the direction call before RNG. Reversing the sum gives 295
bytes; naming the random draw gives 289. `/fp:strict` does not repair the
precomputed-reference form. These failed sources remain beside the proof.

The emitted float pools require four-byte alignment. Of the three occurrences
of float 5.0, only `0x0056EDD4` is aligned. Float 600.0 is unique at
`0x0056FA38`. Float 90.0 occurs at `0x005732C8` and unaligned `0x005949CE`;
only the former satisfies the actual COFF alignment. These bindings do not use
the callback operands being compared. Existing canonical owners bind the RNG,
Angle, geometry, Context, Player, Enemy and DamageRegion calls.

Two compiled typed sequences independently locate table subsequences at
`0x0057318C` (random-five and nearest-random-five) and `0x00573198` (the first
length member twice, random-four and record spread). Their complete eight and
sixteen bytes, with two and four HIGHLOW fields, each occur once. Full array
bounds remain open.

## Evidence and publication scope

Keep `.analysis/gpt61-shot-spread-initialize/inputs/`, `prove.py`, `proof.log`,
`items.json`, failed expression sources and `prefix-build.log`, with
`build/gpt61-shot-spread-initialize/Spread-private.obj` and its receipt.
Attested native listings are `native.txt` and `neighbor-callbacks.txt` under
`.analysis/gpt61-shot-data-identities/`, with their query logs.

Publishing the member declarations and record alias changes PlayerStorage.hpp
and PlayerShotRecord.hpp. Captured includes select 298 existing units in 94
providers; `publication-scope.json` retains the selection. The six new units
would bring validation to 304 units in 95 providers, plus StateFrame.obj and
Movement.obj. Public native inputs and acceptance ledgers remain unchanged;
canonical replay scope is zero in this private investigation.
