# PauseInf menu owner and dispatch boundaries

The 10,889-byte function at `0x004E2260` is `PauseInf::update_menu`, not a
`FrontInf` member. The `game/pause.cpp:238 PauseInf` allocation at
`0x004E6B80` constructs the object with vtable `0x005724A0`. Registration
at `0x004E5980` hands the same receiver to the callback at `0x004E6520`,
which calls `PauseInf::update` at `0x004E20D0`. That routine calls the
large menu member in outer modes 1–3, without a receiver adjustment.
The older [result-state review](ORIGIN_FRONT_RESULT_STATE_REVIEW.md)
records nearby calls and operands but did not resolve this owner.

`src/PauseInf.hpp` uses the constructor, destructor and menu accesses to
lay out the `0x2D8`-byte object. The two timers at `+0x10/+0x20` and two
cursors at `+0x30/+0x7C` are embedded owners. The two main animation handles
are at `+0xC8/+0xCC`. Outer mode is `+0xD0`, with its previous value at
`+0xD4`; the menu dispatch reads `+0xD8`. Keep the two resets distinct:
changing substate resets the first timer, while changing mode resets both
and clears the main cursor exclusions.

## Exact entry and state transitions

`src/PauseInfUpdate.cpp` compares against the locked Steamless PE with
MSVC 19.44 x86. `pause_update` matches 379 body bytes plus one alignment
byte and four switch entries (396 bytes, 28 relocations). The 39-byte substate change, 94-byte mode change, 22-byte GameController
timer accessor, and 77-byte result exit also match their complete bodies.
The result exit calls the Session clock capture, cancels the two original
handles, then restores the saved clock scalar. The three animation-event
bridges in `src/PauseAnimationEvents.cpp` each match all 22 bytes. Events
5 and 6 go to the pool interrupt; event 3 uses the descendant VM pass.
The wrappers take the handle address in ECX, including the temporary child
handles returned by the existing lookup. This leaves `AnimationHandle.hpp`
and its wider replay closure unchanged.

```sh
nice -n 15 scripts/repo-python scripts/replay-exact-units.py \
  --source src/PauseInfUpdate.cpp --source src/PauseAnimationEvents.cpp
```

## Large menu contribution

The large body is `0x004E2260` through `0x004E4CE8` inclusive. Its complete
contribution ends before `0x004E4D50`: a three-byte NOP follows the body,
then 19 substate pointers at `0x004E4CEC` and six cursor pointers at
`0x004E4D38`. The nested switch reads the main cursor after input-driven
navigation and uses it as an unsigned index bounded by 5. Both tables'
25 pointers land on instruction heads and carry PE HIGHLOW relocations.

The primary table has 13 distinct destinations, including the shared
exit for 13 and 17. Cases 2–5, 7/9 and 12/15 share physical entries.
Cases 11 and 12 must remain in native physical order (12/15 precede 11).
The complete 10,992-byte contribution has 164 HIGHLOW fields and 380
direct call sites. An independent PE decode matches all 2,538 Ghidra-listed
heads and finds four further unreachable jumps at `0x004E2DB1`,
`0x004E3070`, `0x004E3136` and `0x004E3D03`. Recover these from natural
switch and branch structure; do not trim the gaps. The prologue is a
plain `/GS` frame without an EH registration, so the cookie check also
belongs to the body comparison.

## Strict replay and source choices

`src/PauseInfMenu.cpp` is canonical exact as `pause_update_menu` under
locked MSVC `/Od /Ob0 /GS /Gy /EHsc`. It matches 10,889 body bytes and
all 10,992 contribution bytes, including both tables, after 544 relocations.
The control-flow check aligns all 2,542 instruction heads and 254 direct
branch destinations. The comparator checks the string payloads; the three
generated float sections match the native words for 32, 52 and 76.

```sh
nice -n 15 scripts/repo-python scripts/build.py --unit pause_update_menu
scripts/repo-python scripts/compare-coff-function.py --unit pause_update_menu
```

State 16 needs the SDK's actual `D3DXVECTOR3` local. The project vector
emits the same 54-byte constructor but leaves `this` at `EBP-0x88` and
the vector near the bottom of the frame. The SDK vector belongs at
`EBP-0x90`; it puts `this` at the native `EBP-0x94` and removes all 738
remaining displacement differences. The existing option factory accepts
the corresponding three-float view without changing its provider. The
`/Ob1` probe instead inlined five replay-slot array lookups; `/Ob0`
preserves their native calls.

Two cross-case paths share the already-initialized result and resume
blocks rather than calling extracted helpers. The replay filename buffers
are narrow 64-byte arrays, and the 25 pointers are indexed through
`std::array`. The global at `0x005C60FC` and replay slots refer to the
same replay task type: both factories allocate through `0x00507100`,
and the destructor compares and clears that global. Reuse the
`ReplayRecord` and `load_replay` interfaces; the save and session-capture
methods return an integer status.

The 122-byte exclusion at `0x004E1AB0` matches the unsigned
`Cursor::exclude` at `0x0051D810` outside the three call fields. The first
containment call uses the Pause copy at `0x004E1C30`. Bind root callers to
the actual Pause copy, not the Title copy. Cursor grid navigation uses
the in-place operators; their emission avoids the extra receiver capture
from ordinary named calls.

The root, cursor, and accessors passed 26 strict comparisons across three
providers. The shared-header closure passed a further 1,110 comparisons in
305 providers. Installed products re-attest the Enemy dispatcher, Bullet
interpreter and Animation VM; the Enemy and Bullet disjoint data and EH
contributions remain exact. Evidence is in
`.analysis/gpt62-front-result/integration/`.

The progress calls in the result exit read and increment the stone inventory,
not the Session's continue count: `0x004BD610` reads metadata at `+0x168`,
`0x004BCF60` saturates the selected count at nine, and `0x004BDDC0` appends
the reward flag and marks the checked metadata array at `+0xE8`. These
callees still need their own source and lock-cleanup comparisons.
