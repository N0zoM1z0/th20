# PlayerShot homing and nearest Enemy selection

Natural C++ reproduces the complete 887-byte homing callback at `0x00501820`
and 386-byte nearest-target search at `0x004AAC00`. The 97-byte EnemyState
target filter, its 25-byte Enemy bridge and a 17-byte Motion speed getter also
pass complete canonical byte, relocation and HIGHLOW comparison. The four
game-specific roots total 1,395 bytes; the generic speed getter's origin
remains under review.

## Homing behavior

Shot state 2 returns immediately. Without an EnemyController, the callback
clears its EnemyHandle. An empty handle acquires the closest eligible Enemy
within radius 256. A nonempty handle is checked against the Shot's current
controller, then resolved through the existing player-0 EnemyHandle protocol.
These original lookups remain separate. A missing or disabled target is
cleared and takes the common acceleration path.

For a valid target, the callback computes the XY direction and bounded Angle
difference. While the first Timer is less than 60, it applies these rules:

- At an absolute difference of at least `pi*1/4`, subtract 0.2 from speed and
  clamp its lower bound to 4.
- Below `pi/12`, add 0.2 and clamp the upper bound to 16.
- Apply `current_angle + difference*0.08` through the real Angle operation and
  Motion setter, then publish speed.

At frame 60 and later, a valid target adds 0.2 without an upper clamp. The
common path for an absent or rejected target instead adds 0.1 and caps at 16.
The Timer call is the independently accepted `less_than` at `0x00423560`;
using `at_least` gives the same call-site instruction shape but the wrong
relocation and opposite gameplay behavior.

The complete body has 236 raw instructions and 50 relocations. Ghidra lists
232 instructions, omitting jumps at `0x00501864`, `0x00501869`, `0x00501926`
and `0x0050195E`. Natural guard exits into the common acceleration branch
retain all four. The 0.08 float has one `.rdata` identity, `0x005732C4`, bound
by its initial value independently of the callback field. Other constant and
callee roles reuse existing accepted owners. The full source and independent
roles resolve this callback uniquely in native code.

## Nearest-target protocol and Enemy IDs

The search squares its radius, traverses the actual intrusive Enemy list and
rejects state word 00 bits 0/5 and word 04 bits 11/10. It uses squared XY
distance and a strict comparison, retaining the first candidate on a tie.
The same four flags form the full-EAX EnemyState predicate and Enemy bridge.

After iterator cleanup, the search default-constructs an EnemyHandle, copies
the selected Enemy ID into it or assigns zero, and returns the handle by value.
The complete 13-byte iterator cleanup, including five INT3 bytes, 39-byte
handler and 44-byte metadata reuse the independently established
[Enemy transition graph](ENEMY_TRANSITION_RETIREMENT_EXACT.md) at
`0x00568670`, `0x0056867D` and `0x005A9F1C`.

This copy protocol corroborates EnemyHandle for EnemyState's own/parent IDs
and EnemySpawn's parent field at +0x50. The ECL spawn producer copies the
current Enemy's ID into that field, and spawn application carries it into
the child state. `Enemy::identifier_value()` now returns the same real handle
type. The separate state identifier at +0x188 retains Identifier32.

Eight fresh private provider controls preserve every runtime contribution
under ten relocation role corrections: two state constructors, the spawn
constructor, initialization's ID assignment, four ID reads and two getter
return references. The getter definition retains its complete 30 bytes.
Its return symbol and these ten references change type roles without changing
physical targets. The Shot Timer reference shares the existing +0x1C owner;
neither this alias nor the existing ID getter receives duplicate credit.

## Source and validation scope

New owners are `PlayerShotHoming.cpp`, `EnemyNearestTarget.cpp` and
`PlayerShotHomingInterfaces.cpp`. The locked MSVC 19.44.35211 x86 profile is
C++20, `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
The existing EnemyScript provider keeps its original profile.

Six headers and the Enemy getter's return declaration/definition change.
Captured include closures select 511 old units in 140 providers, plus five
new units in three providers. Infinite/Line/VM context and Player state-frame
are the four affected known nonexact frontiers; the other three context pairs
retain their unchanged inputs.

Fresh scoped replay passes all 516 units in 143 providers. Every old provider
retains its complete runtime content under the ten reviewed ID relocation
roles and getter return identity. All four rebuilt frontiers are unchanged,
all seven known frontier receipts remain valid, and the three new canonical
providers retain their complete private contributions. The target and 1,186
unaffected canonical/frontier/private files retain their hashes.

Evidence is `.analysis/gpt61-shot-homing/`: attested queries, isolated
`inputs/`, `before-enemy-types/`, `public-before/`, `private-proof.log`,
`type-controls.log`, captured role changes and scoped validation logs. The
source, compiler and complete canonical comparison determine acceptance.

## Adjacent targeted sweep is accepted

The target-selection callback at `0x00501BE0` uses Shot flag bits 2 through 5,
the same target filter and the real Enemy intrusive-list lifetime. Its trigger
requires Y within the inclusive +/-16 band and X outside the strict +/-16
interior. The native ordered comparisons matter for NaNs.

On a selected Enemy it interrupts animation mode 2, resets the second Timer,
sets speed zero and saves the Enemy position. At Timer value 4 it selects
angle zero or negative pi from the saved X, sets speed 14 and advances mode.
The second Timer advances through the original `0x00505FA0` bridge.

The first private candidate was 846 bytes against 844 native bytes. A later
[targeted-sweep reconstruction](PLAYER_SHOT_TARGETED_SWEEP_RECONSTRUCTION.md)
closes its ordered float branches, transition expression boundaries and Timer
protocol. The complete 844-byte body and two 29-byte bridges now pass canonical
replay, including the full owned EH graph and the four-header consumer closure. The
earlier ordinary integer forwarding method produced 37 bytes; the separate
native Timer add/operator roles resolve that bridge.
