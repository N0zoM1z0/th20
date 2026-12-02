# PlayerShot motion callbacks

Seven natural C++ callbacks reproduce 1,189 complete native bytes and
63 independently bound relocations. All seven are canonical exact, adding
1,189 authored exact bytes. Locked MSVC 19.44.35211 x86 C++20 uses
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.

| Entry | Method | Bytes | Native heads | Behavior |
| --- | --- | ---: | ---: | --- |
| `0x005015A0` | initialize_wandering | 165 | 43 | Set byte +0x114, choose direction near negative half pi, and clear both motion parameters; preserve the ignored frame argument. |
| `0x00502A20` | update_boundary_reflection | 174 | 47 | In state 1, reflect direction when X is outside [-192,192]. |
| `0x00502AD0` | update_accelerating | 59 | 20 | In state 1, add 0.1 to speed. |
| `0x00502B10` | update_short_decelerating | 92 | 31 | In state 1, subtract 0.22 from speed; return -1 at Timer >=20 regardless of state. |
| `0x00502B70` | update_delayed_acceleration | 216 | 64 | In state 1 before frame 120, positive speed decreases by 0.95 and clamps to 0.2; afterward add 0.2. |
| `0x00502C50` | update_wandering | 341 | 92 | Every 30 frames, choose angular and speed increments; apply the original ordered speed gate. |
| `0x00503240` | update_downward_steering | 142 | 39 | In state 1, add 0.1 speed and advance direction by 0.05 times the difference from negative half pi. |

## Native expressions and parameter storage

The wandering callback uses `Timer::operator%(30)==0`, not `Timer::every(30)`.
The latter compiles to the same calling shape but binds the wrong native
entry. Angular increments use the signed random stream at `0x005BA4A8`
times pi/180; speed increments use another signed draw times 0.2. There is no
Shot-state guard. Acceleration runs when speed >=2 or the increment >=0.
Negating an apparent slow-and-negative test changes unordered behavior and
branch layout. The native zero constant is an existing canonical object.

Shot +0xB8 index 0 is an angular step and index 1 a speed increment. A bounded
decoded-operand query identifies their initializer at `0x005015A0`, which sets
byte +0x114 and chooses `random * (pi/18) + negative_pi/2` before clearing both
parameters. Its complete RET 4 preserves the ignored frame argument.

Keep the two known float lanes and six remaining unknown words in one
32-byte `PlayerShotMotionParameters` aggregate. Separate two-float and six-word
members make the existing constructor 422 bytes instead of 413, changing
zero-initialization staging and subsequent registers. The grouped aggregate
retains complete PlayerStorage runtime content and the seven callback bodies.
The unknown word roles remain explicit; an eight-float array is unnecessary.

The complete 22-byte `std::array<float,2>` getter independently matches the
shared `0x00414580` physical head and receives no duplicate credit. The earlier
eight-float private getter also matches that head, so getter bytes alone do
not establish an array bound. The initializer and consumer establish the two
indexed float lanes used by the maintained source.

## Independent constant binding and complete extents

The -0.22 and -0.95 literals have unique float payloads in `.rdata`, locating
`0x005732D4` and `0x005732D8`. Float 18.0 has two payload matches, at
`0x0056C77C` and `0x00572644`. Its scalar identity is independently known from
the accepted following/phase beam's `beam_growth` object at `0x00572644`.
Reuse that canonical object for the literal binding; the initializer's
compared relocation does not select an address. The additional attested
cross-reference query supplies other consumers for navigation.

All seven complete instruction-head sets agree with the attested native
listings. Every internal branch target is a reviewed head. No callback owns
switch tables, shared tails or EH contributions. Complete relocation replay
also checks all PE HIGHLOW positions. Earlier nested-state guards, a ternary
return and negated float predicates are failed controls; the maintained early
returns and positive ordered predicates retain the original flow.

## Evidence and validation scope

Evidence is `.analysis/gpt61-shot-retirement/`: attested listings and queries,
`grouped-proof.log`, `grouped-complete-proof.log`, `canonical-proof.log`,
`scoped-replay.log` and `products-check.log`. Constructor controls preserve
the grouped/split finding. The maintained source is
`src/PlayerShotMotionCallbacks.cpp`; its canonical object/receipt pair is
`build/gpt61-shot-retirement/Frames.obj`. Canonical products supersede the
closed private hypotheses and their isolated include contexts. Closed object
preimages, private product duplicates and copied headers were removed after
checking retained hashes; unique native evidence and failed-split source remain.

Changed executable inputs are PlayerStorage.hpp, its constructor initializer
in PlayerStorage.cpp and the new callback source. Captured dependencies select
265 old units in 82 providers. Seven new roots add one provider: fresh scoped
replay passes 272/272 units in 83 providers. Every old provider retains its
complete runtime sections and relocation identities. The affected StateFrame
was rebuilt unchanged; all seven known context/state-frame receipts remain
valid. The target and 1,298 unaffected canonical/frontier/private files retain
their hashes. All validation jobs are terminal.
