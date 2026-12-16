# PlayerShot phase beam and target identifier

The complete phase-beam callback at `0x00502550` matches natural C++:
1,230 bytes, 353 raw instructions and 64 relocations. Its 17-byte phase
getter at `0x004FF6D0` also matches. Both canonical contributions pass full byte,
relocation and HIGHLOW comparison. Two authored roots add 1,247 exact bytes.
The source pattern and independent roles locate the frame uniquely, providing
another compiled callback identity for the SHT tables.

## Native frame behavior

The callback follows the Option's previous fixed position or the Player,
adds the SHT XY offset, then copies the resulting Motion position back into
its anchor. Its Angle smoothing factor is 0.1. The normalized difference
comparison remains `absolute(current-desired) > 0.001`, preserving unordered
behavior and native branch order.

After position and Angle updates, state 2 returns. Other states update effect
20's pan, grow length by 18 below 512, and form the center from the offset
Motion anchor plus half the beam length. Center z is zero. The animation
receives width and length/512; the DamageRegion receives the center. The
other beam callback owns the separate damage and direction updates.

The hit marker restores animation mode 3 when the previous interrupt latch
is active. State 1 retires on inactive firing with zero SHT lifetime, dialogue,
missing EnemyController or zero WeaponStone phase. Nonzero phase keeps the
beam active after the other checks pass. The phase getter returns the full
signed word at +0x54, rather than normalizing it to a boolean.

Retirement releases the DamageRegion, sets Shot state 2, interrupts the
animation, clears the group count through the established three-word call and
cancels effect 20. The common completion path resets the hit marker.
Five unconditional jumps omitted by Ghidra's listing remain in the complete
raw comparison, including the branches around the phase condition.

The 0.1 data identity is inherited from the accepted 3,735-byte BulletEmitter
unit at `0x004818E0`: its `native_origin_z` relocation binds `0x0056EF28`.
The stored float is checked independently of this callback's target field.
Other callee/data identities reuse the accepted
[beam-frame protocol](PLAYER_SHOT_FOLLOW_BEAM_RECONSTRUCTION.md).

## Shot +0xA0 is an Enemy identifier

The neighboring 887-byte homing callback at `0x00501820` reads Shot +0xA0,
passes that subobject to the existing `EnemyHandle::resolve` at `0x004AAAC0`
and uses the resulting Enemy's position and state. It also clears and acquires
this identifier through the corresponding EnemyController protocol. This
corroborates an EnemyHandle, rather than the provisional AnimationHandle type.
The adjacent 844-byte callback uses the same target field while selecting
an Enemy from its actual intrusive list.

The public field remains at the same offset and width. A fresh private build
of the complete Storage provider preserves all runtime content under exactly
one relocation role correction: Shot constructor +0x9E now calls EnemyHandle's
default constructor. The +0x22 relocation for the animation handle at +0x18
retains AnimationHandle. Both zero-value constructors share the independently
established physical head `0x00425CC0`. This adds no constructor unit or credit.
The historical private header and exact diff are retained before publication.

## Source, evidence and validation

Source owners are `PlayerShotPhaseBeam.cpp` and `WeaponStonePhaseValue.cpp`.
The locked MSVC 19.44.35211 x86 profile is C++20, `/Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc`. The frame contains 53 relative calls and
eleven absolute relocations. Both code contributions have no owned table or
additional alignment extent.

Only `PlayerStorage.hpp` and `WeaponStoneInfo.hpp` change. Their captured
include closure is 314 old units in 91 providers, plus two new units in two
providers. Player state-frame is the sole affected known nonexact frontier;
the six animation/laser context pairs keep their unchanged closures.

Fresh scoped replay passes all 316 units in 93 providers. Complete runtime
content is conserved in all 91 old providers under the single constructor
role correction. The rebuilt state-frame is unchanged, and all seven known
frontier receipts remain valid. Both new canonical providers retain their
complete private runtime contributions. The target and 1,268 unaffected
canonical/frontier/private files retain their hashes.

Evidence is `.analysis/gpt61-shot-phase/`: private `inputs/`, `public-before/`,
`private-proof.log`, `target-type-proof.log`, full object controls and attested
neighbor queries. The original phase callback decompilation, native export
and getter query are retained under `.analysis/gpt61-shot-frame/`.
Public replay logs and the complete runtime check record canonical validation.
The 887/844-byte neighbors are analysis evidence and receive no new exact credit.
