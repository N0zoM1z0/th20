# WeaponStone frame update and observed flag width

WeaponStoneInfo::update_main at `0x00532B20` now matches all 1,018 native bytes
and 49 independently bound relocations. It preserves the Game/Front gates,
phase transitions, aura lifetime, mode-dependent radial cancellation, four
weapon virtual updates and frame Timer tick.

## Natural control flow and argument evaluation

The active Game/Front gate encloses the frame work. The dialogue cleanup is
the following alternative, and both paths share the final return of one.
Phase-2 failure and successful phase-1 completion join the same animation,
phase, effect and record cleanup through one meaningful label.

The cancellation policy is one mutable boolean. A conditional boolean
initializer selects false for modes 5/7 and true otherwise. The compiler
emits the native one-byte selection temporary and one-byte policy variable;
no separate source copy is retained just to occupy that storage. Mode 6 may
later disable the same policy after phase completion.

Direct controller calls express both radial-cancellation requests. Under the
locked compiler, radius is captured before the live Player-position lookup,
as in the native code. The former explicit receiver/position locals delayed
the radius read and omitted those two real argument temporaries. The final
source reproduces the native `0x48` frame through actual evaluation order.

## Game flag return protocol

The native bit-6 helper at `0x00534300` still has the same 26-byte body: load
the flag word at GameController `+E8`, shift by six and mask to one. That body
alone cannot distinguish a byte return from a word return.

The bounded attested caller query finds one caller, this frame. Immediately
after its call at `0x00532B38`, native code executes `MOVZX EAX,AL`. The
maintained declaration and definition now return `std::uint8_t`, reproducing
that observed consumption while preserving all 26 callee bytes. This is a
coherent byte-return interface for the reviewed protocol, rather than proof
of the original source's typedef spelling. The getter keeps its existing
physical unit and pending primitive origin, with no new authored credit.

## Complete extent and scoped validation

The full extent contains 316 instructions and eleven PE HIGHLOW fields.
Ghidra lists the 315 reachable heads. Complete independent decoding also
covers the unreachable five-byte jump at `0x00532C52`, which branches to the
shared completion at `0x00532D59`. The source compiler emits it naturally.
All branch destinations are instruction heads, and a reachability walk agrees
with the attested listing. All 1,018 bytes, including that jump, are compared.

The GameController.hpp return declaration selects 96 existing units in
24 providers from captured includes. The scoped replay passes 97 units in
25 fresh providers, including the new frame unit. Every old runtime byte and
role is unchanged after accounting for the bit-6 return-type symbol alone.
The target and 1,316 unaffected canonical files retain their hashes.
Dialogue and VM are the only affected existing frontier providers; their
complete candidates and runtime contributions remain unchanged. Four valid
unchanged closures reuse their evidence. No whole-graph replay is used.

The earlier 1,008-byte note is stale: the current unmodified public baseline
emits 1,023 bytes. A first structured private candidate had the native length
but a `0x44` frame, integer logical-expression temporary, extra jumps and
different radius evaluation. Complete comparison rejected it. The refined
source matches all code and relocations.

Evidence is `.analysis/gpt61-weapon-stone-frame/`: attested `native.asm`,
`full-range.asm`, `flag6-callers.txt`, private/canonical proof logs, replay.log,
products-check.log, frontier-recheck.log and retained source/object baselines.
`baseline-inputs/` retains 36 local headers at the original baseline receipt's
hashes; `narrow-inputs/` retains the separate private ABI hypothesis. Historical
receipts are unchanged. The frame profile is locked MSVC 19.44.35211 x86
C++20 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`; the existing
getter retains its `/GS-` profile.
