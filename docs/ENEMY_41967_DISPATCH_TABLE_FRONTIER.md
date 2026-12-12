# Enemy ECL opcode root: native selector range and final missing routes

The 41,967-byte `EnemyState::execute_opcode` at `0x0048C010` is an authored
game body. The independently exact 25-byte virtual wrapper at `0x004969E0`
adjusts the Enemy receiver by `0x88` and calls the dispatcher from
`0x004969F0`. The body ends with the return at `0x004963FE`. Its primary
pointer table begins at `0x00496400` and runs for 174 four-byte HIGHLOW
entries; the 704 selector bytes immediately follow it at `0x004966B8`.

The native entry calls `EclManager::current_instruction` at `0x00499310`,
sign-extends the opcode word at packet offset four, subtracts 300 and
takes the default exit if the unsigned offset is greater than 703. This
rules out the previously inferred aliases below 300. The selector maps
224 opcode values to active bodies; the other 480 values map to the
return-zero slot, including the reserved 569. A source route now exists
for each active selector value. This only establishes routing coverage;
several cases still call separate source fragments rather than forming the
original inline switch.

| Opcode | Selector and extent | Recovered route |
| --- | --- | --- |
| 613 | 131, `0x00493EEF`, 80 bytes | Bullet cancel-all mode 0, followed by a fresh Context lookup for Laser cancel-all mode 1 with argument 0. |
| 615 | 133, `0x0049535E`, 175 bytes | Read radius first, then cancel nearby Bullets and Lasers. The two controller lookups and live center references stay independent. The arguments agree with 616, but the original has distinct bodies and stack homes. |
| 1001 | 170, `0x0049629B`, 186 bytes | Capture the Stone controller, read operand zero, pass the current Enemy handle to the 69-byte record append wrapper, set flag 30, then read operand zero again before replacing the low two bits of the next flag word. |

A locked MSVC x86 probe of the root confirms the manager call and unsigned
range guard, all four ordered controller call roles for 613, all seven for
615, and the four implemented external call roles for 1001. The native
26-byte handle-by-value getter at `0x00498F70` is still represented by
a typed local copy at its call site. The 1,847-byte Stone record initializer
is still a separate source-open dependency. The first split-root build was a
2,832-byte COFF contribution, not a candidate for exact credit yet; it
does not reproduce the inline body, owned tables or stack/EH shape.

Private evidence: `.analysis/gpt62-enemy-dispatch/`. The attested Ghidra
listing establishes the entry guard. The locked PE independently supplies
the three case extents, their ordered calls and the primary table evidence.
Only the root was compiled; there are no configured exact consumers of a
changed shared input. The historical portable host no longer builds against
the current native headers and is not a checkpoint gate.

## Inline movement cases 412 and 413

The 1,671-byte shared branch at `0x0048FF91` now lives in the root instead of
the movement helper. It keeps three independent movement-vector accesses,
uses the real Player position accessor, and passes the two components of
native start/end vectors to the heading and speed interpolation setters.
The two duration reads stay distinct. The second mode write still targets
heading and leaves the speed curve's mode unchanged.

Both changed providers compile with the pinned ordinary MSVC profile. The
root emits all 44 original ordered direct call roles for this branch.
The previously unbound size call at `0x0049CB60` is independently
identified by its receiver at EnemyState+0x158 and element stride 0x184;
the emitted `vector<EnemyMovement>::size` is 41/41 bytes with no relocations.
It is support code, not additional game credit. The parent contribution
is now 4,316 bytes. The complete native frame and the duplicate mode-7
endpoint branches still differ; neither the parent nor this inline range
is exact. No configured exact unit was affected.

## Inline elliptic movement cases 421 and 423

The separate 1,489-byte body at `0x0048F9C0` now lives in the root, not in
the 409/411 orbit helper. It builds separate start/end pairs for angular
speed, orbit radius/radial speed, and ellipse orientation/axis ratio.
Missing operands use the native double threshold at `0x0056FF88`.
Both integer operands are still read before any duration test. Nonpositive
duration stops all three curves. Otherwise, the three interpolation
setups leave their current values alone and reset their timers.

The two Vector2 tangent setters (30 bytes each) and reset (25 bytes) are
now canonical exact from a fresh `Interpolation.cpp` object. The native
case calls each method on both the +0x104 and +0x144 receivers; the reset
relocation independently targets the accepted integer Timer assignment.
The new root and remaining movement helper compile. The root holds 50
of the branch's 59 ordered native call roles; the other roles are eight
Motion getter calls and the position refresh wrapper. The root uses local
zero tangents in place of the native read-only pair at `0x0056FEAC`.
There is no inline-range exact credit. Only the three new interpolation
units needed canonical replay.

The missing Motion methods have a private ordinary-COFF proof under
`.analysis/gpt62-enemy-dispatch/motion-stage/`. The four getters, mode-4
predicate and 57-byte position refresh match; the ellipse-angle getter's
`noexcept` boundary supplies the native EH frame, 5-byte INT3 tail, and
shared flags-5 handler and FuncInfo. The position refresh is not
`Motion::update_position`: it copies position to velocity first in mode
4 and then calls that existing method. Install these declarations together
after replaying the actual `Motion.hpp` include closure, then bind the
remaining calls in 421/423 and the adjacent orbit branch.
