# PlayerShot target selection and horizontal sweep

Natural C++ reproduces the complete callback at `0x00501BE0`: 844 bytes and
47 independently bound relocations. It and two 29-byte second-Timer bridges
are accepted canonical units, adding 902 authored exact bytes. The complete
owned EH graph includes an eight-byte cleanup, five INT3 bytes, a 39-byte
handler and 44-byte metadata. The two compiler entries receive no authored
credit.

## Timer protocol and source ordering

Model the 33-byte integer conversion at `0x004297A0` as `Timer::add(int)`:
it converts to float and calls the existing floating add. The separate
26-byte entry at `0x0045C300` forwards an integer to that operation and serves
`Timer::operator+=`. Its complete code is shared with the existing
PlayerFeedback forwarding member. This distinguishes two native operations
that the provisional source assigned to the same integer operator role.

A complete-provider scan also found the old integer call inside the particle
event's unconfigured forwarding helper. The corrected Timer interface makes
its aggregate adapter unnecessary: the group now owns Timer directly.
The event's 51 bytes and folded 26-byte operation remain unchanged under the
shared operator identity. Complete constructor, allocation, configuration and
current nonexact update controls also preserve every runtime contribution.

With that interface, `timer_2c += amount` generates the entire 29-byte Shot
bridge at `0x00505FA0`. An ordinary `timer_2c.add(amount)` call had produced
37 bytes. The reset bridge at `0x00506A70` retains ordinary Timer assignment.
Both old Timer and PlayerStorage providers preserve complete runtime content
under the integer-add symbol rename. Their original profiles are retained;
the Timer provider uses `/GS-` without `/sdl /EHsc`.

Grouping each actual state transition as one comma expression preserves the
native call-site NOP placement. No operation is added or removed: entering
the wait state resets the Timer, stops Motion and copies the selected Enemy
position; leaving it publishes speed and the new mode. Comparing the Motion
getter result directly preserves the native float-load order. A named float
temporary gives the same value but reverses two loads.

C++17 and C++20 produced the same failed baseline. Explicit void discard,
qualified calls and identity casts did not remove the gap. Correcting the
ordered predicates, using the actual Timer forwarding operation and retaining
the transition expression boundaries close it without changing return ABIs.

## Native state behavior

State 2 returns immediately. Shot flag bits 2 through 5 select the sweep mode.
In mode 0, an absent EnemyController clears the target handle. With a controller
and an empty handle, the callback traverses the real Enemy list. A candidate
must pass the existing full-EAX HUD predicate and target-exclusion filter.
The saved Shot Y must lie in the inclusive Enemy Y +/-16 band, while X must
be outside the strict Enemy X +/-16 interior. Preserve the ordered comparisons,
including the native unordered behavior; negating an inside test changes it.

The first candidate sets mode 1, interrupts animation mode 2, resets the
second Timer to zero, stops Motion and saves the Enemy position. At Timer
value 4, current X greater than saved X selects negative pi; the other native
arm selects zero. Speed becomes 14 and mode becomes 2. The Timer advances
through the original bridge on every mode-1 entry, including that transition.

Enemy link access uses the existing `node_access()` forwarding protocol at
`0x0040F160`, with its `node_ref()` callee at `0x0040BDA0`. Directly substituting
the leaf gives the same root call shape but the wrong relocation. The typed
second-Timer reference and Enemy-list reference reuse the established +0x2C
and +0x108 pointer-return heads. These aliases receive no duplicate credit.

## Complete EH graph and validation scope

The compiled cleanup/handler and self-referential metadata locate exactly
one graph, independently of the root's handler field: `0x0056A5D0`,
`0x0056A5DD` and `0x005AB4DC`. All 13/39/44 bytes and both metadata HIGHLOW
positions agree. Ghidra's bounded range lists the handler but omits the
cleanup head. Complete locked-target decoding and the unique emitted graph
establish the two compiler entries missing from the provisional inventory.

Evidence is `.analysis/gpt61-shot-sweep/`: isolated `inputs/`, bounded native
queries, private and canonical proof logs, `timer-role-control.log`,
`particle-role-control.log`, scoped replay logs and `products-check.log`.
Canonical pairs are Frame.obj and Controls.obj with their receipts under
`build/gpt61-shot-sweep/`. The frame profile is locked MSVC 19.44.35211 x86
C++20, `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.

Timer.hpp, PlayerStorage.hpp, EnemyController.hpp and the particle-group
header have 1,554 old units in 457 captured providers. The extra particle
header adds no providers beyond Timer's closure. The two new sources add five
units in two providers: three authored roots and two compiler entries.

Fresh scoped replay passes all 1,559 units in 459 providers. All 457 old
providers conserve complete runtime content under the reviewed integer-add
role correction and removal of the identical particle forwarding adapter.
All seven affected context/state-frame providers were rebuilt, retain their
complete runtime content and have valid receipts. Both new canonical providers
retain the validated private runtime. The target and 560 unaffected
canonical/frontier/private files retain their hashes. All validation jobs
are terminal; unchanged inputs reuse this passing evidence.
