# StoneYellowMarisa2Inf option and phase protocol

The complete Yellow Marisa second-variant phase update at `0x00537730`
reproduces 726 bytes, and its option updater at `0x00537AA0` reproduces 513.
Both concrete owners use the shared C++ implementations in
`YellowStoneSecondPhase.hpp` and `YellowStoneSecondOptions.hpp`. Each remains
a direct Weapon subclass, with its own local closure type and global arrays.
The small inclusion parameters select that actual owner and storage; they
introduce no alternate matching implementation.

## Native owner and behavior

The factory at `0x005381B0` carries the original
`weaponyellow2_m.cpp:81 StoneYellowMarisa2Inf` diagnostic. Allocation at
`0x005370A0` requests 0x5C bytes. The 63-byte constructor at `0x00537130`
calls Weapon directly, writes vtable `0x00576558`, constructs Timers at
+0x38/+0x48 and clears the signed counter at +0x58. Slot 21 of its thirty-slot
vtable selects the phase update. Original closure RTTI names it OnStoneAttack.

The phase and option algorithms agree with the accepted
[Yellow Reimu2 protocol](STONE_YELLOW_REIMU2_RECONSTRUCTION.md). They copy each
option's previous position, create missing effect-8 handles at the Player's
current position, set scale (32, 1), and position the effects at the options.
The signed cancellation counter decrements per visited option. Phase uses
filtered radius-8 Bullet cancellation, doubles the resulting count and
cancels nearby Lasers; the callback fires `stone_id * 20 + 15` and returns an
integer one. Option update uses radius 2 and limit 99,999, then retires the
remaining animation and damage handles through slot four. Phase preserves
the progress ratio, expiration return and common Timer-decrement tail.

Independent cleanup at `0x00537530` iterates four animation handles from
`0x005C69A8` and four damage handles from `0x005C69BC`. Its end helper at
`0x00421970` returns base +0x10. Reset at `0x00537490` fills those arrays,
resets the separate handle at `0x005C69B8`, and explicitly clears the counter.
The source declares the two arrays externally; storage initialization remains
outside these units.

## Independent callback and compiler evidence

The original phase-local closure descriptor is `0x005B3F40`; its full native
name contains `OnStoneAttack@StoneYellowMarisa2Inf@@UAEHXZ`. The instantiated
callable descriptor at `0x005B6408` ends in `HAAVFVector`, establishing the
integer result and writable vector reference. The unique descriptor, RTTI
locator and six-slot callable table identify this closure independently of
any call field in the phase function.

The same scoped out-of-line utility recipe used for Reimu2 reproduces the
102-byte std::function constructor at `0x00536E60`, the 90-byte reset at
`0x00536FE0`, three complete 53-byte implementation constructors at
`0x00536E20`, and all six virtual contributions. Copy is 47 bytes, Move is
104 code bytes plus five owned INT3 bytes, dispatch is 41, type lookup is 16,
Get is 26 and Delete is 35. Complete comparison includes those five INT3
bytes. The constructor's 13-byte cleanup contribution at `0x00567C80`,
29-byte handler at `0x00567C8D` and 44-byte metadata record at `0x005A9854`
are physically shared with Reimu2 and independently reproduce both metadata
relocations. These support comparisons add no authored credit.

The complete 75-byte authored callback also folds to the existing Reimu2
physical owner at `0x00535C50`. It receives no duplicate unit or byte credit.
The separate Marisa RTTI and producer remain distinct even though this body
and the 41-byte call dispatcher fold to existing physical functions.

## Exact comparison and affected scope

Locked MSVC 19.44.35211 x86 C++20 with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc` reproduces both gameplay bodies. Only Phase force
includes `config/msvc-out-of-line-utility.hpp`, retaining stock STL bodies
while disabling their newer forwarding intrinsic annotation. The complete
726/513-byte bodies contain 220/161 instructions and 42/32 relocation fields.
The otherwise unreachable jump at `0x0053776B` is retained. No following
inter-function padding is omitted from either emitted contribution.

The shared-body extraction changes two existing Reimu2 providers containing
six canonical units. The two new Marisa providers add two units. Validation
is limited to these eight units in four fresh providers; other shared ABI
headers and compiler profiles are unchanged. Full runtime contribution
comparison also checks both existing providers against their captured
preimages. All other canonical object/receipt pairs and the target retain
their hashes. Neither six nonexact frontiers nor the previously completed
large shared-header closure require rebuilding for this scope.

Evidence is `.analysis/gpt61-yellow-marisa/`: attested factory/owner/native
queries, `private-proof.log`, `canonical-proof.log`, `replay.log`,
`products-check.log`, captured affected units and protected hashes. Canonical
outputs are `build/gpt61-yellow-marisa/Phase.obj` and `Options.obj`. Factory,
allocation, constructor and other gameplay methods are still open.
