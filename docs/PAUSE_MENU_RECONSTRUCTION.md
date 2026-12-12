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
byte and four switch entries (396 bytes, 28 relocations). The 39-byte
substate change, 94-byte mode change and 22-byte GameController timer
accessor also match their complete bodies. Menu dispatch and menu entry
are distinct callees (`0x004E2260`, `0x004E5D60`); their implementations
are not covered by this replay. The `GameController.hpp` include closure
passed 112 strict units in 33 providers. The Enemy dispatcher’s separate
read-only and EH contributions still match.

```sh
nice -n 15 scripts/repo-python scripts/replay-exact-units.py --source src/PauseInfUpdate.cpp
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

Start source recovery with states 0–5 (`0x004E22A5`–`0x004E2865`,
1,473 bytes and 55 calls). Preserve restart-dependent exclusions and
continue-count checks. State 0 sends event 5 directly to three returned
child-handle temporaries (`0x79`, `0x7F`, `0x8A`, all ordinal zero).
States 2–5 branch to a common case exit after the timer and flag-clear
checks. The normal (`0x93`) animation arm precedes the practice/nonzero
session (`0x94`) arm physically, despite Ghidra presenting it second.
Both use the same live `front_file` member and re-read the main cursor
before the shared narrow event calculation.

The 122-byte exclusion at `0x004E1AB0` matches the unsigned
`Cursor::exclude` at `0x0051D810` outside the three call fields. Only the
first containment call differs: `0x004E1C30` uses its own 104-byte
algorithm instance, which matches `0x00469FC0` after rebasing all four
calls. The outer relocation must still resolve to the actual Pause copy,
not the Title copy. Private listings, the full table map and ordered
call sites are in `.analysis/gpt62-front-result/`.
