# StoneBlueReimu2Inf phase update

The complete 493-byte method at `0x005307E0` is the blue second-variant
Reimu weapon's phase update. It returns one immediately when the remaining
Timer is at most zero. Otherwise it restores animation flag zero, updates
PlayerRecord progress, follows the Player's Y coordinate, moves the animation,
and cancels Bullets then Lasers inside the same rectangle. It decrements the
Timer and returns zero after the active path.

The diagnostic factory at `0x00530AE0` identifies StoneBlueReimu2Inf. Its
allocation at `0x00530610` requests 0x40 bytes. The 53-byte constructor at
`0x005306A0` calls the accepted Weapon constructor directly, installs the
derived vptr, constructs AnimationHandle +0x38 and zeroes float +0x3C. The
thirty-slot table at `0x00575958` assigns slot 21 to this update. Twelve slots
differ from the base table: reset, three shooting methods, two option offsets,
passive initialization, script variant and four phase methods. The maintained
derived declaration preserves those overrides. Only update_phase gains a
source definition and exact credit here; factories and other methods remain
separate work.

The active path sets progress to `clamped_field_50 * remaining / duration`.
Its target Y is `max(Player.y + 8, 224)`, retaining the original unordered
comparison behavior. The stored Y moves toward that target by 0.04. The
animation receives `(0, Y, 0)` through the actual 26-byte
AnimationHandle::set_position_forward bridge. The cancellation center then
adds 112 to Y; dimensions are `(384, 224, 0)`, angle zero and both integer
arguments zero. Directly calling set_position produces the same ordinary
instructions but the wrong relocation destination; that first attempt was
rejected by the complete comparison.

The shared cdecl duration query at `0x00534260` is independently reviewed as
a complete 74-byte calculation using two primary PlayerRecord queries and
integer percentage arithmetic. Attested references include multiple other
callers outside this parent; the separate complete update at `0x00535260`
uses its result as the same progress denominator. Its source remains missing.
The 0.04 float is uniquely located by its four-byte representation in target
read-only data. The 112 float at `0x0056F090` is independently read by several
other functions, including MULSS at `0x00461FF8`; a second unaligned byte
coincidence at `0x005A4312` does not select the binding. Other callees and
constant bindings reuse existing canonical evidence.

Locked MSVC 19.44.35211 x86 C++20 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc` reproduces all 493 bytes and 27 relocations. All 147
instruction heads and branch destinations are retained. Ghidra's inferred
body omits the unreachable jump at `0x00530818` to the common Timer decrement;
the natural if/else structure emits it. The following three INT3 bytes lead
to the separate entry at `0x005309D0` and are outside this code contribution.
The provider emits no extra runtime functions or vtable contribution.

Evidence is `.analysis/gpt61-weapon-concrete/`: `blue2-native.asm`,
`blue2-owner.txt`, `phase-xrefs.txt`, `phase-anchor-native.asm`, their attested
query logs, `blue2-proof.log`, `blue2-canonical-build.log` and
`blue2-replay.log`. The canonical pair is
`build/gpt61-weapon-concrete/Blue2Phase.obj`. Both new source files have no
previous consumers; the fresh canonical comparison covers this one provider
and one unit. Existing providers reuse their passing evidence.
