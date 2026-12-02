# PlayerShot following-beam frame

Natural C++ reproduces the complete 1,534-byte callback at `0x00501F50`,
including all 79 independently resolved relocations. The raw native range
contains 433 instructions; Ghidra's listing omits ten unreachable jumps.
The source retains them naturally through its shared retirement label.
All 1,135 affected configured comparisons pass in 335 fresh providers.
Fifteen authored roots add 2,362 exact bytes; the generic Motion utility's
origin remains under review.

## Position, angle and damage

The beam follows the Option's previous fixed position, or the Player when
there is no Option. It updates Motion position, adds the SHT XY offset and
copies the current Angle. When the absolute normalized difference exceeds
0.001, the next Angle is `(desired-current)*0.4+current`; otherwise it assigns
the desired Angle. The actual Angle operators preserve their normalization.
Changing the comparison to `<=` and swapping arms alters unordered behavior
and the native instruction order.

State 2 returns before sound, length and DamageRegion updates. Otherwise the callback
updates effect 20's pan from the current Player x coordinate. Length below
512 grows by 18 and updates the live DamageRegion. Its center is the anchor
plus a polar offset of half the beam length, with z reset to zero. The live
animation receives both width and length/512. Damage position, SHT damage
and both Motion/Angle direction fields are updated through their native APIs.

The +0xA4 hit marker and +0xA8 interrupt latch restore animation mode 3 after
a frame without a hit. State 1 retires on inactive firing, Player states 2
or 4, controller flag 0, dialogue, missing EnemyController, the signed SHT
beam lifetime, absence of a suitable Option beam record, or WeaponStone's
suppression byte. Retirement releases the DamageRegion, changes state to 2,
interrupts the animation, clears the group count and cancels effect 20.
The hit marker resets on the common completion path.

## Interfaces and complete contributions

| Native head | Role | Bytes |
| --- | --- | ---: |
| `0x00501F50` | Following-beam frame | 1,534 |
| `0x00466FB0` | Option previous fixed position | 17 |
| `0x00506140` | Option slot index | 20 |
| `0x005064B0` | Shot animation-handle value | 27 |
| `0x00506010` | Motion position addition | 26 |
| `0x00470B20` | DamageRegion length | 26 |
| `0x00506C80` | DamageRegion Motion and Angle direction | 66 |
| `0x00506E40` | Animation beam fraction and flag | 47 |
| `0x00506880` | Controller flag 0 | 23 |
| `0x00506BF0` | Group-count update | 43 |
| `0x00534210` | Focus-selected weapon script index | 77 |
| `0x00506950` | WeaponStone suppression byte | 18 |
| `0x005068A0` | SHT beam-record search | 78 |
| `0x00429060` | DirectSound channel pan | 48 |
| `0x00429090` | World-x pan conversion | 83 |
| `0x00428890` | Sound-effect cancellation | 255 |

Fifteen game-specific roots total 2,362 bytes. The generic 26-byte Motion
utility matches with origin still under review. Five complete std::array
aliases keep their established physical owners and add no duplicate credit.

The weapon selector returns full EAX from virtual slot 25 of the focused or
unfocused weapon, despite Ghidra's void inference. The SHT search returns a
boolean in AL, as observed by the caller. It walks 0x78-byte records until a
negative interval, matching anchor low bits and kind 2.

The group setter's three native callers are at `0x0050251F`, `0x005029EF`
and `0x00505158`. They pass index, count and a final zero word. The callee
reads the first two words, stores count in the real uint32 array and uses
RET 12. Source preserves three stack words and leaves the ignored last
parameter unnamed. Its historical spelling is unknown; the former two-argument
uint64 declaration remains a private hypothesis, rather than the public ABI.

The Shot +0x4C callback's second argument is now a nullable `const Vector2*`,
corroborated by the [beam-hit callback and query caller](PLAYER_SHOT_BEAM_HIT_FRONTIER.md).
Its 16-byte stack contract is unchanged. The SHT +0x3C word is named
`beam_lifetime` with its observed signed comparisons.

## Independent anchors and validation scope

The 18.0 growth constant at `0x00572644` is independently read by an ADDSS
at `0x00520F59`; the other identical word at `0x0056C77C` has no Ghidra
references. The 512.0 limit at `0x0056F114` is independently loaded and
passed as a float by the Hit controller at `0x00478905`. The 1000.0 pan
scale and 192.0 range are unique rdata literals. These bindings come from
other native consumers or complete data values, not the compared frame's
target fields. The pan calculation preserves integer conversion before
channel lookup. Sound cancellation uses the actual 12-entry request range,
negative sentinel, replacement count -1 and 90-channel stop path.

The locked profile is MSVC 19.44.35211 x86, C++20, `/Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc`. Each contribution is compared in full,
including all relocation addends and PE HIGHLOW fields. The frame has 68
relative calls and eleven absolute relocations. Its complete source pattern
and independent bindings also resolve uniquely to this native entry, giving
the callback table a compiled member identity. This batch has no
owned tables or additional alignment contribution.

Source owners are `PlayerShotFollowBeam.cpp`, `PlayerShotBeamInterfaces.cpp`
and `SoundEffectBeam.cpp`. The eight changed headers' captured include closure
contains 1,119 old units in 332 providers; sixteen new units use three new
providers. All seven established nonexact context/state-frame consumers were
rebuilt separately. Complete runtime bytes and relocation roles remain
unchanged in all 332 old providers and all seven frontiers; the three new
providers retain their complete successful private runtime. The target and
760 unaffected canonical/frontier/private files retain their hashes.

Private evidence is `.analysis/gpt61-shot-frame/`: complete native/interface
queries, `inputs/`, `public-before/`, `private-proof.log`, `control-flow.txt`, independent float
consumers and group-setter caller/site queries. `affected-replay.log`,
`new-replay.log`, the canonical proof and complete runtime conservation check
record the public validation. The 2,949-byte live-shot initializer and
1,652-byte beam-hit callback remain separate frontiers.
