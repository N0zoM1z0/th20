# PlayerShot initialization frontier

**Current status:** the initializer is exact (unit `player_shot_initialize`, 2,972 compared bytes, 126 relocations). See the resolution section at the end; the findings below are the earlier frontier.

The 2,949-byte function at `0x00504E90` initializes a `PlayerShot`, not its
controller. Its full contribution is 2,972 bytes: the body, three alignment
bytes and five switch destinations at `0x00505A18`. The private C++20
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc` candidate has
that extent and 126 relocation fields under locked compiler 19.44.35211.
Every byte outside those fields agrees with the Japanese Steamless target.
No new exact credit is assigned.

## Native ownership and ABI findings

- `0x00506D80` binds Shot+0x118 to the player index, +0x120 to Context and
  +0x11C to the Player's controller. `0x00506480` selects a 0x78-byte record:
  the signed packed identifier shifts arithmetically by eight to index the
  existing 0x5D4-byte SHT tail; its low byte selects the record in that group.
- Shot+0x110 retains the option pointer; +0x10C retains the animation file.
  Shot+0x98 is an Angle, assigned through `0x00452F20`. Controller+0x12560
  is also an Angle, assigned by the 333-byte initialization at `0x00504BD0`.
  Controller+0x124E0 stores Shot pointers; +0x12558 stores the SHT pointer.
- The signed anchor byte is masked to four bits. Zero uses the supplied
  position, six uses the zero vector at `0x00573278`, and other values select
  Option+0x78, the previous fixed position, before IntPoint conversion.
- The angle branches test `>=1000`, then `>=995`; reversed less-than tests
  change unordered floating-point behavior. Animation orientation reads
  Base+0x4A2 bits 5..7. Type 2 scales by 1.0; other types use 0.8 with the
  controller flag or 1.1 without it (`0x0056F798`).
- Shot+0x40 takes a frame argument in addition to its ECX receiver and returns
  an integer. The 1,198-byte Shot update at `0x00504480` calls +0x44 without
  stack arguments and retires the shot on a nonzero result. The nearby
  853-byte `0x00505A30` is the controller update.
- The independent damage bridge at `0x004BFCD0` resolves the Shot, then calls
  +0x4C with four stack words and consumes its integer return. Callback
  `0x005032D0` uses `RET 16`, despite Ghidra's initial no-argument void
  hypothesis. The [beam-hit reconstruction](PLAYER_SHOT_BEAM_HIT_FRONTIER.md)
  corroborates a position reference, nullable Vector2 size pointer and two
  floats through both geometry paths and the separate query caller. The
  following-beam batch uses that declaration publicly. The +0x48 signature
  remains unresolved; the complete live-shot initializer remains private.
- Setter `0x00506BF0` stores one low word but uses `RET 12`; the initializer
  pushes index, 1 and 0. The [following-beam batch](PLAYER_SHOT_FOLLOW_BEAM_RECONSTRUCTION.md)
  reviews all three native callers and preserves index, count and an ignored
  final stack word. The original private baseline retains its earlier uint64 hypothesis. The
  migrated private candidate now uses this public three-word contract without
  changing any ordinary bytes; see the migration evidence below.

## Compiler evidence and remaining work

The final five ordinary-byte differences were in copying the returned damage
identifier into Shot+0xDC. A coherent private DamageHandle return/storage
hypothesis removes them. A builtin bit-cast of the aggregate instead adds
locals and produces a 2,996-byte contribution. Five private Hit controller,
DamageRegion, lookup and constructor controls preserve complete runtime bytes
under the reviewed tags. The [frame batch](PLAYER_SHOT_FRAME_RECONSTRUCTION.md)
now publishes the coherent value types and validates their captured closure.

The hit, initialize and update table bases now have independent prefix evidence
below.
Only the zero-only callback-table identity still needs independent evidence:
the +0x48 selector references a zero-only table near the other arrays;
zero bytes alone cannot identify its address. Complete canonical replay must
include the owned switch table and all 126 relocations. The zero Vector3 at
`0x00573278` also needs an independent identity. A bounded callback-tail
review corroborates RET 4 for 27 distinct initializer heads, RET 0 for 14
frame heads and RET 16 for nine hit heads; it does not establish array bounds.

The later [beam-hit proof](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) uses this
initializer's anchor-six branch as independent evidence for the beam's origin
reference. That evidence does not establish this initializer's own relocation.

A bounded attested xref review, corroborated by PE HIGHLOW entries, finds only
the initializer referencing `0x005731FC`, and only initializer and beam
referencing the origin or its interior. The adjacent `plyshot.cpp:184 ShotInf`
label at `0x00573284` belongs to the controller's free-list exhaustion allocation
path at `0x00506210`; its adjacency does not bind the origin. Evidence is
`.analysis/gpt61-shot-data-identities/`: `xrefs.txt`, `native.txt`, query logs,
`scan.py` and `scan.log`. No additional direct consumer resolves either field.

Evidence is `.analysis/gpt61-player-shot-fire/`: `owner-fire.txt`,
`interfaces-frame.txt`, `shot-interfaces.txt`, `shot-update-callbacks.txt`,
`shot-hit-dispatch.txt` and their attested logs; `native.asm` contains the
initializer instructions. `inputs/` retains the private source and header
hypothesis. The current object and receipt are
`build/gpt61-player-shot-fire/Initialize-private.obj` and its receipt.
The initializer remains private. Its shared type corrections use the frame
batch's replay scope; its unresolved callback tables receive no exact credit.

## Independent hit-table identity

A compiled typed member-pointer prefix uniquely locates the hit table at
`0x00573248` without using the initializer's table-load operand. Its eleven
four-byte entries are null, effect hit, beam hit, continuous hit, explosion,
sound hit, expanding explosion, visual hit, growing visual hit, standard hit
and explosion again. Seven distinct canonical callback bodies establish eight
entries; two complete private callback matches establish the remaining two
nonzero entries. All ten data relocations agree with the native HIGHLOW sites.
The full 44-byte pattern occurs once in read-only data.

The 21-byte standard hit at `0x00504160` returns finish_hit(). The 46-byte
sound hit at `0x00504180` first requests sound 40 using the supplied position.x,
then returns finish_hit(). Natural members with the established four-argument
hit signature reproduce both complete bodies, four independently bound
relocations and RET 16 under the locked C++20 beam profile. The private header
added only these two nonvirtual declarations. Both bodies are now canonically
published with the shared helper batch.

This establishes a base-address binding for the initializer's hit-table
reference. The complete array extent remains open: the following zero word is
not included in the proven prefix. The zero-only table and origin identities
remain open.

Evidence is `.analysis/gpt61-hit-table/`: `inputs/PlayerStorage.hpp`,
`inputs/Hits.cpp`, `final-build.log`, `prove.py` and `proof.log`. The retained
private pair is `build/gpt61-hit-table/Hits-private.obj` and its receipt.
Native callback listings and attestation are reused from
`.analysis/gpt61-beam-circle/native.txt` and `native-query.log`. The later
[helper publication](PLAYER_SHOT_INITIALIZATION_HELPERS.md) validates both
canonical callback bodies and their captured consumers; the data prefix remains
independent analysis evidence.

## Independent initialize and update bases

A second private member-pointer probe uniquely locates the initialize prefix at
`0x00573178` and the update prefix at `0x00573200`, without inspecting either
initializer table-load operand. The initialize prefix is null followed by the
31-byte no-target initializer at `0x00500270`. That member clears the actual
EnemyHandle at Shot +0xA0, returns zero and retains RET 4.

The 68-byte update prefix contains null and sixteen nonzero entries, including
the repeated acceleration-step and accelerating members. Twelve distinct
canonical update bodies and two complete private members independently bind
all sixteen data relocations. The private 59-byte member at `0x00501BA0` adds
0.3 to Motion speed only in state 1, then returns zero. The 29-byte member at
`0x00501F30` tests state 2 and retains two separate zero-return paths. Removing
that branch would discard observed native instructions. All three complete
private functions match 119 bytes and three independently bound relocations.

The compiled prefixes cover eight and 68 bytes, with one and sixteen HIGHLOW
sites respectively. Each pattern occurs once in read-only data. These locate
bases rather than establish complete array bounds; neither adjacent zero word
is adopted as an array terminator or as the zero-only callback table.

Evidence is `.analysis/gpt61-shot-callback-tables/`: attested `native.txt`,
`inputs/`, `build.log`, `prove.py` and `proof.log`. Retain the private pair
`build/gpt61-shot-callback-tables/Callbacks-private.obj` and its receipt for
the independent data-prefix evidence. The later helper batch publishes all
three canonical members.
Remaining initializer bindings are the zero-only table
and its own zero-vector reference. The migrated candidate is described below.

The [target/wave batch](PLAYER_SHOT_TARGET_INITIALIZATION.md) extends the
initialize prefix to sixteen bytes: null, no-target, wave and nearest-target.
Its three independently bound HIGHLOW fields and complete compiled pattern
again locate `0x00573178` uniquely. It preserves the same base binding without
assuming the array's remaining extent.

The [horizontal/sweep batch](PLAYER_SHOT_HORIZONTAL_INITIALIZATION.md) extends
the compiled initialize prefix to twelve entries / 48 bytes and eleven HIGHLOW
fields, again locating the same base independently. Its two callbacks and four
flag queries are canonical; full array bounds remain open.

The [record-driven batch](PLAYER_SHOT_RECORD_INITIALIZATION.md) extends that
prefix to sixteen entries / 64 bytes and fifteen HIGHLOW fields. Its three
callbacks and two controller views are canonical. The no-op at index 13
independently matches the existing ECL default head without duplicate credit.

## Initializer migration to current public interfaces

The new private initializer uses current public headers, with only the missing
nonvirtual member declarations added privately. It passes group index, count 1
and the ignored zero word to the canonical set_group_count interface; uses the
established Vector2-pointer hit contract and public DamageRegion::set_bit6; and
leaves Shot +0x48 and its zero-only table as uninterpreted uint32 words. The
original uint64/private-signature baseline and its inputs remain unchanged.

A fresh locked compile retains the entire 2,972-byte contribution. All 2,468
non-relocation bytes agree with both the original baseline and target,
including the owned switch table and padding. All 126 relocation sites retain
their offsets and kinds. Four changed external names correspond exactly to the
unknown slot, hit-pointer signature, group setter and bit-6 owner migrations.
The independently located initialize, update and hit bases now reproduce their
three initializer reference fields. The 995.0 literal is independently unique
at `0x005732CC` and its reference also agrees.

The new private pair is
`build/gpt61-shot-callback-tables/Initialize-migrated.obj` and its receipt;
`initialize-inputs/`, `initialize-final-build.log`, `prove-initialize.py` and
`initialize-comparison.log` retain its source context and proof. These are not
canonical acceptance: the zero-only table and independent origin remain open.
The eight helper interfaces now have canonical owner units and consumer
validation, documented with two additional Player dependencies in
[initializer helper owners](PLAYER_SHOT_INITIALIZATION_HELPERS.md):
PlayerRecord's two clamped reward getters, Player's previous-option-position
and angle getters, the controller's group-Shot setter and reduced-scale query,
and DamageRegion's +0xB4/+0x90 setters. The initializer itself remains private.

The newer helper-owner probe also corrects two borrowed call identities: the
Shot option selector is not the primary-only Player::option, and the Shot
animation file comes from Player +0x24 rather than +0x1C. Its initializer
comparison independently agrees on 124/126 relocation fields and 2,964/2,972
bytes. A later probe using the current public headers at
`.analysis/gpt62-shot-504e90/ShotInitializeProbe.cpp` reproduces the complete
contribution. Its all-field binding is diagnostic: it assumes the two
unresolved addresses rather than selecting them by independent evidence.

The [original SHT selector audit](PLAYER_SHOT_RESOURCE_SELECTORS.md) finds zero
in record +0x50 for all 856 supplied records. This corroborates resource use
but does not independently locate the zero-only table or establish array bounds.

## Readonly origin construction control

With the current Vector3 declaration, `const Vector3 constructed_origin{}`
emits a writable twelve-byte BSS object, a sixteen-byte dynamic initializer
and a four-byte CRT registration. A C++20 `constinit` origin initialized through
`std::bit_cast` is rejected with C2127. These two controls use a frozen copy of
the public header under `.analysis/gpt61-shot-readonly-probe/`.

A separate frozen header under `literal/` gives the same default-constructor
body a constexpr definition. It emits a twelve-byte readonly origin without
CRT registration. Its ordinary runtime factory also emits the complete
46-byte default constructor, which independently and uniquely matches the
canonical `0x00422E10` body. The locked profile is MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.

Evidence is `Constructed.cpp`, `BitCast.cpp`, `literal/Literal.cpp`, both frozen
headers, `constructed.log`, `bitcast.log`, `literal.log`, `check-constants.py`
and `inspect.log` in that directory. Keep Constructed.obj and Literal.obj with
their receipts under `build/gpt61-shot-readonly-probe/`. Both controls retained
complete runtime when their header contexts were frozen separately.

The next step is a private whole readonly-producer experiment using that
constructor control and the independently reviewed callback tables. The
public Vector3 declaration and constructor owner remain unchanged. Any later
public header change needs its captured include closure and an explicit
constructor owner; these controls alone do not locate the shared zero object.

## Whole readonly contribution ambiguity

Two natural producer candidates both compile to one 268-byte readonly section
with the same 57 DIR32 fields, matching uniquely at `0x00573178`. One gives the
initialize array a final null entry; the other ends at the 32 reviewed entries.
Compiler alignment makes their complete section bytes and relocation sites
identical, but the following zero-only object's symbol is at +132 versus +128.
Thus these equally matching contributions bind it to `0x005731FC` and
`0x005731F8` respectively. Neither compared initializer operand was used.

The producer match alone cannot choose the zero-only identity. Keep the
initializer nonexact and avoid a public Vector3 change on that basis. These
are candidate extents, not established native array bounds. Evidence is
`.analysis/gpt61-shot-readonly-owner/`: frozen `inputs/Readonly.cpp`,
`Readonly32.cpp`, constexpr Vector3 header, `build.log`, `build32.log`,
`prove.py` and `proof.log`; retain both matching object/receipt pairs.
The [acquisition path](PLAYER_SHOT_ACQUISITION.md) and
[record dispatch](PLAYER_SHOT_RECORD_DISPATCH.md) now have independent proofs.
The reviewed loader and dispatchers supply no callback-selector bounds.

## Embedded debug metadata

The locked PE's debug directory contains a CodeView RSDS reference to
`D:\cygwin\home\zun\prog\th20\bin\Release\th20.pdb`, GUID
`56a9f350-4047-4207-bb83-cbde0df5c5c8`, age 8. Its COFF symbol pointer and
count are both zero. The 872-byte POGO GCTL payload contains 44 section groups.
Both unresolved zero objects lie inside the ordinary `.rdata` group starting
at `0x0056C460`, size `0x36E20`; these entries supply no object or translation-unit
boundary for the callback arrays. Thus the embedded metadata does not resolve
the producer ambiguity. The bounded raw-PE extraction is retained as
`.analysis/gpt61-shot-group-protocol/pe-debug.py` and `pe-debug.log`.

## Natural callback-array extent controls

Eight independently compiled controls varied the trailing null entry of each of the initializer, update, and hit callback arrays. Four complete read-only contributions match the original at `0x00573178`, with all 57 callback relocations independently bound. The suffix digits in the table denote the presence of an additional trailing null entry in those three arrays, respectively.

| Control | Complete bytes | Auxiliary table | Origin vector |
|---|---:|---:|---:|
| `010` | 264 | `0x005731F8` | `0x00573274` |
| `011` | 268 | `0x005731F8` | `0x00573278` |
| `110` | 264 | `0x005731FC` | `0x00573274` |
| `111` | 268 | `0x005731FC` | `0x00573278` |

All four locate the update and hit prefixes at the same native addresses. The following nonzero diagnostic string begins at `0x00573284`, but the intervening zero words alone do not establish object ownership or extent. Matching the complete producer contribution still does not independently select either zero-only symbol. In particular, a consumer's compared relocation field cannot decide the producer layout. Keep the original initializer source and its nonexact status unchanged rather than adding unsupported terminal entries to the production arrays.

Controls, objects, receipts and the independent symbol/extent results are under `.analysis/gptweb-last-origin-exact/shot/` and `build/gptweb-last-origin-exact/shot/` (`readonly-controls.json`).

## Resolution (2026-12-14)

Strict relocation drafting showed that the maintained source used 1.6f in
the non-reduced branch, while the native field at +0x970/+0x97E reads
0x0056F798, whose bytes are 1.1f (`3F8CCCCD`). The earlier diagnostic binder
had mapped `__real@3fcccccd` onto that address. The source now uses 1.1f,
whose `__real@3f8ccccd` binding to 0x0056F798 already exists in five exact
units.

The auxiliary table is placed by the PlayerShot rdata layout: every callback
table is followed by one zero word, so the init table (0x573178, 33 words)
ends at 0x5731FC, the one-word auxiliary table ends at the update table
(0x573200, 18 words), and the hit table (0x573248, 12 words) ends at the
shared origin at 0x573278. The origin is already bound by the exact beam
callback unit. `PlayerInf::shot_animation_file` compiles to the same 17 bytes
as the folded getter at 0x0041CAF0.
