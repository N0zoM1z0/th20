# Enemy ECL opcode root: reconstruction checkpoints

The dispatcher is now [canonical exact](ENEMY_41967_DISPATCH_STRICT_EXACT.md).
The notes below record the earlier native evidence and incremental source work.

The 41,967-byte `EnemyState::execute_opcode` at `0x0048C010` is an authored
game body. The independently exact 25-byte virtual wrapper at `0x004969E0`
adjusts the Enemy receiver by `0x88` and calls the dispatcher from
`0x004969F0`. The body ends with the return at `0x004963FE`. Its primary
pointer table begins at `0x00496400` and runs for 174 four-byte HIGHLOW
entries; the 704 selector bytes immediately follow it at `0x004966B8`.
Four secondary tables follow the selector, ending at `0x004969D8`.
The native contribution through those tables spans 43,464 bytes.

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
26-byte handle-by-value getter at `0x00498F70` was initially represented by
a local copy and is now exact (see below). The 1,847-byte Stone record initializer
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
The root now emits all 59 ordered original calls. It still constructs a
local zero vector instead of borrowing the read-only pair at `0x0056FEAC`;
the original stack layout and whole-case code shape are not established.

The four Motion getters, mode-4 predicate and position refresh are
canonical exact, adding 218 authored bytes. The ellipse-angle getter's
`noexcept` boundary supplies the native EH frame and five INT3 bytes.
The same actual object matches the folded 29-byte flags-5 handler and
36-byte FuncInfo without new credit for either. The 57-byte position
refresh first copies position into velocity in mode 4, then calls the
existing `Motion::update_position`. Its five Enemy ECL call sites now use
that method instead of bypassing the wrapper.

The public `Motion.hpp` change replays 674 prior units in 192 serial
compiler objects, selected from captured includes plus the local include
paths of providers without receipts. The fresh staged objects and receipts
were installed unchanged. Bullet, Animation VM and Player state frame
also retain identical emitted code, data and relocation records apart
from object debug and compiler checksum metadata. Private proof:
`.analysis/gpt62-enemy-dispatch/motion-stage/`. No full cold replay was run.

## Inline circular movement cases 408–411

The 493-byte immediate update at `0x0048F023` and the 1,026-byte
interpolation body at `0x0048F210` now occupy separate cases in the root.
408/410 preserve the orbit center if already orbiting and use four
ordered operand reads and the double missing-value threshold. 409/411
prepare the current/target pairs before reading duration and mode;
nonpositive duration stops only the speed and orbit curves.

The pinned compiler output preserves all 17 and 39 ordered native calls
in these cases. As in 421/423, the interpolation body has one additional
local Vector2 constructor in place of the native read-only zero pair.
The growth guard now compares the unsigned slot against size in the
native operand order and branches on `JB` in all four reintegrated
movement bodies. The complete root is 8,176 COFF bytes and remains
nonexact. Two root/helper providers were compiled; no canonical unit
was affected.

## Inline linear heading cases 404–407, 428–431 and 440–443

Four native bodies totaling 2,986 bytes now live in the root, including the
1,286-byte angle/speed branch at `0x0048E376`. The speed-only and positional
movement cases remain separate. For the duration-based branches, operand
zero is read once to decide whether to stop, then again at the actual
`begin` call. Mode 7 uses a signed angle delta and a zero fallback rather
than the ordinary reflected absolute target and current heading. The root
samples the actual heading through `Motion::angle_ref()` and `Angle`'s
float conversion. Both addresses are folded with unrelated types; the
live Motion receiver rules out the DirectInput and clock interpretations.

The locked MSVC build preserves all 11, 28, 9 and 20 direct calls in the
four branches. The two associated EnemyState members are canonical exact:
the 50-byte mirror predicate extracts bit 3 at +0x2CC and returns a bool,
and the 26-byte identifier getter returns the four-byte EnemyHandle
through the hidden result slot. The latter restores the fifth call in
opcode 1001. No new byte credit was assigned to the folded Motion/Angle
heads.

The public `EnemyState.hpp` edit replays 259 prior units in 65 serial
objects. Bullet's rebuilt emitted code, data and relocations remain
identical apart from object metadata. The two new members have their
own strict comparison and add 76 authored bytes. Private proof:
`.analysis/gpt62-enemy-dispatch/state-value-stage/`. The 11,084-byte
split root remains nonexact.

## Inline position interpolation cases 401/403/436/437, 434/435/438/439 and 425/426

These three native bodies total 2,261 bytes. They now configure the
actual `EnemyMotionInterpolation` instance in the root. The first
family sets one shared mode, the second writes the X and Y modes
separately, and 425/426 supplies real tangent vectors and mode 8 without
inserting a duration guard. Relative X/Y arithmetic precedes the ordered
Y-then-X fallback against the native double sentinel. Both zero-tangent
paths borrow the same file-backed 12-byte object at `0x0056FEA0`.

The ordinary COFF root has all 26, 28 and 25 direct calls in native
order. The Enemy curve's start, end and tangent-start setters write
at +0x0C, +0x18 and +0x24. These fold with the ANM curve's end,
tangent-start and tangent-end respectively, not with the same-named
ANM methods. Five folded setters/restarts match individually, with
no duplicate coverage. The distinct end-tangent, shared-mode and
axis-mode members add 122 exact bytes. The shared `EnemyMovement.hpp`
closure passes all 267 prior units in 67 objects. Bullet's separate
emitted code, data and relocations are unchanged beyond object metadata.
Private proof: `.analysis/gpt62-enemy-dispatch/position-curve-stage/`.

## Inline Laser creation cases 702, 703, 713 and 711

The four Laser creation bodies (2,699 native bytes) now live in the
dispatcher in native order. Structured bindings over `writable_shot`
restore both pairs of move/get calls; the pinned build emits all 62
direct call roles in order. The four paths use the native 0.9f position
gate, and types 1 and 3 evaluate the handle before reading the current
Context. The native post-factory result stores on those two paths test
locals initialized to null and never reassigned. They do not write a
VM destination in this executable.

The native unwind map at `0x005AA728` starts with the opcode-600
`ShotMetadata` destructor, then the Laser types 0, 1, 3 and 2. The
16,312-byte rebuilt root has the four Laser funclets in that order,
but not the earlier metadata state or the native frame and tables.
The pinned STL also inlines the internal forwarding call in both pair
getters (8/11 bytes instead of the native 17/20). Their receiver and
outer call order are known; their bodies are not exact.

The scoped check is `scripts/verify-enemy-laser-opcode-source.py --object
build/gpt62-enemy-dispatch/EnemyStateExecuteOpcode.obj`. It reads the PE
directly and rejects the old split root. Only the root and Laser helper
were rebuilt; no configured exact unit consumes the changed inputs.
## Inline shot reset and command construction: 600 and 609–612

Opcode 600 restores the first native unwind action. It resets the
queued parameters with `ShotParameters{}`, move-assigns and destroys a
fresh `ShotMetadata`, and then resets the record's cursor and position
fields without touching `vector_34.z`. The root emits all ten original
direct calls. Its complete 76-byte FuncInfo and unwind map compare
equal after independently resolving all six HIGHLOW fields. The frame
handler and five cleanup funclets still use different stack slots.

The shared 1,457-byte body for 609–612 emits its 29 ordered direct
calls, including ten separate command accesses. The cursor is
`EnemyQueuedRecord+0x30`, not metadata +0x30: the native index load at
`0x004932C8` dereferences the first pair element and the final commit at
`0x00493770` or `0x00493786` uses that same record. The second pair
element only supplies the command vector. Cursor mode and both payload
tests reread the borrowed opcode as the original does, and the record
cursor is committed after all writes that can throw.

The pinned root is now 18,092 COFF bytes. Only the root and the remaining
601 helper were compiled; no configured exact unit was affected.
`verify-enemy-shot-command-opcode-source.py --object` checks the two native
extents and their emitted call order against the locked PE. Private
unwind evidence is in `.analysis/gpt62-enemy-dispatch/shot-inline-eh.log`.
## Inline shot firing: 601

The 593-byte firing case now uses the native `motion_110.position_ref()`
fallback instead of the EnemyState wrapper, then resolves the live
Context's Bullet controller three times around the by-value metadata
copy and firing call. All 16 direct call roles are present, including
the second pair getter and the existing exact 339-byte
`BulletController::fire`. Its canonical comparison still passes.
The emitted 37-byte `shared_ptr<EtamaArgInf>` copy also matches with both
relocations resolved, using the native base initialization and reference
count/copy bodies. It is library code, not new authored credit.

This root-only change emitted 18,656 COFF bytes and affected no
canonical units.

## Inline phase and timeout cases: 514 and 521

The 736-byte phase transition now preserves both special-phase paths
in the root, including repeated Session clamp calls and independently
captured Enemy receivers. In the normal path, operand 1 is read before
capturing the receiver; operands 2 and 0 follow. Both normal phase and
timeout paths borrow their names directly from the packet at +0x20
and +0x18. The six constant-string references and five Session
receivers in the special paths agree with the native order.

`verify-enemy-phase-opcode-source.py --object` confirms 25 and 2
ordered call roles in the 19,432-byte root and rejects the old split
object. The existing phase and Session callees are already exact.
Only the root was rebuilt, with no affected canonical units.

## Inline orbit motion: 418/419 and 420/422

The 312-byte center update and the 630-byte elliptic setup are now
separate inline bodies in the root. The center case uses fixed slots
0/1 and the typed setters for the motion vector's X and Y lanes. The
elliptic case reads six operands, retains the center only in circular
mode, and calls the real ellipse angle and ratio setters before the
two mode writes and position refresh.

Both cases emit every native direct call in order (9 and 22). Their
eight widened sentinel comparisons use the native `COMISD/JBE` sequence
and `-999999.0` data. Their instruction counts agree (63 and 131), but
the stack homes and zero-return exit differ: the C++ case emits its
own `xor eax,eax`, while the native case jumps to the shared zero path.

The three distinct Motion setters add 138 exact authored bytes. The
angle setter compares 91 bytes including five INT3 alignment bytes;
the emitted 29-byte folded noexcept handler and 36-byte FuncInfo also
match without new credit. The ratio setter writes +0x2C and matches the
already credited DamageRegion setter at `0x00470B20`, with the live
Motion receiver disambiguated by the opcode. The shared `Motion.hpp`
closure passed all 685 prior units plus the three new ones in 195
serial providers. Bullet command output is unchanged apart from COFF
metadata. Private proof: `.analysis/gpt62-enemy-dispatch/orbit-setters-stage/`.

The dispatcher emitted 20,380 COFF bytes at this checkpoint.

## All movement routes inline

All 49 opcodes from 400 through 448 now live in the root. The last
2,653 native bytes include the offset collapse (427), both speed modes
(445/447), and four distinct target-position bodies (414/415/432/433).
The offset collapse borrows the native zero Vector3 for both resets.
Target selection still resizes and selects the fixed movement slot
before looking up the target, and the indexed cases capture the
controller before reading operand zero.

The final movement batch preserves all 84 native direct call roles and
both scalar field stores. The four fixed-slot growth guards use the
native `JA`, distinct from the dynamic unsigned `JB` guard. Only the
dispatcher was rebuilt, with no affected canonical units. That checkpoint
emitted 23,004 COFF bytes.

## One primary switch and a shared zero exit

The root now selects all 224 active opcodes in a single switch. The emitted
range check subtracts 300 and tests the unsigned bound 703; the resulting
704-byte selector distinguishes all active and default opcodes exactly as
the PE does. All 105 former pre- and post-switch helper routes select their
assigned helper through that table. Opcode 569 and all other default
values take the same exit as the ordinary movement cases. In particular,
418/419 and 420/422 now end in `CALL/NOP/JMP` rather than zeroing EAX locally.

The 22,848-byte COFF contribution has 98 destinations, not the native 174:
16 current destinations still merge separate native groups. The 76-byte
FuncInfo and unwind map still compare equal with all six relocations
resolved by destructor role, even though some COFF cleanup labels changed.
No affected exact unit required replay. The table, stack homes, cleanup
code and remaining split bodies still prevent whole-parent exactness.

Private proof: `.analysis/gpt62-enemy-dispatch/single-switch-stage/`.
## Inline queued-shot record copy: 614

The 572-byte case now lives in the root. It reads both indices before
touching the list, grows the destination before the source, saves the
advanced destination iterator, then reuses the cursor to find the source.
The native template traverses an **unsigned** count (`CMP/JBE`), not the
signed count used by the old helper.

The pinned root emits all 19 direct roles in order, including the two
compiler-emitted iterator initializations and two dereferences. The
119-byte record assignment remains canonical exact. The pinned STL's
unsigned `std::advance` still omits two forwarding calls in the 126-byte
native helper; the dispatcher case itself is not exact either.

The 23,372-byte root retained the one-selector topology. Only that provider
was rebuilt; no canonical unit was affected.

## Inline card start: 522/528/531/532/533

The five entry values still share one selector destination, now for the
inline 552-byte card-start case. The decoder zeros its 128-byte local,
reads signed payload bytes, and rereads the raw length word for each loop
condition. Operand zero precedes the opcode reread and the three separate
Session mode paths. The Card receiver is captured before operands 2 and
1, followed by the native health and timer updates.

The root emits all 13 direct calls in order. The existing 1,896-byte
`Card::start_spell` remains exact. Only the root was rebuilt; its current
24,148-byte COFF contribution was nonexact.

## Inline dynamic scalar selectors: 529/530/570/571

All four cases now select the input directly in the root. Their unsigned
guards send negative indices and those beyond the table to the last
operand. All 48 native calls and the typed stores agree in order: an
operand read precedes its operand-zero destination lookup.

The four secondary tables are contiguous after the primary selector at
`0x00496978`, `0x00496988`, `0x00496998` and `0x004969B8`. All 96
table bytes compare equal by resolving 24 COFF entries to native code
heads independently identified by operand index and accessor role.
The 25,492-byte root still has 101 primary targets instead of 174.
Only the root was rebuilt, with no affected exact units. Private proof:
`.analysis/gpt62-enemy-dispatch/card-dynamic-stage/`.

## Inline visual and sound cases: 555 and 621

Opcode 555 now keeps its independent sound and animation gates in the
root. The three position reads and five data references follow the native
order. The branch preserves the strict squared-distance comparison and
the `-pi/2` fallback before the layer-three spawn. All ten calls agree.

Opcode 621 now releases and publishes the mesh owner directly in the
root. It reloads that owner after reading each VM operand, rather than
caching the old reference. The seven ordered calls, diagnostic strings,
radius constants and post-operand stores agree with the native case.

The nonexact root now emits 26,176 COFF bytes. Both cases use the exact
`MeshResourceAccess.cpp` provider. Its receipt still recorded an older
`Animation.hpp`, so the eight canonical units in that one provider were
rebuilt and replayed.

## Inline script pointers and restarts: 632 and 800–802

The four bodies now emit all 35 original direct call roles in order.
632 reads both indices before the writable-shot selector and stores a
pointer into the original packet, not a copy. 800 computes its borrowed
name before the null gate, then terminates and resets before selecting.
801 keeps two independent position reads, each before its destination
lookup. 802 re-fetches the selected Enemy each iteration, retains the
phase life and name checks, and looks up the phase again after reset.

The dispatcher now has 103 primary targets and emits 26,996 COFF bytes.
`EclManagerSelect.cpp` had no receipt, so its single exact unit was rebuilt
and verified at 40/40 bytes. The parent remains nonexact.

## Inline writable queued parameters: 619, 633, 700 and 701

These four bodies preserve all 34 ordered calls and the original stores.
619 updates the metadata radial offset. 633 decrements the record's
unsigned command cursor, then clamps it via the native signed compare.
700 writes the three Laser parameters in the queued record and the width
in metadata; 701 writes five metadata words. The metadata +0x30
duration field is distinct from the record +0x30 command cursor.

The 27,852-byte dispatcher has 106 primary targets. Only the root was
rebuilt, with no affected exact units.

## Inline control and health cases

All 21 bounds, health, selection and state cases now live in the root.
The 1,824 native bytes include opcode 512's negative-index deselection
and positive-index publication paths. Each path re-fetches Context
after the initial controller bit clear. In 564 the Session clamp
runs before the pending phase is compared and the live record is updated.

The pinned build preserves all 52 ordered calls and the original
non-stack store offsets. The primary table now has 126 destinations.
Only the 29,760-byte root was rebuilt; no exact provider was affected.
Evidence: `.analysis/gpt62-enemy-dispatch/control-stage/`.

## Inline controller and frontend calls

The controller and frontend groups now have ten native paths in the root.
The 640 native bytes retain all 29 calls, including three independent
selected-slot lookups in 520 and two live frontend reads in 519. Both
conditions return -1 directly to the common epilogue without loading
a helper result from the stack.

Opcode 527 now obtains the health reference at `0x00498F50` before
calling the folded signed initial-health getter at `0x0040FF90`. It still
reads the gauge marker after forming the fraction. The distinct
19-byte reference getter at EnemyState+0x18C is canonical exact.
The `EnemyState.hpp` closure passed 261 prior units plus the getter in
66 providers. The 30,332-byte root has 134 primary destinations and is
not yet exact. Private proof: `.analysis/gpt62-enemy-dispatch/control-stage/gauge-health/`.

## Inline time and Card state cases

The eleven cases cover 859 native bytes and preserve all 28 direct call
roles. Opcode 542 reads its four operands in order, saves the Enemy
receiver, and calls the Session mode selector independently on each
conditional path. Opcode 574 uses the native 1.0 value and again falls
through from its final NOP into the shared zero exit, rather than
introducing an extra jump. The Card finish and health-scale paths
retain their distinct owner updates.

The 31,204-byte root has 143 primary destinations. Only the root was
rebuilt, and no canonical unit was affected. Evidence:
`.analysis/gpt62-enemy-dispatch/time-card-stage/`.
## Inline Pattern cases

The 621-byte Pattern family is inline. In particular, 507 and 567 have
separate raw and extra-count calls, 508 reads Y before X, and 509's
two-player gate no longer shares the body of unconditional drop 556.
The pinned root preserves all 23 native calls and the tested operand
order. Only the root was rebuilt; no exact unit was affected.

## Inline queued-shot parameter and property cases

The nine newly inline cases at `0x00492A54`–`0x004931DD` preserve all
75 call roles and the native field widths. Opcodes 602–606, 618 and 620
use the shared selector; 607/608 obtain writable metadata before reading
their value operands. The adjacent writable case 619 has also been
placed back between 618 and 620. The pinned compiler emits matching
lengths and instruction bytes across the full 1,929-byte interval,
apart from stack displacements, relocation fields and the branches to
the common exit. In 620, it compares the X lane reloaded after the Y write;
the native unordered branch still sets Z to 1.0.

The two selector leaves remain exact at 305 and 396 bytes. At this
checkpoint the emitted `std::get` bodies still omitted the native
forwarding calls; see the later library replay below.
Evidence: `.analysis/gpt62-enemy-dispatch/shared-queue-stage/`.
## Inline Laser lookup and mutation cases

Opcode 710 is a loop, not a single erase. The short backward branch at
`0x00494FCC` repeats the Context lookup and VM handle read after each
virtual erase and handle clear; a null lookup exits. The first inline
attempt kept the old single-erase behavior and was two bytes short.
An explicit loop with an early break recovered the behavior but
inverted the native guard. The label at the lookup preserves the native
test and backward jump without a second conditional branch.

All eight cases (1,036 native bytes) now emit the native instruction
bytes except for stack displacements, REL32 targets and jumps to the
common exit. Opcode 714 captures vtable slot `+0x0C` before evaluating
operand 1. The 230-byte lookup re-attested, and all eight units in
`src/LaserCommandMethods.cpp` passed after a stale receipt was rebuilt.
The root has 164 primary destinations and 17 helper routes. Evidence:
`.analysis/gpt62-enemy-dispatch/laser-mutation-stage/`.
## Inline Bullet/Laser cancellation

The rectangle case 712 and radial cases 616/627/628 occupy 735 bytes.
The compiler now emits their native lengths, 30 ordered calls and
distinct primary entries. In each radial case, capturing the position
reference before packing the call arguments matches the native order;
the Laser side still reloads both Context and position after Bullet
cancellation. The 627/628 cap is 99,999. Beyond frame and branch/call
operands, the residual byte differences here are scratch register
choices. The four directly called cancellation methods passed scoped
strict replay after their missing receipts were rebuilt.

The root has 166 primary destinations and 13 remaining helper routes.
Evidence: `.analysis/gpt62-enemy-dispatch/cancellation-stage/`.
## Inline fog, membership, controller and player angle

The five paths preserve 28 ordered calls over 727 native bytes. In 551,
reading the packed color's byte lanes reproduces the native four
zero-extended conversions instead of shifting a 32-bit copy. In 617,
the two subtraction expressions retain the native Player position
reference in ESI across each VM read and load the component afterward.
553 and 617 reproduce the case bytes apart from frame and call/exit operands.
554 keeps the operand order but still uses a short exit jump because the
intervening case layout is incomplete.

The directly used EffectParameters, FogValue, StageResourceFog and
ScalarMath providers passed 20 strict units after receipt rebuilds.
The root has 167 primary destinations and eight helper routes.
Evidence: `.analysis/gpt62-enemy-dispatch/live-owner-stage/`.
## Inline resource, callback and popup cases

All eight cases reproduce their native lengths (492 bytes), fifteen
direct calls and the indirect 629 callback. The three callback users
share one member-pointer table, and 625/626 read its adjacent zero span
through the two original addresses, four bytes apart. The complete
40-byte table and zero span match after mapping the two pointers to the
independently exact callbacks. The next literal starts at the native
boundary. Both callback units and the directly used resource and popup
providers passed scoped strict replay.

Opcode 630 now displays the amount in white, not the negative marker
with the amount as color. The native enqueue call pushes `-1`, amount,
then position. The callee's signed amount check at `[ebp+0xC]` and
color read at `[ebp+0x10]` confirm the order. The pinned caller emits
the same sequence. Evidence: `.analysis/gpt62-enemy-dispatch/resource-stage/`.

## Native primary selector and animation flag bodies

Splitting 341–343 gives **704/704 identical primary selector bytes** and
all 174 native destination groups. The emitted pointers still target
different offsets because the body layout is incomplete.

Opcodes 502 and 503 update fourteen individual bitfields at EnemyState
`+0x2C8`, then test bit five and traverse the current animation links. A
whole-word mask preserves the final value but misses almost all of the
native code. With the bitfields, both 1,472-byte cases match outside the
stack displacements, call relocations and common-exit jumps. In 503,
spelling the zero condition directly (`(bits & mask) == 0 ? 1u : 0u`)
recovers the native predicate and arm order; testing nonzero and swapping
the values changed 42 other bytes.

The `EnemyState.hpp` closure passed 262 strict units in 66 objects, and
`set_animation_handle_flag0_recursively` passed its 50-byte replay after
refreshing its stale receipt. The Bullet command object's code, data and
relocations did not change. Evidence:
`.analysis/gpt62-enemy-dispatch/animation-flags-stage/`.

## Inline animation creation and link publication

The 316, 306, 313 and 318 cases now reacquire the animation vector entry
after spawning instead of caching it across the call. Both signed arms
of 316 have their own file selection, spawn and link publication. Opcode
306 resolves the new handle and checks the flag-zero gate before setting
the secondary identity on link zero.

The pinned root preserves 57 ordered calls and the state store order in
2,036 native bytes. With stack and relocation operands compared by role,
the remaining encoding differences in these cases are three missing NOPs
after the retire call (306/313/318) and the relative displacements shifted
by them. The callable 303 owner still matches all 398 bytes; the two stale
Animation providers passed 40 existing units. Evidence:
`.analysis/gpt62-enemy-dispatch/animation-create-stage/`.

## Inline effect creation and publication

The effect group preserves 68 ordered calls across 1,650 native bytes.
In 308/339, the file-index VM read precedes the Context lookup; in
307/314/338, the EffectInfo recipient is captured before the file and
spawn calls. The 339 loop re-reads operand 2 on every test. Opcode 315
reads rotation only on a live handle and publishes to the current
EffectInfo after mutation.

After aligning call roles and stack operands, the decoded instruction and
branch checks find only five missing statement-boundary NOPs. The 39,470-byte
Animation update still re-attests; ItemLifecycleAccess, EffectInfoSpawnPosition
and Vector3 passed 26 existing strict units after receipt rebuilds.
Evidence: `.analysis/gpt62-enemy-dispatch/effect-stage/`.

## Inline animation link and selected-Enemy paths

The five cases preserve 26 ordered calls over 711 native bytes.
320 re-indexes the animation vector for each X/Y/Z write rather than
holding a link across a VM operand read. 324 obtains each component
before resolving its output destination, in both the found and fallback
arms. The 73-byte parent write and 276-byte position query agree after
masking stack and call/exit operands; the other three retain their
native lengths and differ only in scratch registers outside those operands.

Only the root was rebuilt. The exact Enemy position getter, controller
lookup and vector subscript all re-attested. Evidence:
`.analysis/gpt62-enemy-dispatch/link-position-stage/`.
## Final two split case bodies

517 and 518 are now inline, ending the use of split helpers for native
case bodies. Screen creation reads 2/1/0 before its exact factory call.
After the dialogue setter, 518 reloads the current Enemy Context for
each of the Bullet, Laser and Enemy cleanups rather than looking up
global controllers by player zero.

The two cases preserve 12 ordered calls. The pinned 99-byte 517 path
has the native length; 518 is one byte short because it omits the NOP
after the dialogue setter. Four configured units across the three
directly used providers with missing receipts passed strict replay.
Evidence: `.analysis/gpt62-enemy-dispatch/final-wrapper-stage/`.
## Native physical order and dispatcher entry

All 174 primary heads are now in native physical order. The first case
group, 309–312, tests the selected Enemy slot and falls through to the
shared spawn call on a miss. The spawn and animation-create calls discard
their results, just as the native caller does. Switching directly on
the packet's signed opcode removes an extra stack copy. The first case
now starts at the native relative offset `0xA4`.

The pinned contribution is 43,560 bytes versus 43,464 native. Eighteen
primary pointers now have the correct relative offset, and 124 of the
173 active destinations have native lengths. All 704 selector bytes and
all 96 secondary-table bytes still match. The complete 76-byte EH
metadata still matches after its six relocations, but the handler and
five cleanup funclets use different stack displacements. The frame
allocates `0x1320` instead of `0x12D8`. No canonical unit consumes the
changed root. Evidence: `.analysis/gpt62-enemy-dispatch/physical-layout-stage/`.

## Orbit constructor operands and table starts

Passing the end selections directly to the Vector2 constructors removes
redundant scalar copies. The pinned compiler preserves the native
fallback-call order in 409/411 and 421/423, shrinking those cases by
32 and 64 bytes. The contribution now has the native length of 43,464
bytes, and the primary and all secondary table starts agree. The
individual case offsets, EH cleanup displacements and 0x1308 frame
still differ.

The orbit cases still construct a local Vector2 instead of borrowing the
zero pair at `0x0056FEAC`. A typed `std::bit_cast` probe was rejected by
MSVC 19.44 as a `constinit` initializer (C2127); no shared header was changed.
The unchanged position-interpolation provider was rebuilt and all three
units passed. Evidence: `.analysis/gpt62-enemy-dispatch/orbit-frame-stage/`.

## Opcode 600 value initialization

Defaulting the ShotParameters constructor in its declaration, with
member defaults, preserves the native 106-byte constructor and restores
the ten caller-side zero stores in opcode 600. The queued-record constructor
default-initializes its member, as the native 66-byte owner does, without
an extra zeroing pass. Its COFF object now provides the constructor for
the canonical comparison.

The 403-byte case matches apart from frame, call and exit operands.
The `BulletValues.hpp` closure passed 550 strict units in 184 objects.
The Bullet command interpreter still matches its complete contribution;
all 132 separately owned EH bytes and relocations are unchanged. The
Enemy root is now 43,524 bytes and its frame is `0x1300`. Evidence:
`.analysis/gpt62-enemy-dispatch/value-abi-stage/`.
## Position-curve endpoints

The three position-curve cases construct a named endpoint from their
conditional position reads, then pass it by reference. This removes
79 excess code bytes while keeping all 79 ordered calls. Their complete
784-, 814- and 663-byte bodies now match after allowing for stack and
call/exit operands and resolving the zero-vector and threshold loads by
role. The 43,448-byte root uses a `0x12E8` frame, 16 bytes above native.
Only the root was rebuilt. Evidence:
`.analysis/gpt62-enemy-dispatch/case-gap-stage/curve-proof.log`.

## State, time and script operands

Opcode 317 sign-extends the second operand from 16 bits. Opcode 564
short-circuits before reading the live Session phase; 542 passes its
nested float expression directly, after the four operand reads and
receiver capture. Opcodes 550, 632 and 800 address their borrowed strings
as words after the 16-byte packet header.

Eight edited cases recover their native lengths and instruction offsets.
Seven compare after resolving calls, data, frame slots and the common
exit; 550 still differs in register allocation. Opcode 1001 is closer at
172 of 186 bytes, with one handle copy and the post-call NOP still
missing. The root is 43,444 bytes with a `0x12E0` frame.
Only the root was rebuilt. Evidence:
`.analysis/gpt62-enemy-dispatch/case-gap-stage/state-proof.log`.

## Laser creation cleanup

Ending each parameter object's scope before the switch break removes
one unreachable 19-byte destructor sequence per case. Opcodes 702 and
711 now have their native 682- and 619-byte extents. The other two
cases remain 39 bytes short each: 703 and 713 initialize a result
pointer to null, then guard a write of the factory return value
through it. The script operand still goes directly to the parameter
handle at `+0x48` or `+0x28`; it does not fill that pointer. No nonnull
assignment or counterpart with a live result pointer was found among
the direct factory callers, so the source does not invent one.

All 62 ordered call roles and the 76 EH metadata bytes still agree.
The 43,368-byte root retains the `0x12E0` frame. Only the root was
rebuilt. Evidence: `.analysis/gpt62-enemy-dispatch/case-gap-stage/laser-proof.log`
and `laser-factory-callers.log` in the same directory.

## Heading, target position and phase names

The heading/speed start vector now samples both motion values before
pushing either constructor argument. The four fixed target-position
cases keep the selected position reference, not an intermediate Enemy
pointer. The phase and timeout names use the same post-header word
addressing as the other inline packet strings. These seven groups now
have their native extents and retain all 85 direct call roles.

Opcode 412/413 now calls the position getter before evaluating the right
bounds and borrows the shared negative pi. The remaining 38-byte gap is
the native mode-7 branch whose two arms both write `{angle, 0.0f}`.
The 43,388-byte root now allocates the native `0x12D8` frame, but the
individual stack homes and primary entries still differ. Only the root
was rebuilt. Evidence:
`.analysis/gpt62-enemy-dispatch/case-gap-stage/heading-target-*.log`.

## Shared orbit zero tangent

The two orbit interpolation groups borrow the same immutable `Vector2`
at `0x0056FEAC`, rather than constructing a local pair. The owner emits
the pair immediately after the existing zero `Vector3`, in one
20-byte read-only span with no CRT initializer. The new constant factory
does not replace either runtime `Vector2` constructor.

The 1,026- and 1,489-byte cases match after checking all six pointer
operands, the internal branches, and the direct call roles, with frame
slots and the shared exit still differing. The `Vector2.hpp` include
closure passed 1,989 strict units in 590 providers. The Bullet and
Animation interpreter contributions remain exact. The root is 43,352 bytes
with a `0x12C8` frame. Evidence:
`.analysis/gpt62-enemy-dispatch/vector2-zero-stage/`.

## Guarded results and remaining branch scopes

Opcodes 703 and 713 keep the native factory result guard. The destination
starts null, separately from the handle read from the script. All four
Laser creation cases now match their native extents and instruction bytes
outside the frame, resolved relocations and shared exit. The guard check
also rejects the earlier object that discarded the result.

The random-heading case retains the duplicated mode-7 endpoint writes.
Card start reads its length directly from packet word three on each test;
802 tests the phase script array address before restarting an Enemy.
The animation, pattern and flag cases 555, 509 and 557 also regain their
native extents. Only the root was rebuilt. It now emits 43,452 bytes, and
the primary offsets and frame still differ. Evidence:
`.analysis/gpt62-enemy-dispatch/vector2-zero-stage/local-*.log`.

## Health assignment and flag fields

Opcodes 511 and 566 assign the health word through the value-returning
assignment operator. Its 24-byte body matches the folded PackedColor
assignment at `0x0045D650`; spawn initialization still uses the distinct
void setter at `0x004117A0`. The flag writes in 538, 540 and 543 use their
one-bit fields rather than manual masks.

All five case bodies agree after resolving call and exit operands and
allowing for frame displacement differences. The two-header closure
passed 271 strict units in 67 providers, including the exact Enemy spawn
and Bullet interpreter; Bullet's EH emission is unchanged. The root now
spans 43,440 bytes. Evidence:
`.analysis/gpt62-enemy-dispatch/health-store-stage/`.

The 320 link-offset and 630 score-popup paths use the same native operand
slot at `EBP-0x48C`. The root now shares that local; the two case extents,
store order and call roles are unchanged. The compiler places the shared
slot at `EBP-0x498`, and the register differences remain. Only the root
was rebuilt. Evidence: `shared-live-proof.log` in the same directory.

## Complete dispatcher layout

Separate retirement, animation publication and dialogue scopes recover
the remaining native call boundaries. Opcode 1001 also materializes
the returned unsigned handle before converting it for the Stone record
call; the two values and a separate creation scope recover its 186-byte
case.

The full 43,464-byte contribution now has the native layout: all 8,896
instruction heads, 1,264 direct-call relocation sites and 582 direct
branch destinations agree. The 696-byte primary table matches after
174 same-section relocations. All 380 COFF DIR32 sites coincide with the
PE HIGHLOW sites. The earlier object fails this check. These are layout
and site comparisons: unresolved external targets, register and frame
operands, and owned EH code still prevent exact acceptance.
Only the root was rebuilt. Evidence:
`.analysis/gpt62-enemy-dispatch/call-boundary-stage/live-layout-proof.log`.

## Callback and string data

The phase paths now share their default death and timeout strings.
Naming all four phase strings preserves their order after the callback
table; four-byte alignment of the two mesh diagnostics preserves the
native boundary between the two sets of strings. The complete 237-byte
read-only span at `0x0056FE8C` matches after two callback relocations.
All 13 dispatcher references to the span resolve to the corresponding
native cells. The 43,464-byte code-and-table layout is unchanged.
Only the root was rebuilt. Evidence:
`.analysis/gpt62-enemy-dispatch/call-boundary-stage/live-owned-data-proof.log`.

## Queued pair library replay and dispatcher relocations

The two rvalue `std::get` accessors now retain the original non-inlined
forwarding calls. Their complete 17- and 20-byte bodies pass canonical
replay. Both forwarders and the pair move emit the existing eight-byte
folded body at `0x0040B280`. This is library support, not new game-byte
credit. Only the dispatcher provider was rebuilt.

All 1,644 relocation fields now agree after independent replay over the
43,464-byte contribution. There are 3,335 remaining byte differences,
3,090 in frame displacements; the separate EH cleanup code still differs.
Evidence: `.analysis/gpt62-enemy-dispatch/call-boundary-stage/live-all-anchors.log`.

## Native frame and complete EH

Opcode 427 keeps the movement conversion implicit in the addition
expression, as one sequence with the slot-zero lookup and position
reacquisition. Naming the returned `Vector3` placed it above `this`;
the implicit conversion instead gives it the native temporary slot.
Opcode 512 uses a separate controller capture for the reset and each
selection path. Reusing one local had collapsed three native temporary
slots and shifted the frame below the selection case.

Together these changes match the complete `0x12D8` frame and every
stack displacement without moving any instruction or relocation.
All 178 owned EH bytes, including the five alignment bytes, agree
after 15 relocations. The earlier object fails the complete EH check.
There are 244 differing bytes in the relocated dispatcher body.
Only the root provider and its two library units were rebuilt or
replayed. Evidence:
`.analysis/gpt62-enemy-dispatch/frame-reconcile-stage/live-frame-proof.log`
and `live-eh-proof.log` in the same directory.
