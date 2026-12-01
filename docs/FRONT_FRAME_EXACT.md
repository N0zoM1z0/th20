# Front frame update

`FrontInf::update()` at `0x004B2C90` reproduces the complete 6,073-byte native
frame member: 1,496 instruction heads and 256 independently bound relocation
fields. Fourteen supporting native heads add 606 bytes. The fifteen new units
contain 6,679 bytes, 1,716 heads and 268 relocation fields. The parent,
transition reset, Enemy HUD suppression and Dialogue update add 6,307 authored
bytes; primitive accessors and forwarders retain unknown origins.

## Frame behavior and actual storage

The transition timer advances separately for flag bit 8 and flag field 11.
State one waits until frame 90, converts the remaining float counter into the
integer total, and requests the original periodic and completion sounds.
The deadline cancels handle `+0x118`, resets the timer and clears the state.
The spell-result marker is cleared only after its animation handle expires.

The two words at Front `+0x88` are borrowed `Animation*` slots. The complete
producer at `0x004B5BB0` passes each slot to AnimationFile spawning, stores the
returned handles separately at `+0x48`, and operates on the resulting Animation
objects. The frame uses those pointers for visibility, events and digit
sprites. This corroborates their type independently of the frame's reads.
The existing `NativePointerArray` keeps separate initialization of the first
slot and the remaining slots, as in the seven-pointer arrays.
Front's full 883-byte constructor and all fourteen existing HudGauge provider
units remain exact. Its size, alignment, following members and pointer offsets
are unchanged.

The digit display preserves repeated Card, Player and EnemyController queries,
the two flag-field transitions, separate Animation observations, signed division
and remainder, and the original interrupt/sound thresholds. The sprite switch
uses Animation's previous-file index at `+0x18`; it queries that file twice and
passes the original Animation pointer to the existing sprite application.
It does not use the sibling `+0x1C` file getter. The 29-byte file forwarder
returns the integer result of sprite application; a void declaration emits an
extra NOP and fails the complete contribution.

Two boss panels update their health ratios, smooth increases by `0.025f`, and
create seven handles in the original call order. Position is copied as a whole
Vector3 before scaling its X/Y lanes. Each marker snapshots its current
fraction before the angle calculation, rotates an offset, adds the center and
updates its animation. The 80/96 distance thresholds retain their hysteresis
and opposite animation events. Null or hidden bosses retire their seven
handles through the original early exits.

The final indicator observes signed **phase health at EnemyHealth `+0x08`**.
The whole shared 17-byte getter establishes that offset; the distinct `+0x10`
threshold getter is a different physical head. Card activity selects
2000/1000/400 or 700/400/200 thresholds. Horizontal separation controls alpha
through the original float-to-double comparison and byte narrowing. Original
offscreen tests and the final Front timer advance remain intact.

Dialogue's 53-byte wrapper returns a full integer one when its interpreter
finishes. Otherwise it advances the actual `+0x04` Timer and returns zero.
The parent tests EAX and releases the real Dialogue through the already exact
allocator template. The decompiler's bool prototype would change this ABI.
Enemy HUD suppression, in contrast, returns bool through AL; its flag-5 and
flag-zero indicator predicates return full integer ternaries.

## Complete comparison and reusable observations

The locked target is the Japanese TH20 v1.00a Steamless executable. New code
uses MSVC 19.44.35211 with `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. Existing providers retain their captured profiles.

Attested Ghidra exports are under `.analysis/gpt61-front-frame/`:
`update.asm`, `update.c`, `support.asm`, `support-extra.asm`, `interfaces-1.c`,
`producer.c` and `constant-xrefs.txt`. `prove_frame.py` compares whole COFF
contributions, checks every exported instruction boundary and internal branch,
and requires the complete native HIGHLOW set. Separate complete support
bodies, existing canonical roles, unique literal storage and independent data
consumers bind relocations. The two health observations, pointer-slot indexing
and allocator release share existing physical heads and add no duplicate
credit.

A plain two-pointer `std::array` changes the constructor's initialization
sequence. Keeping the already established pointer-array representation retains
the entire old provider. The first frame candidate had 6,068 bytes. Whole-vector
copying, early loop exits, comparison operand order and floating-point grouping
removed its structural differences. The remaining 6,057-byte candidate read
the marker fraction during the arithmetic expression; a meaningful `const
float fraction` snapshot reproduces the native earlier read and complete
6,073-byte contribution. These observations apply to this compiler/profile
and owner scope.

Eight changed public headers and two existing implementation files select
954 old units in 303 providers. **969/969 affected-only canonical comparisons
pass from 305 fresh providers.** All 303 old providers retain their complete
runtime sections and relocation roles, without semantic aliases. All eight
affected frontier candidates retain their prior complete code/roles and remain
nonexact. The target, 714 unaffected canonical files and sixteen prior frontier
files retain their hashes. Replay evidence is `replay.log`; the new-unit proof
is `canonical-proof.log`. Complete old runtime-section/relocation
comparison is `products-check.log` and `runtime-differences.json`. Known
nonexact consumers are checked in `frontier-recheck.log`. The complete Game
load/default-array proof is `loading-proof.log`. The unchanged Stage table
reuses its existing proof.

Implementation changes require the affected source filters and
`prove_frame.py --canonical`. Shared-header changes expand through captured
include closures. Front's [two draw members](FRONT_DRAW_EXACT.md) and
[enable protocol](FRONT_ENABLE_EXACT.md) are now accepted. The 230-byte
boss-profile marker helper and Dialogue interpreter retain reviewed interfaces.
The start/clear spell methods still use their existing borrowed Front views,
now corroborated by the real pointer pair.
