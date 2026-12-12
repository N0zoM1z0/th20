# TH20 reconstruction handoff

The [exact ledger owner promotion](EXACT_OWNER_LEDGER_PROMOTION.md) credited
584 configured units that already replayed exactly but still had `unknown`
owners. About 130 exact units are still waiting on origin review (`review`
disposition); when a later origin batch classifies a body as `authored`, promote it
by the same rule. Units whose origin is `exclude` (library/CRT) are never credited.

Origin/boundary review passed 80% of the full physical candidate ledger at
`cd1d054f`. That milestone did not change the native build graph or exact
acceptance. The [evidence index](EVIDENCE_INDEX.md) links the reviewed batches,
including [stream extraction](ORIGIN_STL_STREAM_EXTRACTION_REVIEW.md),
[Windows input and PNG capture](ORIGIN_WINDOWS_IMAGE_AND_INPUT_REVIEW.md),
[filesystem paths and errors](ORIGIN_FILESYSTEM_PATH_CONSUMERS_REVIEW.md), and
[ECL cache and callback-list storage](ORIGIN_ECL_CONTAINER_NESTING_REVIEW.md).
Mixed physical aliases still belong in `review`.

Read [AGENTS.md](../AGENTS.md) before changing source or acceptance. Derive current
counts from the ledgers rather than historical notes:

```sh
git status --short --branch
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

`config/function-origins.csv` tracks physical origin and boundary decisions;
`config/match-units.toml` and `config/matches.csv` track exact comparisons and
credit. Source presence, origin and exactness are separate. There is no playable
whole-game build. Use the commit prefix requested for the new session.

## Current checkpoint — Bullet command interpreter closed

[Bullet::run_extended_commands](BULLET_12140_STRICT_EXACT.md) is now canonical
exact at `0x0047DCF0`: 12,140 body bytes, all 12,352 contiguous contribution
bytes and 301 relocations in the locked ordinary COFF object. The focused
link uses that same object and verifies all 132 owned EH bytes. Replay scope:
one new canonical unit; no full cold replay. Earlier Bullet-only work and
the separate Factory blocker below describe the prior LTCG diagnostic,
not the current acceptance state.

The active large function is the [41,967-byte Enemy ECL opcode root](ENEMY_41967_DISPATCH_TABLE_FRONTIER.md)
at `0x0048C010`. Its unsigned selector guard rejects the old low-opcode
aliases, and the last uncovered routes (613, 615 and 1001) are now wired.
All 49 movement opcodes are inline, and the root now has one 704-byte
selector with the native active/default partition and shared zero exit.
The exact Motion setter checkpoint passed 688 units in 195 objects.
The 76-byte EH descriptor and unwind map still match after the switch
integration. Opcode 614 is inline with its unsigned iterator counts, and the five
card-start opcodes also share their native inline path. The four
dynamic scalar cases are inline as well; their 96 secondary-table bytes
match after 24 relocations. Cases 555 and 621 are inline; the directly
used mesh/spawn provider passed 8/8 strict units after a stale receipt
was found. Script cases 632 and 800–802 are now inline with all 35
ordered calls. Their missing 40-byte selection receipt was rebuilt and
passed. The queued parameter group is now inline too, with 34 ordered
calls and native field stores. The 21 control/state cases are inline
as well. Controller and frontend cases now use the native shared -1 exit
where needed. The 19-byte health reference used by 527 is exact, and the
`EnemyState.hpp` closure passed 262 units in 66 providers. The time and
Card state cases are inline, with 574 restored as a fallthrough into the
shared zero exit. The Pattern and queued-shot parameter families are
inline. The Laser mutation cases are now inline too, including 710's
repeat-until-miss loop. The Bullet/Laser cancellation cases are inline.
Fog, membership, controller setters and player angle are inline. The
resource/callback cases and 629/630 are inline. 630 now displays the
amount in white, and the callback table matches after both relocations.
The 36,340-byte root, cleanup frame and 172 primary pointers remain
nonexact. Scoped replay passed both callbacks and three strict units in
the two stale resource/popup providers. Next: inline the 24 remaining
direct-return routes and separate native cases 341–343.

## Completed focus — Animation::update VM Boss

`Animation::update` at `0x0042B5D0` is now EXACT and the native-type
migration is installed. The complete function contribution strictly
compares 39,470/39,470 coverage bytes and 40,752/40,752 bytes including
all 721 relocations. `Timer::operator=(const Timer&)` is exact at 29/29
bytes. The final changed-header closure passed 1,746/1,746 strict units
with 495/495 fresh receipts; a second strict run passed 1,747/1,747 units
across the same 495 objects. The 8-leaf verifier passed 305/305 bytes.

The source/configuration migration is committed at `d5d812f3`:
`gpt-web: install exact native Animation VM reconstruction`. The draw-Boss
parent also passed its 5,993-byte canonical comparison and native CFG audit.
No whole-project cold replay was run.

`AnimationPoolOwner::draw` at `0x00443880` is also exact: 5,993/5,993
function bytes, 6,316/6,316 complete contribution bytes and 235 relocations
under `/Od /Ob1`. Four natural `__forceinline` width adapters preserve the
native XMM1 reloads; the native 49+31 switch CFG and 123 call roles pass.

Do not repeat the VM migration staging. Its retained staged objects and
receipts are under `.analysis/native-vm-migration-staging/validated/`, and
the pre-install backup is under `.analysis/native-vm-migration-install-backup/`.
The earlier focused work targeted th20::Bullet::run_extended_commands() at
0x0047DCF0 (12,140 native bytes), in src/BulletRunExtendedCommands.cpp. All 34 native
opcode values and both nested dispatchers are represented by natural C++.
The pinned MSVC 19.44 full-context LTCG candidate has a complete local
relocation-replayed match against the original parent:

- 12,140/12,140 body bytes and 2,490/2,490 i386 instruction heads;
- 210/210 direct E8 calls at identical offsets and native targets;
- 130/130 internal direct branches at identical offsets and targets;
- 1,127/1,127 ordered EBP/ESP references and the identical 0x534 frame;
- all three switch tables: 34/34, 8/8, and 11/11 destinations;
- 38/38 HIGHLOW targets and 210/210 REL32 targets replayed to native
  addresses, followed by a 12,140/12,140 full-body byte comparison;
- 20 native global-reference sites audited with zero candidate-ImageBase
  collapses.

The 50-entry BulletStyle array at 0x005C06A8 now has its actual initialized
data in src/BulletStyleData.cpp, not just zero-initialized storage. The
native initializer at 0x00401280 independently establishes all 4,300 words
and 479 reads of the mutable sixteen-entry palette at 0x005AF018. The
natural C++ records retain those palette expressions and zero-filled
color tails. A direct aggregate-definition experiment left four nonzero
words in file-backed pre-initialization storage, so the maintained source
uses a static initialization object to populate the true BSS array. Both
the original and linked initializer materialize 17,200/17,200 matching
bytes with the original palette and with a second palette supplied only
to the bounded data-flow model. The output hash agrees with the earlier
independent native audit. The generated CRT registration and real
constructor target are checked; shifted palette and constructor targets
are rejected. The candidate constructor is now 40,203 bytes versus the original
38,669-byte compiler-generated initializer. Omitting the final two
zero-valued fields in 120 disabled-color aggregates recovers the native
value-initialization form and removes 720 candidate bytes while preserving
both palette data replays. This remains a data restoration, not an
initializer code-exact claim or a whole-game startup proof. Twelve existing units in the three affected focused providers
pass (4,185 bytes). Private evidence: .analysis/bullet-style-data.

All five dispatcher member references still resolve to the linked array.
The three real32 constants (4, 990 and 999) are independently resolved
from the candidate bits, original read-only data and existing native
anchors. The active function remains 0x0047DCF0; checkpoints 16dfdd9a
and 70ca1c60. The subsequent value-initialization checkpoint is 77aa239b.

The direct aggregate experiment using the omitted zero fields emits 38,619
bytes under all three tested C++14/17/20 modes. Its full emitted contribution
matches the original initializer after explicitly accounting for the five
missing initial stores (50 original bytes): 3,959 HIGHLOW and 20 REL32 fields
replay with independent palette, style, literal and memset anchors, and no
remaining mapped byte differences. MSVC places the first five words
(37, 0, 323, 336, 164) in file-backed storage instead of writing them at
startup. Because the native object is entirely zero before initialization,
this experiment is not installed or counted exact. Placement-new experiments
also produced larger code and are rejected. Evidence is retained in
.analysis/bullet-style-inplace/direct-aggregate-replay.json. A subsequent
private /GL link of the same direct aggregate still emits 38,619 bytes
and preinitializes those five words; LTCG does not resolve the BSS
difference. The maintained initializer remains unchanged at 40,203 bytes.

The focused build no longer requires a modified STL overlay. The actual
BulletExtendedCommands declaration is in its own small shared header,
included by Bullet.hpp and by the legacy sequencing TU. Its layout and
member ABI are unchanged. The C++14 helper now compiles against the stock
locked MSVC headers with 16 captured includes instead of 135, and its
object is 17,983 bytes instead of 954,568. The parent body, owned switch
tables, EH and data checks pass after the fresh mixed-language link.
All 31 existing units in seven affected providers pass scoped strict
comparison (7,520 bytes), including BulletController and BulletReflection.
Other transitive Bullet.hpp consumers have not been replayed in this
checkpoint; their compile receipts must be refreshed when used.

The IR-retention anchor is no longer required. The C++14 implementation
uses a single force-inline function template with a Vector3 member pointer
and a pointer to the native extent constant as template parameters.
Explicit instantiation for X/width and Y/height retains the real bodies
in LTCG IR without an artificial caller. Neither specialization survives
as an out-of-line call in the focused link, and the full parent and EH
contributions still match. The helper object is 17,721 bytes, with the same
16 stock header includes. Both diagnostic COFF call roles are accounted
for, and all 31 affected existing units pass again (7,520 bytes).
Checkpoint 28af9db7; scoped evidence is in .analysis/bullet-helper-template.
The earlier /Zc:inline- experiment left unresolved calls, and ordinary
out-of-line functions emitted a 12,112-byte parent with extra HIGHLOW
sites. Those rejected diffs remain in .analysis/bullet-helper-header. The old opcode-6 standalone builder now
uses the maintained focused link and full relocation verifier, then checks
the two real at(4)/scalar-load/store windows and -0x358/-0x35c stack homes.
It no longer creates an empty entry or an overlay for a separate link.
Checkpoints 668ba613 and cbff09b6. The prior overlay generator remains
historical tooling; the ordinary COFF oracle and Factory acceptance policy
are unchanged.

The dispatcher also has 132/132 additional EH3 code/data bytes replayed:
42-byte handler, three cleanup funclets (8/11/11 bytes), 36-byte FuncInfo,
and 24-byte unwind table, with all five HIGHLOW and six REL32 fields checked.
The three cleanup actions bind the metadata shared_ptr and the Type-0/Type-1
laser parameter destructors. Wrong cleanup roles, absent style ownership and
inconsistent float anchors are rejected by the focused verifier.

The fresh focused LTCG build plus the ordinary role-analysis compile
and the focused audits pass. The diagnostic receipt binds its sources,
objects, dependency objects, runtime libraries, linked image, and
linker map by SHA-256. No full cold replay was run. The previous malformed
known-globals.csv field was corrected and tracking validation passes. Factory
still exposes zero TH20 codegen_exact candidates or accepted facts and its
explicit replay worker list does not include th20. These local byte-exact
results are not a canonical Factory receipt. Do not switch functions.

The latest continuation also recovered all 34 primary opcode names in a
fixed-width BulletOpcode enum, and named the active command flags, parallel
command exceptions, and circular/scaled collision bits from their existing
consumers. The full parent still matches after each natural C++ source edit.

The focused build now verifies existing canonical dependency receipts before
reuse. Thirteen stale providers were rebuilt with their own recorded profiles
in the private focused dependency cache; nineteen fresh providers were reused.
The original canonical objects were not overwritten. The six focused TUs and
ordinary role-analysis build also capture their actual /showIncludes closure,
including the C++14 compatibility headers. The replay validates these headers,
all selected dependency receipts, the complete body, all 53 switch-table
HIGHLOW entries, and the EH3 graph. Negative controls reject stale header and
dependency-receipt hashes. The latest full focused result is unchanged:
12,140/12,140 parent bytes and 132/132 EH bytes, with the three switch tables
and all original call targets matching. No full cold replay was run.

Source/build checkpoints: ed0f39ff, 5dab0dec, 50579560, aed4c522.
Factory worker registration remains the blocker to canonical acceptance;
retain the current function lock at 0x0047DCF0.

The subsequent source pass names the fourteen runtime command slots, the
three rendering blend modes exposed by opcode 20, and the repeated-angle
setup modes according to their later physics consumers. It also names the
24-record dispatch limit, reflection extent selector, interpolation mode
and relative-endpoint bits, and immediate player-angle encoding. All source
changes retain the complete focused parent and EH byte matches.

The focused relocation verifier independently binds all eleven directly
referenced data symbols by decorated names and native ledger anchors. The
seven float values, eight-entry cancel-script table, read-only zero vector,
and pre-constructor random/sound BSS contents match.

The zero vector at 0x0056FC08 now has matching immutable storage. The earlier
ordinary Vector3 constructor produced writable BSS; bit_cast/constinit and
non-constexpr constructor probes did not fix it. Rather than inline or
alter either native runtime constructor, a private constexpr zero-init
constructor and Vector3::zero() factory allow constant initialization of
native_zero_position. The focused NativeGameGlobals object contains the same
decorated 12-byte read-only symbol and no zero-vector dynamic initializer.
The verifier now rejects even equal-valued writable zero storage, with a
negative control against the linked candidate's BSS.

The six-TU parent build and affected link closure were replayed. All
12,140/12,140 parent bytes, 132/132 EH bytes, and 53 switch entries still match.
In addition, 253/253 existing canonical units (39,197 covered native bytes)
were compared using 28 freshly attested local objects in the focused/private
cache and an otherwise unchanged private match manifest. This includes all
11 Vector3.cpp units, existing vector interpolation units, and the 2,018-byte
Bullet::process_collision, the other direct zero-vector consumer. Original
canonical objects and acceptance ledgers were not overwritten. Results are
in .analysis/bullet-zero-vector-storage/scoped-match-results.json. A serial
retry cached per-object input/target attestations after an initial run was
terminated at 200/200 matches.

The shared header has a wider transitive include closure (1,964 configured
units across 567 providers, conservatively estimated); most provider objects
are absent in this workspace. The new private constructor does not replace
existing constructors or change object layout, but no full closure replay
or fresh acceptance of those unavailable units is claimed. Rebuild affected
providers when used, with their own recorded profiles. The parent remains
the only active function: Factory still has no TH20 replay worker and zero
codegen_exact candidates. Do not treat the local comparison as acceptance.

Checkpoints: f755382b, 92bc46e4, 981a50c8, af995d49, 7b7f55d0.
No full cold replay was run.

The latest local link work closes the parent text contribution at 12,352
bytes: 12,140 body bytes plus 212 contiguous jump-table bytes, ending at
the next native function head 0x00480D30. The verifier checks that boundary
against the linked map, including a negative control for an overlapping
function head. The separate 132-byte EH contribution remains exact locally.

Native startup 0x00401240 constructs the shared 0x438-byte LockRegistry at
0x005C0240; the focused C++ global now uses its real constructor. Its
initializer follows script_random in the CRT registration order. The
existing GameRandomStream.cpp provider is linked, and its three canonical
units pass (99/139/94 bytes). The old process_bullet_random name referred to
the same native stream at 0x005BA4A8 as script_random, not a second RNG.
All fourteen old source consumers and 36 relocation symbol spellings now
use the one storage owner. The 86 units in their 14 affected providers pass
scoped strict comparison. Likewise, native_zero is unified with the defined
native_zero_56e0e8 at 0x0056E0E8 (11 providers, 30 units, all passing), and
native_two has a real read-only 2.0f definition at 0x0056C8D0. Other
provisional two-valued symbol names remain declarations only.

ScalarMath, GeometryMetrics, Session, Player, Enemy and EnemyVariables
are now linked using their canonical profiles. All 75 units in those six
providers pass strict local replay. The parent, BulletAimSelector and
PlayerDirection objects have no unresolved external symbol diagnostics;
the wider diagnostic DLL still has unresolved game dependencies and is not
a runnable whole-game image. The focused link now includes the installed
SDK's static libucrt.lib, which resolves the eight ScalarMath CRT imports.
The existing security-cookie and 64-bit shift helper comparisons still pass. The complete focused parent and
owned switch tables, EH graph and direct data checks still pass. Scoped
results are under .analysis/bullet-rng-alias, .analysis/bullet-zero-alias
and .analysis/bullet-aim-link; private object paths preserve existing canonical
products. No whole-project cold replay was run.

The sound request path exposed a previously compensated ownership error:
0x00426390 independently establishes the true writable sound definition
base at 0x005AE6E8 and 20-byte row stride; 0x00426D70 reads the signed
cooldown at +0xA, not volume at +8. The typed 90-row definition now retains
the original order and matches all 1,800 native data bytes. The corrected
manifest and source still replay the 320-byte request queue exactly. All
seven existing units in the three refreshed focused providers pass (1,566
covered bytes). The focused verifier also requires the actual table extent,
writability, independent anchor and linked cooldown operand; its negative
control rejects the former shifted base. The shared SoundInf.hpp declaration
changed; no replay of unrelated header consumers or full game closure is
claimed. Results: .analysis/bullet-sound-table/results.json.

Checkpoints: a298cca5, d58e052c, 23eb6383, 5622298f, 5ba60908, 829f5e68,
30fb6275. New checkpoints: 4c6a8522, 7e84e6dd, a34c405f. Factory still exposes no TH20 codegen_exact candidate and does
not register th20 with the replay worker. Keep the active function at
0x0047DCF0; no new accepted exact credit is claimed.

The timer/motion continuation unifies native_one_56c8cc with the
existing native_one spelling at 0x0056C8CC, retaining one actual float
definition. All 23 units in the 14 affected providers pass strict scoped
comparison (13,116 bytes). Two stale Bullet collision-cooldown helper
spellings in the original Enemy clear manifest were corrected without
changing their independently verified native targets. Relevant source
checks were refreshed; the older ASCII candidate diagnostic still reports
its separate four-byte mismatch and receives no new exact credit. The
broader Enemy dispatcher source check was syntax-checked, not fully run.

ClockScalar, TimerFloat, CollisionGeometry and Easing are now linked using
their existing canonical profiles. Their nine units pass (4,632 bytes).
The native clock pointer at 0x005AEFE0 genuinely points at the writable
1.0f clock at 0x005AEFE4, and both linked symbols retain that relationship
and the proper HIGHLOW relocation. Their relative physical ordering in
the diagnostic link differs from the native image; reversing the source
definitions did not change it and the experiment was reverted. The
verifier compares the two independent objects rather than claiming a
contiguous layout match.

The emitter's half-spread, alternating-heading and spawn-height constants
now have real read-only C++ definitions: 0.5f at 0x0056E0EC, -1.0f at
0x0056E0F4 and 0.1f at 0x0056EF28. Their native/linked contents and
independent relocation anchors were verified; other historical aliases
remain declarations. The focused parent remains 12,352/12,352 text bytes
and 132/132 EH bytes. The diagnostic link now has 238 unresolved-symbol
mentions (99 unique reported symbols), versus 268 mentions before this
continuation. It is not a complete game image.

Checkpoints: e77bcacc, d361115c, fc8764c7. Private scoped results and the
rejected clock-order experiment are in .analysis/bullet-one-alias and
.analysis/bullet-clock-link. No full cold replay was run. Factory still
has no TH20 replay worker or codegen_exact candidate; the active function
remains 0x0047DCF0.

The opcode-27 dependency continuation restores the real writable null
process_allocator pointer at native 0x005B8894 in DiagnosticAllocator.cpp.
The main-program startup path at 0x0041E821..0x0041E869 publishes the heap
owner; that startup and its constructor are not reconstructed by this
definition. Both native and linked four-byte pointer slots are initially
zero, with no pointer relocation. DiagnosticAllocator and DebugMemoryResource
are linked with their existing profiles; all ten units (756 bytes) pass.
The four concrete Laser allocation/constructor providers and the
registration provider are also included, with all fifteen units (1,232
bytes) passing. LaserFactory.obj now has no direct unresolved-symbol
diagnostics. The added virtual tables expose unresolved deeper Laser
methods, so the diagnostic image is not a runtime-complete laser factory.
No new virtual implementation or allocator startup was fabricated.
The full parent, switch tables, EH and data replays still pass. The current
link includes 50 dependency providers and reports 490 unresolved-symbol
mentions (194 distinct reported symbols); the increase exposes the deeper
virtual dependencies rather than a change to the matching parent.
The private comparison results are in .analysis/bullet-allocator-link
and .analysis/bullet-laser-link. Checkpoints: 601fbee4, 60a18518.
The focused relocation verifier now checks the linked factory's full
492-byte contribution against its existing canonical unit, including
13 HIGHLOW fields, eight direct calls, four complete diagnostic strings,
the switch table and the writable null allocator slot. It also compares
the two real RNG/lock startup wrappers (34 bytes) and their CRT registration
slots (eight bytes), verifies their relative registration order, and
checks the pre-constructor BSS extents. Negative controls reject incorrect
allocation/registration and constructor/CRT bindings. Checkpoints:
04399940, a3e3b1bd. These are scoped linked comparisons, not proofs of
the missing allocator publication or virtual initialization paths.
The only active function remains 0x0047DCF0. Factory still has no TH20
replay worker or codegen_exact candidate. No whole-project cold replay
or acceptance promotion was performed.

The opcode-13 emission dependency now uses a dedicated
GameRandomRange.cpp provider for the existing 44-byte range and
signed_range functions, preserving /fp:strict and their original call
anchors. Neither Item nor AnimationOperands is needed to supply these
two symbols. All 24 affected units across the old and new providers
pass strict local comparison (4,216 bytes); checkpoint 337eb619.

The shared animation-pool pointer at 0x005C0028 now has one real null
storage definition in NativeGameGlobals.cpp. Native main publishes it
at 0x0041E99A and clears it at 0x0041EF7A. Four historical pointer
spellings in view-index, window-present, frame-scheduling and capture
consumers now borrow the same current_animation_pool pointer with
their previously recovered view types; the seven changed canonical
relocation names retain their original native addresses. All five
affected existing units pass (2,032 bytes), and ItemInfUpdateMain,
PlayerStateFrame4043 and StageResourceScriptAdapters compile in the
private probe scope without new exact credit. The updated legacy
window diagnostic could not complete its separate broader prerequisite
checks because the unchanged WindowActiveRepeat31 canonical receipt
is absent; the actual four changed window units were compared with
fresh objects and all passed. The retired stage fixture was updated
for the one pointer owner but not executed. Evidence is in
.analysis/bullet-rng-range and .analysis/bullet-pool-owner.
Checkpoint 3f3b6603.

The complete focused parent, switch tables, EH and data replays still
pass. The 51-provider diagnostic link has no unresolved references to
the two random range functions or the shared animation-pool pointer;
478 unresolved-symbol mentions (191 distinct reported symbols) remain
elsewhere. Real startup publication and deeper animation/laser behavior
are not established by these pointer definitions. No whole-graph replay
was run and no new canonical exact credit is claimed. Keep the sole
active function at 0x0047DCF0.

The opcode-6 default rectangle now shares its actual constant storage
with the downstream Bullet, Laser, Animation and Player bounds consumers.
Native 448.0f at 0x0056D7C0 had two C++ definitions and a third declared
alias; all 36 former alias relocation spellings now use
native_screen_height_448_56d7c0. Native 384.0f at 0x0056CDA4 retains
native_screen_rect_inner_width_384_56cda4 as its only definition; four
other declarations and their 24 relocation spellings were unified.
All original relocation target addresses are unchanged. Both linked
values match the original immutable four-byte objects.

All 19 units in the 13 affected height providers (19,396 bytes) and
all ten units in the nine affected width providers (7,298 bytes) pass
fresh scoped comparisons. The two batches cover 21 distinct units;
the independent Mode6 source/COFF role check also passes. Evidence:
.analysis/bullet-height-owner and .analysis/bullet-width-owner.
The old retired enemy fixture's names were updated but the fixture
was not executed. The complete parent, owned switch tables, EH and
data replay remain unchanged. Checkpoints eb81e6bb and fb4acbe4.
Other historical same-value constants are not merged without their
own native address evidence. No full cold replay or canonical credit
change. Keep 0x0047DCF0 as the only active function.

Opcode 9 now reads the shared 32-bit BulletCancelBehavior field directly
from BulletStyle. The 50 initialized records use its typed values, and
the emission and three Laser initialization consumers retain their
different native case subsets. BulletColorStyle keeps the five-word
dynamic remap array, with named indices for the first-remap sentinel,
cancel script and graze color. All 23 existing units in the ten direct
style providers pass strict scoped replay (16,865 bytes); the original
and alternate palette materializations still match 17,200 bytes.
Checkpoint 9602c700; evidence: .analysis/bullet-style-types.

The existing BulletColor assignment is now linked through Bullet.obj,
and its previously declaration-only getter has a natural implementation.
The ordinary COFF constructor (23 bytes), assignment (24 bytes), and
getter (16 bytes) match their independently established folded native
heads at 0x00425CC0, 0x0045D650, and 0x0040C300 respectively, with no
relocations. The actual linked assignment also matches all 24 bytes.
Both existing Bullet constructor/destructor units pass (582 bytes).
These shared native heads receive no duplicate exact credit.
Checkpoint c7176c2f; evidence: .analysis/bullet-color-provider.
The full parent body, tables, EH and data replay pass. The focused
link still has unresolved deeper emission/animation dependencies.
Keep 0x0047DCF0 as the only active function.

The orphaned switch-exit instruction is reproduced by an unreachable
switch break following opcode 22's continue. Opcodes 26 and 30 now use
ordinary if/else and switch-break flow instead of local goto labels. Opcode
13's cancel-after-fire flag is a direct raw uint32_t value. The opcode-27
unsupported-kind path intentionally retries the same command without cursor
advance; opcode zero remains an unreachable switch arm because the earlier
terminator guard returns, but its native table body is retained. The primary
switch intentionally has no default so its unsigned range edge joins the
shared increment tail. These source clarifications preserve the exact parent
codegen. The two -990.0f comparisons use the native global at 0x0056FD74.
The shared Bullet layout names the command cursor,
loop countdown, alternate sound index, bullet type, bullet color index, and
collision cooldown while preserving their asserted native offsets.

Additional source-level names now follow the actual data flow through the
interpreter's complex spawn branches:

- ShotMetadata: radial_spawn_offset (+0x00), spread_pattern (+0x38), and
  initial_command_index (+0x44). The spread field selects the 13 native
  emission modes; the command index seeds Bullet, Line, and Curve interpreters.
- Bullet: script_parameter (+0x2C) is the raw 32-bit payload copied by ECL
  extended-command opcode 15. The constructor and deactivation path clear it;
  no in-tree gameplay reader has been identified, so its name deliberately
  stops at the observed script-parameter role.
- LaserType0Parameters: initial_length (+0x14), initial_sound (+0x48), and
  motion_sound (+0x4C). The initial length seeds the live Line endpoint; the
  two sound fields have distinct creation and command/reflection lifetimes.
- LaserType1Parameters: alternate_sound (+0x44) preserves the second sound
  value copied from ShotMetadata by EnemyState laser opcode 703. No current
  in-tree consumer has been identified.
- EnemySpawn: identifier (+0x0C), base_pattern_kind (+0x10), and
  script_variables (+0x20). The first two initialize EnemyState identity and
  EnemyPattern base kind; the variable block is copied into the new EnemyState.
- EnemyCounters: four script_integer slots at +0x00..+0x0C and eight
  script_float slots at +0x10..+0x2C. Enemy::integer_destination and
  Enemy::float_destination map the native negative ECL variable indices to
  these exact typed slots.

Compile-time offset assertions preserve these native layouts. The focused
semantic-debt router now reports zero anonymous identifiers, raw-member
accesses, absolute addresses, and opaque-storage candidates for the parent
source, down from 71 anonymous identifiers before the naming work. This is a
lexical routing heuristic, not semantic-completion or exactness credit. The
pinned parent codegen remains unchanged.

The 2026-12-09 receiver-layout pass added explicit offsetof assertions for
the Bullet members read or written by the dispatcher: flags, animation,
speed, script parameter, command cursor, cancellation script, command flags,
animation handle, draw link, position, velocity, size, angle, both active
interpolations, the first Timer block, view index and Context. The native
IntrusiveLink<Bullet> is 20 bytes, so Bullet::flags is at +0x14, not
+0x10; the failed initial assertion was corrected from the actual five-pointer
link layout before committing. The additional assertions compile in the pinned
i386 profile and do not alter the receiver layout or parent codegen.

The opcode-13 cancel_after_fire operand remains a raw 32-bit comparison.
The original branch at 0x0047F95F compares the loaded dword against zero;
the direct uint32_t test is intentional and must not be replaced with a
floating-point comparison based only on decompiler type inference.

The latest source pass gives opcode-4 aim modes and opcode-9 style cancel
behaviors local fixed-underlying-type enums without changing any shared data
layout. The eight aim modes remain distinct, including the separate native
random-angle modes 5 and 6. The eleven cancel behaviors name the script source
or fixed script selected by each BulletStyle cancel_type. The opcode-4 mode-7
angle sentinels were checked against the native globals: -999990.0f retains
the current angle, +990.0f selects player direction, and intermediate values
are literal angles. The final common increment path no longer needs a goto or
label: opcodes 5/14/28 break out of the switch and naturally reach the shared
increment; the unsigned out-of-range edge does the same. The uint64_t command
mask also uses natural MSVC x86 alignment without an explicit alignas(8).

These three source commits were added:
- ab21c301 — gpt-web: type Bullet aim and cancel modes
- b4b499d8 — gpt-web: remove final dispatcher goto
- 86e19636 — gpt-web: use natural mask alignment

The full-context MSVC 19.44 candidate after these changes still matches all
12,140 native body bytes after relocation replay, with 2,490 instruction
heads, 210 direct calls, 130 internal branches, 1,127 ordered stack references,
all 53 switch destinations, 38 HIGHLOW and 210 REL32 targets. The focused
semantic-debt router continues to report zero candidates in its four lexical
categories; this is only a routing heuristic and not semantic-completion or
exactness evidence.

Two receiver-layout commits were added:
- 256ab095 — gpt-web: assert Bullet dispatcher receiver offsets
- 369414c0 — gpt-web: assert Bullet animation and size offsets

After both commits, the focused pinned-MSVC parent build and native replay
still report 12,140/12,140 body bytes, 2,490/2,490 instruction heads,
210/210 direct calls, 130/130 internal branches, 1,127/1,127 ordered stack
references, all 53 switch destinations, 38/38 HIGHLOW and 210/210 REL32
relocations exact after replay.

The Factory submission boundary was rechecked from its live configuration:
th20 is a registered inventory repository and has a target-bound Ghidra
provider, but the explicit replay-worker repository list is still only
th04, th08, th09, th095, th10, and th105. The th20 adapter still
has zero source_present and zero codegen_exact candidates, and there are
no th20 replay jobs. This is a worker-registration blocker, not a reason to
weaken the source or claim local replay as Factory acceptance.

This is stronger than the previous structural-only result, but it is still
local diagnostic evidence, not a Factory-accepted canonical exactness
receipt. The Factory inventory has the 12,140-byte boundary claim but no
source_present or codegen_exact candidate for this parent. Its replay
submission configuration registers th04, th08, th09, th095, th10, and th105,
not th20; submission for th20 is therefore blocked before a worker can run.
Do not mark this function exact or select another function until th20 is
registered with the canonical replay worker and a fresh codegen_exact receipt
is accepted. Do not run a whole-project cold replay.

A minimal C++20 control using an inline `Vector3` member backed by
`std::atomic_ref<float>::store` remains an unpromoted `/Ob1` compiler experiment;
the full `/Ob1` parent loses required call roles. See
[the focused compiler experiments](BULLET_12140_COMPILER_EXPERIMENTS.md).
The focused audits are `scripts/verify-bullet-run-extended-layout.py`,
`scripts/verify-bullet-run-extended-candidate-roles.py`, and
`scripts/verify-bullet-run-extended-runtime-helpers.py`.

## Where to resume

- **Title menu:** [TitleInf members](TITLE_INF_RECONSTRUCTION.md) starts with a
  status table. All title draws, both dispatchers and twelve update substates are
  exact. Five update substates remain (score entry, replay list, player data,
  replay save, achievements), each with its unresolved callees listed. Most open
  callees are small leaves or folded bodies; declare them in their owner's header and
  bind them by address. Batch header changes that reach large include closures
  (`Session.hpp` ~90 objects, `AnimationHandle.hpp`/`Timer.hpp` ~500, `Graphics.hpp`
  and `Worker.hpp` ~1,100) into one replay.
- **Sprite effect classes:** [EffectMenuWindowInf](EFFECT_MENU_WINDOW_RECONSTRUCTION.md)
  and ShortLine3 are matched, except ShortLine3's allocation. MSVC emits its
  `__autoclassinit2` only for a `class` type with a direct pointer member, which
  ShortLine3's known layout lacks. The other classes (LineStone,
  Pyramid, ScreenSwitch, ShortLine 1/2, StoneGaugeLine) follow the same
  factory/allocation/vtable pattern.
- **Player state frame:** The [4,072-byte contribution](PLAYER_STATE4043_NATIVE_FRONTIER.md)
  is source-present but not exact. The Shot call at `0x004F83D5` and death call at
  `0x004F794D` have independent callee proofs. Bind the remaining data and call
  identities or pick another complete owner from the [exact backlog](RE_OPEN_BOSS_BACKLOG.md).
- **Shot initializer:** The [private comparison](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
  binds 124 of 126 fields and matches 2,964 of 2,972 bytes. The zero-only callback
  table at `+0x1B7` and origin at `+0x21D` are unresolved. The two readonly producers
  agree in extent but disagree on the offset of the zero-only symbol. Seek an
  independent native table bound; neither the existing producers nor the dependent
  beam-origin proof can settle it. Do not change `Vector3` for this hypothesis.
- **Origin follow-up:** Start from typed native receivers in
  [Enemy/ECL](ORIGIN_ENEMY_ECL_OWNER_REVIEW.md) or [Player/item](ORIGIN_PLAYER_ITEM_COMBAT_REVIEW.md),
  or from the reviewed stream and filesystem owners. Check the complete original
  body and linked scopes before accepting another entry.

The latest checkpoints are the title series (CLAUDE/BIG-01 and TITLE-07 to
TITLE-14). The earlier [Player death transition](PLAYER_DEATH_STATE_RECONSTRUCTION.md)
(`src/PlayerDeathProtocol.cpp`) keeps its scoped replay evidence in
`.analysis/gpt61-player-death-publication/`. The folded notification EH graph keeps
its existing `LaserController::draw` owner.

## Preserve the private workspace

Keep the locked `resources/th20.exe` (Japanese v1.00a Steamless, with an embedded
1.00c label), supplied `../game_exe/`, the attested Ghidra project, and this game's
Wine prefix and isolated Java settings. See [target provenance](TARGET_PROVENANCE.md)
and [shared tools](SHARED_TOOLS.md). Reuse the existing workspace; a handoff is not
a reason to reimport the target or rebuild the unchanged exact graph.

Preserve current manifest objects and receipts, including
`build/gpt61-player-death-publication/Protocol.obj`. Private evidence does not ship
with the Git checkout. Keep the paired source/object contexts for the open Shot,
Movement, StateFrame, Yellow-Reimu, Draw, particle, Bullet and SDK questions. The
[Shot frontier](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) links the readonly producers
and acquisition contexts; retain `build/gpt61-player-shot-fire/Initialize-private.obj`
and the `Hit-private.obj`, `Interfaces-private.obj` and `Position-cpp20.obj` controls
under `build/gpt61-shot-hit/`. Keep the frozen `.analysis/gpt61-player-death/` inputs
and its private protocol controls. Distinguish reusable byte/relocation proof scripts
from one-off publication drivers before pruning either.

Leave `config/claims.csv` header-only. Serialize native jobs at reduced priority;
a cold replay costs about 8 s per object, and a running replay holds the compiler
gate, so probes wait behind it. Before a long replay, grep `target_address` for an
existing owner at each new unit's address. Then replay the edited source alone
(`replay-exact-units.py --source src/<File>.cpp`) before the full stale set.
Structural-exact output hides wrong call targets between same-shaped overloads, and
a replay stops at its first failure.

The latest checkpoint (CLAUDE/TITLE-14) changed `Session.hpp`, `ItemResourceOwners.hpp`
and `TitleInf.hpp`; all 108 stale sources (574 units) were cold-built and replayed
and passed. Earlier checkpoint scopes are recorded in their own documents. Keep the
canonical directories `build/claude-canonical/`,
`build/claude-menuwindow-canonical/`, `build/claude-title-canonical/`,
`build/claude-big-canonical/` and `build/claude-replay-canonical/`.


The 2026-12-09 opcode-9/opcode-27 parameter pass adds further source-level
names while preserving the original command-record and parameter layouts:

- Opcode 9 now names its operand-10 bit-15 selector as
  opcode9_enemy_animation_script_flag and the independent operand-14 bit-15
  action as opcode9_interrupt_animation_mode2_flag. Both bits are 0x8000,
  but they belong to different operands and trigger different operations.
  The common 0x7FFF payload mask is named separately.
- Opcode 27's nested 32-bit selector is LaserCreationKind: line (0) or
  infinite (1). Its underlying type intentionally remains uint32_t because
  the native switch compares the full DWORD; narrowing it would misroute
  values with high bits set.
- Opcode 27 Type-1's packed operand-1C is documented as low-byte flags,
  byte-1 command index, and bit-16 cancel-after-create. The low-byte bit 0
  makes an Infinite laser follow the selected enemy; bit 1 is forwarded to
  Type-0 bit 0 when Infinite segments split. Laser cancellation after
  create_laser is named cancel_after_create, distinct from opcode 13's
  cancel_after_fire after BulletController::fire.

The four semantic source commits and the final explanatory source-comment
commit are:
- f993e408 — gpt-web: name opcode 9 animation flags
- c8bfa2ae — gpt-web: name opcode 27 packed laser fields
- 9389d60f — gpt-web: distinguish laser create cancellation
- 2eac1e26 — gpt-web: type opcode 27 laser creation kind
- 0a2a6686 — gpt-web: document Infinite laser flag flow

The focused MSVC 19.44 full-context LTCG build and relocation replay were
rerun after each source group. The parent remains 12,140/12,140 bytes exact
after relocation replay, with 2,490/2,490 instruction heads, 210/210 direct
calls, 130/130 internal branches, 1,127/1,127 ordered stack references,
53/53 switch destinations, 38/38 HIGHLOW and 210/210 REL32 targets. The
stack frame remains 0x534. The 12,143-byte result from a temporary local
pointer alias experiment was rejected and reverted; it is not part of HEAD.


The latest opcode-13/27 source pass clarifies the actual argument contract of
select_bullet_aim(direction_code, deviation). The previous locals named
`aim_speed_step` and `aim_angle_step` described downstream concepts rather
than the selector's real inputs. They are now `aim_direction_code` and
`aim_deviation` at opcodes 2, 32, 21, 4 and the Type-0 Line Laser branch. The
Line Laser's first record operand_00 is the direction code and its second
record operand_0C is the deviation. The declaration/load order remains the
native order (second-record deviation first, first-record direction code
second) to preserve the ordered stack references and exact instruction map.

Opcode 13's two-record shot path now uses `shot_metadata_allocator`,
`spawned_shot_metadata_owner`, `spawned_shot_metadata`, and
`shot_parameters`. The command records are each 44 bytes. The first record
supplies spread pattern, initial child command index, count/rows, selector
code/deviation and shot movement values. Its adjacent second record supplies
the selector deviation before the cursor moves, then type/color and the raw
cancel-after-fire DWORD. Each record advances the interpreter cursor once.
The metadata owner is moved into BulletController::fire after the command
program is copied into the new metadata object.

Only the command vector is copied into the spawned metadata. Its constructor
sound defaults (sound=21, alternate_sound=38) remain intact: BulletController
fire plays the former after its row/column emission loop, while BulletEmitter
uses the latter as each Bullet's sound_effect_index. This is why a full parent
metadata assignment would be semantically wrong.

The five commits for this continuation are:
- e591fd1e — gpt-web: clarify paired shot command records
- 35acb7e8 — gpt-web: distinguish line and infinite laser payloads
- 17e51ab6 — gpt-web: document spawned shot sound ownership
- ef37312d — gpt-web: name spawned shot metadata owner
- cbb54ffe — gpt-web: name aim selector inputs

The focused full-context LTCG rebuild and complete native relocation replay
were rerun after every source group. The final result remains 12,140/12,140
body bytes, 2,490/2,490 instruction heads, 210/210 direct calls, 130/130
internal branches, 1,127/1,127 ordered stack references, 53/53 switch
destinations, 38/38 HIGHLOW and 210/210 REL32 targets, and the same 0x534
stack frame. A temporary selector-local rename with a changed operand load
order was rejected when it altered the stack-reference order; the native load
order was restored before committing. The failed opcode-13 pointer-alias
experiment also remains reverted.


The 2026-12-09 follow-up to the locked parent adds two small but evidence-led
semantic improvements. Opcode 27 Type-0 line creation now uses the named
`laser_type0_flag_bit_0` instead of a raw `1`; the corresponding Type-1
`laser_type1_child_segment_flag` is bit 1 and is copied by
LaserInfiniteInf::cancel_segments into Type-0 bit 0 when Infinite segments
split. The bit name intentionally remains neutral because the complete
runtime meaning of Type-0 bit 0 is not yet fully identified. Three compile-time
assertions prove that the packed Type-1 low-byte flags, command-index byte and
bit-16 cancel flag do not overlap.

The corresponding commits are:
- 42ed84fd — gpt-web: name Type0 laser segment flag
- 6f12985f — gpt-web: assert packed laser operand masks

The pinned full-context parent rebuild and focused relocation replay after
both changes remain 12,140/12,140 body bytes, 2,490/2,490 instruction heads,
210/210 calls, 130/130 internal branches, 1,127/1,127 stack references,
53/53 switch destinations, 38/38 HIGHLOW and 210/210 REL32. The frame remains
0x534. These are local build/replay diagnostics, not a Factory canonical
exact receipt.

Bullet cancellation now has its native controller handle publication and
value-return access bodies. Bullet::cancel calls 0x00486390 and 0x00485690
with the bullet pool index. Both operate on the existing 2001-element
AnimationHandle array at controller+0x284e08 and call the folded 4-byte
array subscript at 0x00414580. The store writes the returned animation ID;
the getter copies the four-byte value to the hidden return object. The
locked MSVC 19.44 build and strict comparison pass 43/43 and 48/48 bytes,
including both REL32 fields. No new shared header or unrelated replay.

The immediate Animation VM event method at 0x00477450 now has one real
Animation owner: Animation::activate_display writes base.field_438 and
calls update(), without the callback notification in interrupt(). Its Card,
Front and Stage callers use that same method rather than a borrowed HUD
view with a raw offset. The 34-byte native head and all 24 configured units
in five affected providers pass strict replay, including the 6,073-byte
Front frame update. The independent 71/22/34-byte HUD call-graph audit
passes. The retired CPU fixture's declaration was updated but it was not run.
StageResourceScriptAdapters has no configured exact unit; its unused include
was removed. No duplicate physical credit is added.

The focused dispatcher link now includes the actual BulletCancelHandles,
CardHudSpellCleanup71, BulletLifecycle, BulletController, EffectParameters,
BulletDrops, BulletCollisionAnimationHelpers, ItemLifecycleAccess,
EffectQueue and AnimationPoolAllocate providers. All 51 configured units
from those exact linked-input objects pass strict replay (4,162 coverage
bytes, 4,199 complete comparison bytes). Fifteen formerly unresolved
decorated symbols now have actual definitions; nineteen deeper
dependencies are newly exposed. The linked cancellation handles pass
91/91 bytes with their 22-byte folded array accessor and both actual
Bullet::cancel call targets. The verifier rejects a shifted target in a
negative map-only probe. The parent retains its 12,140/12,140 body bytes,
12,352/12,352 complete contiguous contribution, 38 HIGHLOW, 210 REL32,
53 switch destinations and 132 EH bytes. The link still requires
/FORCE:UNRESOLVED; in particular the Animation VM
update and view selection remain missing. Scoped evidence:
.analysis/gptweb-bullet-link-closure. No new parent exact credit.

The native 25-byte view selector at 0x004776A0 now belongs to
AnimationPoolOwner::select_view rather than a disconnected view-only method.
The existing layout view provides the field at +0x6c4; the full pool layout
is not assumed. Its canonical unit passes 25/25. Three affected unconfigured
or nonexact callers were compiled before and after migration: ItemInf update
(4840 bytes, 284 relocations), Player state frame (4072 bytes, 204 relocations),
and Stage mesh reset (351 bytes, 14 relocations). Their complete COFF code
contributions are byte-identical; only the view-selector symbol and a
compiler-generated name for the same Stage string literal changed.
These are regression probes, not new native exact claims. The retired Stage
CPU fixture was updated but not executed.

The focused Bullet link now includes the real view selector and the existing
39,470-byte Animation VM body. The actual linked-input COFF objects pass
strict replay (25/25 selector bytes and 40,752/40,752 VM contribution bytes,
including all 721 relocation fields). Both formerly missing definitions are
present in the link map. Linked cancellation/emission/event calls bind five
actual edges to the recovered owners; the view and event bodies match all
59 bytes after replay. The linked VM has 37,868/37,868 ordinary bytes, all
216 HIGHLOW offsets, all 163 internal relocation targets and 133 map-bound
external relocation roles verified. The remaining 425 relocation roles are
unmapped and explicitly unverified; this is not a linked VM exact claim.
A negative probe shifting the linked VM symbol is rejected. The Bullet
parent continues to match all 12,140 body bytes, 12,352 contiguous bytes,
38 HIGHLOW, 210 REL32, 53 switch destinations and 132 EH bytes. The VM adds
deeper unresolved dependencies, so /FORCE:UNRESOLVED remains necessary.
No new physical ledger credit for previously exact bodies; no full cold
replay. Scoped evidence: .analysis/gptweb-bullet-vm-link.

Bullet::process_collision now has three real PlayerRecord graze progress
accessors at 0x00484850, 0x00485920 and 0x00486430. They operate on the
signed word at +0xb4 and clamp it to 0..100 after addition, on reading,
and after direct assignment, respectively. The add path preserves the
native 32-bit wrapping before clamping. The locked build and strict replay
match 87/87, 73/73 and 78/78 bytes, including the three std::clamp<int>
calls to 0x00471170. The graze-enabled byte getter at +0xb0 also has a
real definition; its complete 21-byte body matches the independently
known folded StoneEnemyController head at 0x00485A40, without duplicate
physical credit.

The continuation repaired a real Color3 class/struct tag mismatch in the
RGB interpolation providers and unified stream-one RNG storage under
progress_random. The original 28-byte stream at 0x005BA4C4 is constructed
with ID 1 by 0x00401100; CRT slot 0x0056C3C0 establishes its relative
initialization order. Both RNG owners and the lock registry now pass
52 initializer bytes and 12 CRT-slot bytes in the actual link. Scoped
source replays passed 4/4 color/VM units and 58/58 RNG-consumer units;
the two nonexact RNG consumers compiled without a new exact claim.
The 4.0f and -1.0f global aliases were unified, the distinct VM zero
tangent and GameController pointer restored, and all 11 affected exact
units passed. The two distinct read-only zero vectors retain separate
linked addresses. Evidence: .analysis/gptweb-stream-one-*.log and
.analysis/gptweb-vm-tail-link.

The Graphics process owner is now real C++ static storage rather than an
unresolved symbol. The original initializer at 0x0040AA10 registers an
exit invoker at 0x0056B3F0, which calls the 40-byte destructor at
0x004D8DA0. The defaulted destructor destroys Worker members at +0xda0
then +0xd90; all 40 bytes and both calls pass strict replay. Authored
versus compiler-generated origin remains under review, so this body is
not credited as authored exact. Native and linked objects each have
3560 bytes of writable zero storage before initialization and correct
constructor/CRT/exit bindings. MSVC emits a 28-byte startup wrapper
instead of native 43: the native wrapper explicitly clears the object
before construction. Three natural initializer spellings all emitted 28
bytes. This startup wrapper is not code-exact; no fake initialization or
padding is installed. Scoped evidence: .analysis/gptweb-graphics-lifetime.

The focused Bullet link now includes all direct Animation VM owners.
The VM's complete linked contribution replays 40,752/40,752 bytes,
including 163 internal and 558 external relocation roles, using the
actual receipt-bound COFF addends rather than solving them from target
fields. All 216 PE HIGHLOW offsets match; shifted graphics, float-value,
and Worker targets are rejected. Newly included provider batches pass
55/55, 42/42 and 18/18 strict COFF units. The Bullet parent remains
12,140/12,140 body bytes, 12,352/12,352 contiguous contribution bytes
and 132/132 EH bytes. Both large bodies now have complete direct
relocation replay in the same diagnostic link. Deeper unresolved
dependencies still require /FORCE:UNRESOLVED, and no Factory canonical
receipt is claimed. Keep the active Bullet parent at 0x0047DCF0.

The opcode-27 laser rectangle-hit methods at 0x004CBFA0 and 0x004CB970
now share a natural C++14 polar-step template imported by the focused
LTCG link. The former 36-byte argument-staging differences are eliminated:
Line 1,772/1,772 and Infinite 1,570/1,570 bytes, 71 direct calls and 65
HIGHLOW fields replay exactly, with both actual +0x28 vtable entries.
The shared sampling constants and 16 affected canonical units passed;
the three newly linked ordinary providers passed 18/18 units. Negative
map probes reject shifted call/data/vtable owners. Both Bullet and
Animation VM parents still pass the same complete replay. These two
methods remain outside ordinary-COFF canonical credit. See
[the focused evidence](LASER_LINEAR_RECTANGLE_HITS_FRONTIER.md).

Infinite Laser position publication at 0x004D7D80 now copies the input
to the live position before publishing that live value into the parameter
record. The full 68-byte virtual setter matches, and all eight units in
its affected command-method provider passed. LaserController::find_laser
at 0x00498FF0 now explicitly scopes its active-list iterator before the
null return. The previously 240-byte implementation compiles to the
native 230 bytes with 13 exact relocation fields. Eight native Enemy
ECL calls independently identify the lookup. The 13-byte unwind span
and 39-byte EH handler also structurally match the existing folded
LaserController::draw contributions and their relocation destinations;
no duplicate physical credit is claimed for these shared helpers.

BulletController::draw_group at 0x0047DB70 now matches all 273 bytes in the
focused LTCG link. Its natural C++14 rotation helper preserves the legacy
argument order and writes into the caller's float local. The isolated C++20
receiver uses /sdl- with /GS retained, eliminating the nonnative enhanced
stack cookie. All five calls and three HIGHLOW fields pass, with the actual
5,993-byte AnimationPoolOwner::draw owner linked. Shifted call/data owners
are rejected. This is a linked diagnostic, not ordinary COFF credit. See
[BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md).

The renderer classification body at 0x0044F3D0 is now the real
AnimationPoolOwner::select_draw_layer. Its existing Bullet, Player, popup,
Laser, and Graphics consumers agree on the same owner; all 83 affected
units in six providers passed. The WindowState startup owner at 0x005B6758
now has its actual 741-byte constructor at 0x00418AC0. The native Win32
frequency/counter API arguments at 0x0041B582 and 0x0041B58D establish the
two 8-byte counter slots; the unsigned quad view preserves the existing
seconds-clock calculation. The native initializer clears those slots as
two word lanes, not independent scalar uint64_t stores. The installed
constructor matches 741/741 body bytes and 746/746 complete bytes, with
all seven relocation fields; the repeat-counter constructor folds with
the existing 43-byte IntegerTriple head and adds no separate credit.
All 139 old units in 41 affected WindowState-header providers passed
(60+41+38). The static wrapper and remaining window startup routine
are not claimed exact. Evidence: .analysis/gptweb-window-ctor/.

The actual Bullet six-group draw entry now binds the shared 806-byte
classification owner and the recovered 273-byte draw-group method.
The 5,993-byte AnimationPoolOwner::draw body has all direct providers
in the same focused link: 6,316/6,316 contribution bytes, 235/235
relocation roles (82 internal and 153 external), and all 112 HIGHLOW
offsets. The 81-byte six-group caller and 746-byte WindowState
constructor contribution also match using the actual COFF addends.
The 31 newly included objects supply 46 exact replay units (34,594
coverage bytes); shifted draw-color, layer, window, and CRT-slot
symbols are rejected. The native 31-byte WindowState initializer
includes an explicit preclear that the 16-byte compiler-generated
candidate omits. Both have real constructor calls, CRT registrations,
and 8,504 bytes of loader-zeroed writable storage. Its startup wrapper
is not code-exact. The classification body's deeper graphics calls
and other transitive dependencies remain unresolved. The existing
Bullet dispatcher, Animation VM and both Laser rectangle methods
retain their full linked replay. Scoped evidence:
.analysis/gptweb-draw-boss-link/.

The 67-byte render-state setter at 0x004D9DB0 now flushes the real
AnimationPoolOwner batch and forwards the state/value to the actual D3D9
device, preserving its returned HRESULT. The previous void
declaration produced an extra NOP; eight existing shape providers already
used an integer-return thiscall ABI. All now share the real Graphics base
method rather than disconnected view declarations. The new body and both
relocations pass strict replay. The actual shared-header closure passed
240/240 units in 86 providers, including the new leaf (38+27+58+53+64).
Evidence: .analysis/gptweb-render-state-set/.

The 806-byte Renderer layer classification now calls the existing fog and
depth-write operations rather than unresolved reset aliases. The popup
draw uses the same fog operation. Both changed providers passed all nine
strict units. Seven additional providers (1,893 coverage bytes) resolve
every direct classification role; the actual linked classification,
render-state setter and draw-queue flush replay 806, 67 and 192 bytes
respectively with their actual COFF addends. Evidence:
.analysis/gptweb-classification-link/.

The 806-byte layer-classification body now uses the real fog and depth
write state transitions rather than its two disconnected method names.
The popup draw consumer also uses the actual fog transition; all nine
affected units passed. Seven additional linked providers pass all seven
strict units (1,893 bytes). The complete linked classification, new
render-state setter and queue flush compare 806/806, 67/67 and 192/192
bytes, with all 50, 2 and 4 relocation roles verified respectively.
Shifted fog, setter and flush owners are rejected. The complete focused
replay of Bullet, Animation VM/draw, the Laser rectangle methods and
window/graphics lifetime contributions still passes. The link remains
a diagnostic requiring /FORCE:UNRESOLVED for transitive dependencies.
Evidence: .analysis/gptweb-classification-link/.

The StageResource late background draw at 0x00472A30 and its actual
cdecl FunctionChain bridge at 0x00474860 now pass strict ordinary COFF
replay (732 and 13 bytes, respectively). The late pass publishes the
camera and its retained point lanes, draws renderer groups 0x27/0x28
and object layers 8-11, resets the draw cache even when object drawing
is disabled, and independently completes the fade timer. The original
hidden flag gates only the transition to hidden; the white overlay and
fade-state clears occur on both completion paths. All 30 prior units
in nine affected StageResource-header providers pass. Private compiler
evidence: .analysis/gptweb-stage-render/.

The adjacent early background pass at 0x00472D10 is now fully expressed
in maintained C++ (including both viewport-clear branches, signed frame
threshold, fade transition, overlay tint and layers 0-7). The current
1064-byte candidate differs from the 1063-byte native body by an extra
compiler NOP at +0x203. The diagnostic instruction correspondence checks
all 280 original instructions, 61 independent relocation roles and 12
internal branch edges; no code-exact credit is assigned to this body.
The real 38-byte pool tint setter at 0x00477640 and the 13-byte callback
at 0x00474870 are independently exact. The existing late pass and its
callback also replay in the same affected object (4/4 exact units).

The shared Vector3/IntegerTriple interpolation initialization head at
0x004395D0 is now bound to its maintained template implementation.
Independent Animation position/color callers and the five native
setter/Timer anchors establish the full 100-byte strict Vector3 match.
The IntegerTriple emission has the same complete structure and folded
destinations; it adds no duplicate physical credit.

The Stage background resource path (0x004BD4A0), file loader (0x00474E70),
load wrapper (0x00474E40), initializer (0x00473160), and update callback
(0x004739D0) now match 55, 555, 36, 661, and 13 bytes respectively.
The file loader restores the copied resource's three table pointers and
each object-relative pointer, loads the AnimationFile, and allocates and
clears native primitive Animation storage. The type-deducing conversion
helper is inferred from the destination pointer and table-address arguments;
all three emitted eight-byte specializations fold with the existing
placement-new return-address head. The initializer publishes the primary
or secondary background, sets the native camera, squares the actual
3100.0f cull radius, and registers the three disabled FunctionChain
callbacks. The original CP932 diagnostic strings and both allocator labels
are checked by strict literal replay. All five new units and the 34 old
units in ten affected header consumers pass. The update callback binds
the existing nonexact 473-byte update body; full TaskInfo lifetime and
resource destruction remain open. Evidence: .analysis/gptweb-stage-load/.

The Stage frame update (0x00472100) and object update (0x004739E0)
now pass 473/473 and 305/305 ordinary COFF bytes. The frame update
uses separate native fade gates, direct camera publication, and a real
named Vector3 calculation result, preserving the original stack cookie
and all 12 relocation fields. The object update uses the actual object
pointer and shared signed primitive advance, the original float-zero
anchor and rotation bit. Its six relocation fields also match.
The Stage VM and mesh updater remain separate nonexact callees.
Evidence: .analysis/gptweb-stage-update/.

The Stage mesh updater at 0x004722E0 now matches all 1,375 bytes and
50 relocation fields. Its two modes have separate grid loops, with the
native 128/448 heights, shared position pointer, real Angle phase copies,
sine-derived displacement and direct stored-angle advancement. Mode 2
uses the original postfix Timer increment. The typed scalar slot and
Angle field corrections preserve the x86 layout. All 41 previously
matched units in 14 affected header consumers pass; the nonexact script
adapter compiles after preserving its raw phase-reset writes. The
retired CPU fixture was updated for the field type but not run.
Evidence: .analysis/gptweb-stage-mesh/.

StageResourceObjectRecord::is_outside_viewport at 0x00473B20 now
strictly replays all 3,153 bytes and 39 relocations. The native uses
two separately constructed Vector3 arrays, fills the 16 points
component-wise, computes distance with the existing depth helper,
copies the file-backed identity matrix at 0x0056F7C8 and invokes the
real D3DXMatrixTranslation and D3DXVec3ProjectArray import stubs.
The floating-point distance and depth comparisons preserve the
original unordered branch behavior. The old mathematical projection
helper remains available to retired CPU experiments; no CPU suite
was run. Evidence: .analysis/gptweb-stage-cull/.

The Stage VM's referenced RenderMesh release at 0x00471210 is now
an explicit instantiation of the real allocator protocol, matching
103 bytes including all eight relocation fields. The signed Fog
interpolation duration accessor at 0x00474E20 matches the existing
template's 20-byte body; its origin remains under review, so it adds
no authored exact credit. The two affected providers pass scoped
replay. Evidence: .analysis/gptweb-stage-vm/.

The Stage VM at 0x004751B0 now has direct native owner calls, typed
instruction/mesh arguments, the integer-return ABI and inline camera
motion. The ordinary COFF candidate is 8508+144 bytes versus the native
8572+144, with the original 0x2FC stack frame and all 191 ordered call
roles independently anchored. Both allocation labels and all 17 new
camera constants match original data. The remaining 64-byte body-size
difference and code/table relocation correspondence remain open; no VM
exact credit is assigned. All 43 affected existing exact units in 16
header consumers replay. The historical CPU fixture was adjusted for the
removed camera helper but not run, and its old adapter seams and full
link remain to be reconciled. Evidence: .analysis/gptweb-stage-vm/.

StageResourceOwner now derives from the actual 16-byte TaskInfo base,
with real construction, destruction and enable methods at 0x00471480,
0x00471980 and 0x00473490 (307, 691 and 250 bytes). The ScriptState
constructor/destructor, flags constructor and compiler deleting wrapper
also pass strict replay (447, 80, 79 and 49 bytes). The four lifetime
bodies include their compiler-owned five-byte trailing extents; all
four 29-byte EH handlers and their shared 36-byte FuncInfo independently
replay. The three vtable slots bind the real scalar-deleting wrapper
through the compiler weak alias, the Stage enable method and TaskInfo
disable. The overlay constructor folds with the existing 23-byte
zero-word head. The two uncertain constructor origins stay in review;
generated wrappers add no authored credit. All 43 old units in 16
affected header providers pass. Full lifecycle execution is untested.
Evidence: .analysis/gptweb-stage-lifetime/.

The Background factory at 0x00477880 and its real allocator instantiation
at 0x00471280 pass 96/96 and 73/73 bytes. The original complete-object
locator at 0x005A3E28 leads to the class-tagged .?AVBackGroundInf@@ type
descriptor. Using the class tag (with public layout) rather than the
previous struct tag restores MSVC's 13-byte automatic initialization
call sequence. The generated autoclassinit2 body folds with the existing
31-byte head at 0x0040C080. GameController loading and all affected
providers replay: 51/51 prior units in 18 providers, plus both new
factory units. Evidence: .analysis/gptweb-stage-lifetime/.

The Stage VM at 0x004751B0 now has a complete ordinary COFF match.
Implicit list initialization of the nine Vector3 setter arguments and
explicit no-op opcodes 15/16 restore the original temporary addresses and
dispatch branch shape. Unit stage_resource_execute_script replays
8,572/8,572 coverage bytes and 8,716/8,716 complete bytes, including
191 REL32 and 157 DIR32 fields, 38 internal label roles, and both 23/13
entry switch tables. The previous nonexact candidate is superseded.
No compiler setting changes were needed. Full runtime/link integration
remains open. Evidence: .analysis/gptweb-stage-vm-next/.

The Stage inline-animation draw helper at 0x00474780 now uses its real
Graphics clip/fog/depth/viewport operations and Animation::submit_draw
rather than the earlier direct pool-draw adapter. All 212 bytes and 15
relocation fields pass ordinary COFF replay. The object-layer draw caller
already has its independent 1,119-byte exact unit.

The Screen envelope callback at 0x004244C0 now matches all 1,318 bytes
and 54 relocation fields. Natural unsigned count-to-float conversion
restores the native compiler bias table and evaluation order; both
axes consistently use the task's view_40, including the Y zero path.
This supersedes the old 1,319-byte candidate and fixed-index hypothesis.

BombController::update at 0x00477C20 and its two registered bridges
at 0x00477FB0/0x00477FC0 pass 130/13/13-byte exact replay.
The original branch bypasses the active-Bomb operations when no Bomb is
present but still increments the controller Timer; moving the increment
outside the condition eliminates the earlier extra NOP naturally.
The 42-byte active predicate now belongs to BombController itself,
and the three Card consumers use that same owner instead of disconnected
views. All 56 affected prior/bridge units in 22 providers passed, plus
the new update body. Evidence: .analysis/gptweb-bomb-update/.

BombController::can_start at 0x004780A0 now strictly matches all 131
bytes and nine relocation fields. The actual short-circuit condition
checks the Context PlayerRecord bomb count, controller active state,
current FrontInf dialogue and Context EnemyController count. This closes
one of the remaining direct calls in the 4,043-byte Player state frame.

The Player state frame's DamageHandle flag-4 operation at 0x004C1C10
now matches all 54 bytes, including both real resolver calls and the
26-byte DamageRegion bit setter at 0x0047A4A0. Both new units and all
144 prior units in 24 affected DamageRegion header providers pass.
Evidence: .analysis/gptweb-player-damage/.

The actual AnimationHandle scale chain at 0x004506B0 -> 0x00450670
now matches 53/64 bytes. The pool setter resolves the handle and writes
the two scale lanes without the direct Animation setter's dirty bit.
All 480 previously configured units in 161 affected owner-header
providers passed (the interrupted fourth batch was resumed using its
per-unit results). PlayerFeedback::update at 0x004F7210 now has its
real timer/hysteresis/scale/reset source. The native 543-byte body remains
nonexact: two zero-vector construction calls lack a demonstrated use,
and the associated frame and float argument staging remain open.
No inert local objects are introduced merely to reproduce those bytes.
Evidence: .analysis/gptweb-player-feedback/.

Player::update_state_frame retains all 3,256 matching ordinary bytes
of the 4,072-byte contribution. The true shared constants, actual
Bomb start predicate, DamageHandle operation and mapped PlayerFeedback
owner bring its independent relocation closure to 200/204 fields.
The remaining two Bomb start calls, dialogue transition and
sole-reference zero-vector anchor stay open. The real 3.5, 40, 224
float definitions and distinct constant-initialized zero Vector3
are now maintained; the changed ribbon provider passes its complete
697-byte exact replay. See docs/PLAYER_STATE4043_NATIVE_FRONTIER.md.

The Player state frame now uses the existing Stage, viewport, mesh, pi
and progress-spacing constants rather than declaration-only Player aliases.
The shared 3.5f, 40.0f and 224.0f storage is defined; the Ribbon color
calculation uses the same 224.0f owner. Its 697-byte exact unit passes.
The distinct Player zero-vector storage is defined at the source level;
its original single-use address remains an independent-binding question.
The rebuilt Player state frame still has zero ordinary-byte differences
across its 4,072-byte contribution. Five symbol bindings remain open.

BombController::start_bomb at 0x00477E30 and PlayerRecord::consume_bomb
at 0x004E1710 now pass 199/161-byte strict replay. The native writable
two-entry factory table at 0x005AEFEC has two independently checked
HIGHLOW entries; the candidate table contains both actual character
factory references, whose definitions remain open. All 666 prior units
in 111 affected PlayerRecord header providers passed after resuming
the interrupted batch. No whole-runtime linkage is claimed.
Evidence: .analysis/gptweb-bomb-start/.

Player::update_state_frame at 0x004F7430 and its actual callback
at 0x004FEDA0 now strictly replay 4,043/13 body bytes, with 4,072
complete bytes for the state frame. All 204 state-frame relocations
match. The dedicated zero-vector constant has independent native
data-boundary evidence between the 400.0f object and std::bad_cast RTTI,
plus the attested xref and complete setter role. The separate dialogue
command and feedback member identify the remaining direct calls.
See docs/PLAYER_STATE4043_NATIVE_FRONTIER.md. Dialogue transition
implementation and full runtime linkage remain open.

Bomb::start at 0x00477D30 now implements the real base virtual slot
and strictly matches 139 bytes with all ten relocations. It binds the
Context, Card refresh, EnemyData counter and Player Motion owners.
The concrete Marisa lifetime and update reconstruction is separate.

Marisa's Bomb factory at 0x00479120 and allocator at 0x004783A0
now replay 21/135 bytes, with 74-byte construction, 20-byte
defaulted destruction, 49-byte generated deletion and 53-byte
finish. The constructor uses an isolated /EHs-c- provider to
match its observed absence of cleanup registration; the allocator
retains /EHsc and all original EH contributions (29-byte handler,
36-byte FuncInfo, 8-byte unwind table and 18-byte cleanup). The actual
six-slot vtable includes the real start/update/draw/finish/event
owners. The return-one draw folds with the existing 16-byte head.
All seven previous affected units and all six new units replay.
The 1,390-byte update has maintained natural C++ source, but its
complete candidate remains nonexact; the split raw-position calls
and argument staging remain open. Reimu factory definition and
full runtime linkage are not yet closed.
Evidence: .analysis/gptweb-marisa-bomb/.

The Marisa Bomb update at 0x00478680 now passes strict ordinary COFF
replay of all 1,390 bytes and 81 relocation fields. The two separate
Animation raw-position members at 0x00478F00 and 0x00478F70 also
match 103/163 bytes with three/seven relocations. Natural direct
argument expressions and literal-pool constants recover the native
evaluation order, frame and child-loop shape without any padding.
The 208.0f and 304.0f constants have unique aligned read-only native
addresses. All three new exact units replay. The additive nonvirtual
Animation header declarations preserve object layout; the captured
regression closure is 309 providers / 1,033 prior units. All 1,033
distinct prior units have passed, including the batches resumed
after timeouts. Evidence: .analysis/gptweb-marisa-bomb-next/.
No full runtime claim.

Marisa's 500-byte start at 0x00478C00 now passes all 33 relocation
fields and the complete body. The first spawn/bind/callback sequence
has its own real lexical scope; this naturally restores both original
compiler NOPs and stack lifetime shape. See
docs/BOMB_PULSE_START500_CLOSURE.md and .analysis/gptweb-bomb-pulse-start/.

The actual Player scalar setter at 0x00479080 stores +0x20EC, not the
separate clock-scale lane +0x223C. Its two independent Enemy opcode
consumers and the Marisa update establish the owner. The existing
PlayerAccessors source now has a dedicated 29-byte strict unit, and
all seven units in that provider pass.

The Marisa update's additive Animation header closure is now fully
validated: all 1,033 prior units in 309 source providers passed scoped
cold replay, resuming only the missing providers after interrupted
batches. No duplicate physical credit for the 29-byte Player scalar
setter: the sole canonical unit is player_set_field_20ec.

The actual Session::capture_load_time at 0x004BD6E0 is now defined.
The GameController loading path uses this 45-byte member to record the
WindowState clock in Session+0x2B0 only when the game is not restarting.
The true WindowState storage is used, with all four relocations and
all 45 bytes passing strict ordinary COFF replay.

Reimu Bomb now has its real 0x14F8-byte class, including the 24-element
0xD8-byte orb array. Eleven ordinary COFF units match: orb/array/owner
constructors (166/36/102 bytes), deleting wrapper (49), allocation and
factory (135/21), array retirement (55), finish (53), start (192),
orb initialization and retirement (277/371). Native RTTI, all six
vtable slots, the folded 20-byte destructor and 31-byte autoclassinit2,
both EH handlers, FuncInfo, unwind tables and cleanup code were checked.
Generated and uncertain-origin constructors do not add authored credit.
All eleven new units passed in three cold objects, with no existing
shared-header changes. The two update members at 0x00479360 and
0x00479860 still need definitions. Evidence: .analysis/gptweb-reimu-bomb/.

The Reimu orb update's radius addition (0x0047A210, 34 bytes) and
DamageHandle position forwarder (0x004C1FF0, 51 bytes) pass strict
replay. The latter re-resolves before using the existing 37-byte
DamageRegion setter. The actual DamageRegion +0x98 read is a 20-byte
fold of the existing EnemyController capacity head at 0x0045BCF0.
The localized non-owning call views avoid expanding unrelated shared
header regression scope; their final owner declaration unification
remains open. Both new units passed in one cold object.

The complete Reimu orb update (0x00479360, 1,279 bytes) and owner frame
update (0x00479860, 1,456 bytes) now pass strict ordinary COFF replay.
The native radius and speed arguments are staged directly from their
literal pools; the two new 0.7f and 0.9f anchors have unique aligned
read-only occurrences. Reusing the actual orb pointer across the
activation and update loops restores the original 0x88 owner frame.
The orb's target-acquisition condition gates only the refresh, not
the subsequent stored-handle check. The owner retires an exhausted
orb and continues to the next loop element, rather than merging the
position-forwarding branch. Those real control-flow corrections close
the remaining branch differences, with the native 0x98 orb frame.
All 70/75 relocation fields match in two cold objects. Together with
the earlier eleven lifecycle units and two leaves, both character
factory definitions and the concrete Reimu virtual bodies are now
present. The localized call views and full runtime linkage remain
separate work. Evidence: .analysis/gptweb-reimu-bomb/.

Fixed a source-file newline regression in AnimationParticleGridUpdate2884.cpp:
the RNG-owner edit had serialized 163 physical line breaks as literal
backslash-n characters inside a line comment, leaving the translation unit
without its update definition. Restoring actual line breaks preserves the
real progress_random owner and all existing C++ expressions. The scoped
particle probe now emits the complete 2,888-byte candidate again, with
99/99 call and 25/25 data roles verified. The original 2,884-byte function
remains nonexact; no new exact credit is claimed.

NativeParticleGridGroup::update at 0x0045C360 is now ordinary COFF exact
(2,884 bytes, 768 instructions, 99 REL32 and 25 DIR32). Natural direct polar
expressions and literal radii restore native argument staging. The actual
flat four-channel union restores the native packed-color stack home and
the displaced vector/receiver locals. All 99 call offsets align, and the
independent role checker plus canonical cold replay pass. No shared-header
or compiler profile changes were necessary. The previous NONEXACT frontier
is superseded; see docs/ANIMATION_PARTICLE_GRID_UPDATE_2884_ESI_POLAR_LIFETIME_CONVERGENCE.md.

The folded 45-byte Timer::changed body is independently identical to
the existing Cursor::changed head at 0x0045D030. Polygon motion and the
three Ribbon group updates now call the actual Timer member instead of
their unresolved borrowed gate declarations. All 12 units of the Timer
provider and all nine affected Polygon/Ribbon units, plus the new
particle grid update, passed scoped replay. No duplicate physical credit.

Three previously undefined scene/loading operations are now exact:
Graphics::set_next_scene_4be250 (25 bytes),
Graphics::preload_stage_music (211 bytes), and
release_scene_task_4217c0 (42 bytes). The music preload uses a real
256-byte path, scoped suffix pointer, and the native sound command.
The release helper uses the actual TaskInfo virtual lifetime; its
97-byte allocator release and 27-byte destroy_at contributions fold
with the existing Bomb heads and add no duplicate credit. All three
new units replay in one cold object, without shared-header changes.

The InputInf frame poll at 0x0041FE80 and device-state accessor at
0x00421950 now replay all 762/32 bytes and 33/1 relocations. The real
InputDevice button-state member folds to the independently identified
17-byte head at 0x00421970; no extra physical credit. The two four-element
InputButtonState arrays have their actual process storage, with both
28-byte native startup constructors checked. The 39-byte EH handler,
36-byte FuncInfo, eight-byte unwind table and cleanup also match.
Graphics now calls the real integer-returning InputInf member instead
of its void borrowed view. All 110 prior units in the 17 affected header
providers passed (reusing the freshly built Title object after timeout).
Evidence: .analysis/gptweb-input-frame/.

The actual InputInf allocation and creation at 0x0041F830/0x00422B00
now match 73/96 bytes. Natural class value initialization emits the
original 0x2EF8 allocation and folded 31-byte autoclassinit2. The factory
uses the native pad.cpp label, publishes the initialized owner and
releases failed startup through TaskInfo. Graphics startup now references
the real typed factory result. Both new units and all 19 GraphicsPasses
units pass in two cold objects. Evidence: .analysis/gptweb-input-factory/.

The original system-dialog input path now has its complete WinMM and
XInput implementation: map_input_mask (0x004204A0, 98 bytes),
poll_legacy_joystick (0x00420760, 550), poll_system_input
(0x00420580, 471), and initialize_legacy_joysticks (0x00420F80, 189).
All four bodies and 48 relocations match in one cold object. Actual
JOYINFOEX/JOYCAPSW/XINPUT_STATE SDK records reproduce the native
thresholds, input history and Graphics bit 12 operations. The two
JOYCAPSW records at 0x005B9EF0 are defined; native initialization
arguments and WinMM IAT identities establish their anchors. The
larger startup/configuration dialog callers remain open.

The native startup configuration dialog is now complete ordinary COFF exact:
show_startup_dialog (0x0041AE70, 1546 bytes), startup_dialog_procedure
(0x0041ABE0, 655), read_startup_dialog_choices (0x0041AB30, 169), and the
raw-input registration leaf (0x0041A1B0, 76). The explicit ten-element
selection initializer, SDK message lifetime and positive startup condition
recover the original large frame. The HID report and confirmation button
share the native commit branch. WM_CLOSE clears the handle unconditionally.
The three initialized writable radio/scale tables match all 120 bytes.
Actual WindowState dialog accessors fold to the existing 17/22-byte heads;
no duplicate credit. All 145 relocation fields across the four new bodies
match. All 141 prior units in 43 affected WindowState header providers pass.
The original callback pairs array allocation with scalar sized deletion;
this exact reconstruction retains that native mismatch and has not been
runtime-tested. Evidence: .analysis/gptweb-startup-dialog/.

InputDevice and Title keyboard reads now use the real WindowState::active
byte at +0x68. The frame controller and screenshot use WindowState::flags
at +0x2090, and GameController creation/frame/release plus Title activation
use WindowState::input_latch at +0x2100. The screenshot uses the actual
process_input_views array. This replaces unresolved duplicate global
declarations with the real storage owner. The XInput mask region at
0x005AE220 has twelve supported button masks and eight zero words before
the independently referenced keyboard-code table at 0x005AE270. The
maintained 20-slot writable array matches all 80 initialized bytes; its
extent is inferred from this data boundary rather than a source declaration.
All 66 affected units across eight providers pass, including the 3490-byte
InputDevice poll and 45 Title units. The independent screenshot verifier
also passes with the corrected object path and owner addends.

The main startup's named-instance mutex initialization at 0x0041C020
now matches all 188 bytes and 14 relocations. Its actual HANDLE at
0x005B8890 lies just past WindowState. The two wide startup buffers
are consistent with MAX_PATH+1 capacity and the original MAX_PATH API
limits. The duplicate-instance diagnostic and SDK imports are bound.
WindowState::initialize_paths at 0x0041B4F0 now matches all 902 bytes
and 61 relocations. It records the three system settings and performance
counters, builds the actual per-user and module paths, and reuses the
same c_str pointer local. Both EH cleanups, unwind entries, FuncInfo and
42-byte handler match. Seven separate STL contributions independently
match their native constructor/append/parent/move boundaries. The
204 affected WindowState units in 49 sources pass after resuming the
interrupted replay without recompiling the fresh Title object.
Evidence: .analysis/gptweb-window-startup/.

DiagnosticAllocator::DiagnosticAllocator at 0x0041F5B0 now matches
all 53 bytes. Defaulting DebugMemoryResource on its first declaration
restores the original value initialization (out-of-line defaulting
was user-provided and suppressed the ten-byte preinitialization).
Its actual 31-byte constructor now emits in DiagnosticAllocator.cpp;
the old physical unit retains its identity. The existing host fixture's
duplicate allocator constructor is removed in favor of the real body.
All 11 units in the two direct resource/allocator providers pass cold
replay. The source graph has no other production construction of either
type, and the existing COFF constructor-symbol inventory agrees.
Transitive header includers without constructor use were not rebuilt;
269 object paths were absent from the broader COFF inventory. The
legacy host fixture and full linked runtime remain untested.

The Direct3D startup/device chain now has six exact ordinary COFF
units: Direct3D creation (0x0041C320, 180 bytes), HAL/reference device
creation (0x0041C1A0, 319), WindowState device initialization
(0x0041C3E0, 838), the two COM release methods (0x0041A200 and
0x0041A240, 50 bytes each), and the actual device output slot
(0x0041CA70, 17). All 107 relocation fields in these six bodies
match. The 17/22-byte Direct3D getter/setter fold to existing heads
and add no duplicate credit. The actual writable resolution table
at 0x005AE150 matches 128 bytes, bounded by the startup radio and
scale tables. The native resolution retry body at 0x0041C730 now
has its complete 697-byte natural source and all 52 relocation roles
match. Seven ordinary stack-home bytes still differ: the first
GetDeviceCaps rate is stored but unused in the native function; its
candidate slot follows the subsequent temporaries instead of preceding
them. The retry body remains nonexact, with no exact credit.
The additive owner declarations retain layout and existing overloads.
All six new units and 75 prior units in 17 direct Graphics/WindowState
lifetime, configuration, frame and startup providers passed cold replay.
Transitive includers outside that directly relevant scope were not
rebuilt. Evidence: .analysis/gptweb-device-startup/. The main startup
body and full runtime device reset remain open.

The startup configuration/diagnostics and renderer reset chain now has
six further exact game bodies. DiagnosticLog::clear_text (0x00419BE0,
20 bytes) preserves the error flag; show_errors (0x00453220, 157) appends
the shutdown separator and converts CP932 into the native Unicode error
dialog only if needed. Configuration::save (0x0041AA70, 184) writes the
real 176-byte record through the filesystem path and existing file
writer. Graphics::load_configuration (0x004DC1C0, 836) restores defaults,
validates the original file size/version/options, reports the original
diagnostics, and persists the resulting configuration. Separate if
branches and the shared defaults/options labels reproduce the original
control flow without artificial instructions. All 75 relocation fields
in the loader match. Both configuration methods' handlers, unwind
tables, FuncInfo and destructor funclets pass
`scripts/verify-startup-configuration-eh.py` after the two source units
are built; these compiler contributions are not additional authored
game heads.

Renderer loss (0x0041DBE0, 221) and restoration (0x0041D9F0, 322)
now share the existing AnimationPool reset-hook interface. A natural
std::array range loop emits the original unchecked begin/end calls
(both complete STL leaves independently match); a switch on the
two-bit texture kind emits the original restoration branch structure.
The real ANM header width, height and format fields are at +0x0A,
+0x0C and +0x0E. Managed textures remain untouched. The three existing
window present/scheduler callers now call the common interface instead
of duplicate borrowed class declarations and all three retain exact
bodies. The full Renderer storage layout is still unresolved.

The 50 canonical units in 18 directly relevant configuration,
diagnostic, startup, resource and animation providers pass cold replay;
the separate five-unit/four-object renderer reset and caller replay
also passes. The nonexact ANM group parser compiles with the refined
header. Broad transitive includers and the linked runtime were not
rebuilt or tested. Evidence: .analysis/gptweb-main-support/.

The 697-byte resolution retry remains seven stack-home bytes away from
exact. Four more variants (separate assignment, early declaration,
standalone discarded API return and declaration before GetDC) failed:
all assignments retain the same seven-byte difference, while discarding
the return produces only 694 bytes. The maintained source was kept
unchanged. The first native GetDeviceCaps return's stack home is still
the blocker. The 2537-byte main startup remains the next large target.

### Startup font, callback and sound ownership checkpoint

The 3,437-byte glyph-font initializer at 0x00416D20 now matches its
complete body and all 148 relocations, including 41 CreateFontW sites,
two font enumerations and the three native selection paths. The
original 22-handle table and font probe storage have typed definitions.
The FunctionChainController shutdown (349 bytes), destructor (62),
allocation (129) and release (97) also match; the actual process_chain
owner is defined. Native EH handlers, cleanup funclets and folded
allocator support were compared separately.

SoundStream.hpp restores the SDK-backed 0xA0 WaveReader, 0x88 CSound
and 0xA8 StreamingSound layouts. The native buffer pointer follows
MSVC's natural vptr alignment, not a synthetic field. Twelve sound
lifetime contributions pass canonical replay; the native WaveReader
and CSound destructors include their naturally emitted trailing CC
bytes in comparison without counting those bytes as function coverage.
Deleting wrappers, destroy_at and folded allocator contributions were
checked against the complete native extents, without duplicate credit.
The 252-byte SoundInf::stop_stream and 373-byte SoundInf::shutdown
now implement the real notification-thread and device retirement.

WaveReader file open (327 bytes), read (347), CSound buffer recovery
(194) and StreamingSound reset (349) also pass strict replay. The
complete natural C++ candidates for WaveReader::reset and
CSound::fill_buffer emit 388/396 and 539/540 bytes respectively. The
former still lacks two native discarded seek-result stores and the
file-base BSS producer at 0x005C0004; the latter lacks the original NOP
after the discarded reset call. Neither is credited as exact. The
SoundDeviceOwner allocation specialization emits 57/67 bytes after
the actual noexcept constructor is established; the missing native
zero-initialization helper remains unresolved. The constructor itself
folds to an existing physical head and receives no duplicate credit.

These checkpoints are 18bedc93, 65df38e6, ebb6bd06, 38e2bb4d and
3095b131. Scoped cold replays passed 14, 20, 12, 19 and 16 units in
their respective batches (overlapping units are rechecked, not new
coverage). Private native exports, structural comparisons, EH evidence
and replay logs reside under .analysis/gptweb-startup-next/. The
whole-project replay and linked runtime were not exercised. Continue
the 2537-byte main startup with the remaining renderer and sound
initialization dependencies; the complete memory-stream factory and
sound poll dispatcher still need maintained source.

### Render reset and screenshot pipeline checkpoint

At `cfc53431`, the 1954-byte window device reset initializer
(0x0041A2C0) became strictly exact, superseding the earlier 1911-byte
frontier. Actual float fog values, a scoped density local, and a reused
distance local restore the native GS cookie and scope transitions. All
92 relocations and the three existing presentation callers replayed.
Explicit void casts did not restore the missing NOPs in the sound
notification or fill functions; do not insert dummy instructions.

The four CSound fade updates at 0x0045A050, 0x0045A0C0, 0x0045A130 and
0x0045A1A0 now match in full (`886a35b9`). The real attenuation local
accounts for the original stack use.

The screenshot pipeline at `d4c9c08e` restores the native BITMAPINFO
and ImageCodecInfo allocations, encoder search, GDI+ PNG save, and
bottom-up BGR conversion worker. The worker uses actual RGBQUAD and
RGBTRIPLE SDK types, rather than byte-index arithmetic; the loop starts
at height minus one. All five functions match, with their owned EH
records independently checked. The existing 574-byte screenshot
dispatcher now calls the actual Graphics member and remains exact.
The 425-byte capture parent at 0x004DE040 is a complete maintained
419-byte candidate; its switch exit and worker argument stack home
are unresolved. Passing a temporary to the current lvalue-reference
Worker::start overload does not compile; preserve the real signature.

Evidence is under .analysis/gptweb-sound-tail/. Scoped cold replays
passed 44/44, 4/4 and 22/22 units. The main startup and the sound
poll/notification discrepancies remain open, as does a linked runtime.

### Main startup candidate and snapshot closure

The 425-byte screenshot capture at 0x004DE040 is now exact
(`10460344`), including all 26 relocation fields. The original
temporary worker argument binds naturally to a const-reference overload.
Its 176-byte Worker body and EH data agree with the existing physical
head; the nested SDK jthread constructor still differs (120/150 bytes).
No duplicate physical function credit is taken. The complete screenshot
capture, conversion and PNG save chain now has exact authored bodies.

Graphics::save_configuration at 0x004DD910 is exact (255 bytes,
19 relocations and owned EH records; `16c0025d`).

MainStartup.cpp now owns the four-argument WinMain lifecycle
(`7cac0fe6`). The candidate compiles to 2539 bytes under the pinned
C++20 /Od /GS /EHs-c- profile, versus 2537 native bytes; /EHsc emits
additional unwind scaffolding. The complete ordinary startup, message
dispatch, device recovery, mode transition, restart and shutdown paths
are represented. The constant-return call to 0x004111E0 is not yet
identified at source level and is omitted. The renderer's native
0x7D40E94-byte owner still lacks a complete lifetime implementation;
the actual allocate_object/release_object specializations are declared,
not instantiated against the empty borrowed view. The main root remains
nonexact and cannot yet be linked as a complete game startup. The
instance setter folds to the existing 21-byte native body. Native
startup dialog, instance mutex and graphics shutdown signatures now
include their original unused parameters and retain exact replay.

The 80-byte SoundInf::update_streams dispatcher now calls all four
fade updates in original order (`d9920fac`). The existing scene update
and shutdown bodies call the actual SoundInf::poll and update_streams
members instead of unresolved borrowed aliases; both callers remain
exact. The poll itself remains nonexact.

Evidence: .analysis/gptweb-startup-resume/ (including main-second-diff.txt,
capture.json, worker-const.json and scoped replay logs). Continue the
renderer owner layout and main codegen frontier, rather than allocate
an invented renderer object. Scoped replays passed 24, 18, 24 and 43
units; the sound enqueue test passed. No whole-project replay or linked
runtime was attempted.

### Renderer owner lifetime closure

The native 2794-byte renderer constructor at 0x00447E00 now matches
its complete 2799-byte COFF contribution, including five naturally
emitted trailing alignment bytes, all 177 relocations, and the original
no-unwind EH records (`e3d38784`). AnimationRendererStorage has the real
0x7D40E94-byte extent: 65536 pooled animations, 1048576 textured vertices,
65536 colored vertices, the worker, resident animations, intrusive
lists, file slots, matrices and observed scalar members. The constructor
registers the original 52 callbacks. The 113-byte record and 45-byte
group constructors also match. The one-element group-array constructor
and pool iteration aliases were independently compared without extra
physical credit.

At `fbc73b7c`, the same owner replaced the destructor-only overlay.
The 138-byte destructor (143-byte comparison), 73-byte allocation,
97-byte release, destroy_at, sized deleting wrapper and preclear helper
match. MainStartup.cpp calls the real typed allocation/retirement
specializations. Its complete candidate remains 2539 versus 2537 bytes;
the folded constant-return call and remaining codegen differences are
open. Unknown scalar roles, the inferred uncolored quad-template
layout and existing borrowed-view interfaces still require semantic
review; no linked game or renderer runtime was exercised.

The sound device's native class key restores its missing /sdl
preclear and exact 67-byte allocation (`1df2f197`). WaveReader::reset
now retains the two original seek-result stores in one DWORD local,
matching all 396 bytes and four relocations (`834b9e83`). The file
base at 0x005C0004 is zero-initialized BSS; its two direct PE references
are reads, but indirect producers have not been ruled out.

Evidence: .analysis/gptweb-pool-lifetime/. Scoped replay batches passed
101, 55, 28 and 37 units. The 697-byte graphics configuration retry
still has the same seven ordinary stack-home byte differences; the
main startup and sound poll/notification remain nonexact.

### Main startup, sound dispatch and streaming closure

The complete 2909-byte SoundInf::poll at 0x004277F0 now matches
its 2948-byte contribution including the nine-entry switch table
and native alignment (`d764925f`). The original shared retirement
counter, retry branch and negative-effect request continue recover
the final stack homes and branch layout. All 122 relocations, diagnostic
strings, table targets and both unwind cleanup records were verified.

The 1310-byte StreamingSound::handle_notification, 540-byte
CSound::fill_buffer and 71-byte StreamingSound::change_track are
exact (`0ff7faa6`). Natural scopes around Unlock and WaveReader::reset
recover the original scope-transition instructions; the track-change
routine retains its original HRESULT initialization. Notification
handler EH and unwind metadata match independently.

MainStartup.cpp now matches the complete 2537-byte WinMain at
0x0041E7D0 under C++20 /Od /GS /EHs-c- (`c7993c60`). The native
device-reset branch, window size expression, shared message-loop
counter and teardown scopes restore the final codegen. The discarded
call to 0x004111E0 uses the independently matched folded
std::numeric_limits<uint32_t>::max identity. Its original source
spelling is not established. All 258 relocations replay, including
the real renderer owner allocation and retirement from the previous
checkpoint. The 17-byte PMR set-default-resource wrapper, 46-byte
allocator deleting wrapper and 21-byte instance setter were compared
separately without duplicate coverage.

Scoped cold replay batches passed 6, 23 and 18 units. Evidence is
under .analysis/gptweb-main-closure/. The 244-byte notification
thread candidate still has two swapped unused local stack homes
(offsets 0x19 and 0x99); moving declarations, changing their integer
types and hoisting MSG did not resolve them. The RIFF chunk scanner
still differs at four index-scaling bytes; array-reference and
array-header variants did not improve it. Both remain nonexact.
The 697-byte graphics device configuration retry also remains
nonexact. Whole-game linkage, runtime execution and Factory
independent acceptance were not performed.

### Viewport, HUD feedback and renderer vertex resource closure

At `288baeab`, the 435-byte camera recomputation (0x004D9F60),
285-byte viewport selector (0x00477520), and 132-byte cross product
(0x004D9680) became exact. The camera preserves the original direction
copy, eye and target addition order, and normalizes the cross product
into vector_30, not vector_0c. The viewport selector clears its cached
state before publishing the original raw point lanes. The two existing
viewport sources now have canonical source mappings.

At `aa0192a7`, PlayerFeedback::update (543 bytes at 0x004F7210)
became exact. The two native zero-vector constructor calls have no
observed later reads; their semantic roles are unknown. Separate scoped
Timer receiver aliases, the original timer branch and scale argument
evaluation restore all 29 relocations and the native body.

At `ba591eae`, the 2143-byte renderer resource initializer at
0x0044D020 became exact, with all 49 relocation fields. The real
AnimationRendererStorage member at +0x6000E1C is now a typed
IDirect3DVertexBuffer9 pointer. The native nine-quad managed buffer
uses 20-byte SpriteCorner records and the original column-major copy
order. The independent 96-byte global vertex template at 0x005AEF80
matches its original initialized white color lanes and zero coordinates.
Graphics startup now calls the actual owning member. The constructor,
allocator, destructor and WinMain remain exact.

Scoped cold replay batches passed 8, 5 and 27 units. Evidence is under
.analysis/gptweb-stage-frontier/. The 1063-byte early background pass
still emits 1064 bytes: multiple natural branch and scope alternatives
did not remove the extra transition instruction. EnemyState::update_mesh
still emits 1548/1649 under its strict floating-point profile; the
unconsumed radius-conversion byte's source role remains unknown.
The failed source experiments were reverted to their existing
maintained candidates. The device retry and sound-thread frontiers
are unchanged. Whole-game linkage and runtime remain unverified.

### ANM texture upload, postload and retirement

The embedded texture creator (579 bytes, 0x0044D9D0) and texture
refresh (293 bytes, 0x0044DC20) are exact at `a9e654db`. The original
16-byte embedded texture header, signed dimensions, scaling and D3DX
surface operations are represented. Refresh retains the native embedded
offset calculation and surface finalizer, including its unusual repeated
offset addition.

At `653eb90c`, the 504-byte incremental file postload, 236-byte
readiness query and 226-byte animation template preparation match.
The complete version-eight ANM group postload at 0x0044E350 is now
maintained source but remains nonexact (1454 versus 1436 bytes).
All texture-selection branches, sprite descriptor writes and script
offset publication are represented. The remaining mismatch is the two
scale coefficient stack homes and consequent displacement encoding;
moving the scalars, declaring them inside the loop, using const locals
or a two-float aggregate did not improve the result. Array indexing
increased the contribution. The original initial zero store is retained;
its source-level purpose is unknown.

At `530517c7`, the 408-byte per-frame renderer postload scheduler
and 62-byte vertex-buffer release match, and Graphics update/shutdown
now invoke the owning AnimationRendererStorage members. The native
1/65-second time budget requires /fp:strict to retain the division.
The 88-, 54- and 95-byte timestamp operations use real std::chrono
time points at native offsets +0x50 and +0x90. The 451-byte
steady_clock::now and dependent chrono SDK contributions were compared
without claiming extra authored coverage. The scheduler EH handler,
FuncInfo, unwind table and cleanup match.

Scoped cold replays passed 4, 30 and 25 units; the final postload
source-only recheck passed its three exact units after the unsuccessful
scale-local experiments. Evidence: .analysis/gptweb-renderer-retirement/.
Full-game linkage, runtime and Factory independent acceptance remain
unverified.

### Loading scene, progress owner and ASCII startup

The ANM group preload at 0x0044EBF0 is now exact (336 bytes,
`12d5ebd9`), including the original initial result store and the three
native CP932 diagnostics. The postload group at 0x0044E350 remains
nonexact; a two-float union did not solve its scale-coefficient stack
homes, and that experiment was reverted.

`f50db892` restores the actual 0x61C-byte LoadingInf owner, its worker,
resident animation and signal-file slots. The ten exact heads include
the 524-byte background loading routine, 152-byte initialization,
207-byte construction and 215-byte destruction. The assignment inside
the signal-file failure check is important for its native stack home.
The constructor/destructor EH records, vtable slots and folded release
and worker-start entries were checked. The nested SDK jthread
contribution is still 120 versus 150 bytes; no exact credit is claimed
for it. Graphics now uses the restored loading owner.

`e1bb434a` supplies the progress manager's allocation, release, creation
and retirement (309 bytes). The native class-key preclear and constructor
failure cleanup match. All affected ProgressSaveManager symbol identities
were updated consistently, without changing the owner layout.

`357c69b6` restores the ASCII destructor (466 bytes), initialization
(387), queue compaction (424), layer drawing (365), transition drawing
(117), allocation, creation, enable and six callbacks (2155 bytes over
14 heads). The original if/else threshold order, cached intrusive end
iterator, counted subrange operand order and explicit continue branch
resolve the respective codegen differences. The destructor EH and
FuncInfo, scalar deleting wrapper, virtual slots and folded container
and allocator entries were compared. The frame update is maintained but nonexact (251 versus 259 bytes);
the folded empty member call at 0x0040E5E0 has unknown source identity.
No fabricated empty member was added.

Scoped cold replays passed 16, 26, 95 and 39 units respectively.
Evidence: .analysis/gptweb-anm-closure/. Full-game linkage, runtime and
Factory independent acceptance remain unverified.


### Japanese text job and cache

The real 0x684-byte TextJob owner, allocation and retirement are restored
at `d89b55e5`. Job drawing, preparation, anchor handling and the atlas
search are exact at `e0db643a`. At `40aaa6f7`, the 709-byte texture
rectangle and its independent 64-byte identity matrix match.

At `2e8fe9d8`, the 1,823-byte JPrintf cache, 334-byte asynchronous
callback and 30-byte formatting wrapper match, including complete
relocations and owned EH. The original typed two-word glyph extent
preserves the 274-byte measurement body. Capture construction and
outer erased-callable support replay without additional authored
credit. The inner empty-notification constructor remains 93 versus
102 bytes. See [Japanese text cache reconstruction](JAPANESE_TEXT_CACHE_RECONSTRUCTION.md).
The 5,639-byte ASCII text-line renderer at 0x0046D300 is now exact
(`5774971f`), including its 5,848-byte complete contribution and all
224 relocation fields. The geometry setters at 0x00470B40 and
0x00470E90 are exact (`d83ae6c2`); the X setter is a verified fold.
See [ASCII per-character rendering](ASCII_GLYPH_RENDER_RECONSTRUCTION.md).
The 87-byte EH-enabled PMR default constructor and two SDK callees
now have canonical support units (`82b86c02`); no-EH COMDAT selection
at link time is still open. The separate ASCII frame update remains
251 versus 259 bytes; the original empty member's identity is unknown.
The next useful work includes that update identity, nested empty-lambda
forwarding, or graphics reset. The ANM postload frontier is now closed
as described below.


### ANM postload and notice scene

At `e95263fb`, the 1,436-byte ANM group postload at 0x0044E350
became exact by recovering the actual SpriteData members at offsets
0x50 and 0x54. The two disputed scale coefficients are not independent
stack locals. Store them in the sprite record before publishing it.
All 30 relocation fields, CP932 literal data and the unsigned conversion
constant were checked.

At `70e63396`, the 138-byte native Cursor constructor matches with
its natural five-byte alignment. The real noexcept constructor is
in CursorConstruction.cpp under the EH-enabled profile; the other
Cursor methods retain their original canonical profile. Its owned
EH data and dependent constructors were compared independently.

At `d729f9cb`, the 0x130-byte NoticeInf owner replaces the provisional
title/Graphics receiver. Construction, destruction, allocation, creation,
initialization, asynchronous resource loading, update callback, interrupt
and animation spawn match. The native vtable slots, lifetime EH records,
folded methods and allocator support were checked without claiming
duplicate physical functions.

At `bcad8bef`, NoticeInf::update at 0x004DECF0 matches its 2,379-byte
body and complete 2,428-byte contribution (two native jump tables,
122 relocation fields). The original animation-handle assignment,
phase exit and preload scope account for the remaining codegen
differences. Three Cursor operations, the animation texture-record
accessor and the secure image-name formatter also match. NoticeText.cpp
owns the actual 25 pairs of CP932 PMR strings. Its 1,018-byte generated
initializer, 35-byte destructor, 154 initializer relocations, handler,
FuncInfo, unwind table and 49 cleanup funclets match. Those two compiler
support units do not increase authored coverage.

The original initial Vector3 has no observed later read; its native
construction is retained. The five empty-completion std::function
constructors still emit 93 rather than 102 bytes, as with the earlier
Japanese-text callback. The centered-text callee at 0x0044ADD0 remains
nonexact. The reconstructed notice owner and update therefore do not
establish a fully exact dependency closure or a tested running scene.

Scoped cold replays passed 16, 36, 59 and 48 units respectively.
Evidence: .analysis/gptweb-anm-next/. Full-game linkage, runtime and
Factory independent acceptance remain unverified.

### Option scene and text submission

At `c761a8c9`, the actual 0xA4-byte OptionTaskInf owns its cursor,
three timers and position. Ten native lifetime, registration, transition
and sound-volume functions match. TitleInf and Graphics now use its
typed owner pointer. The original destructor saves configuration.
The native 20-byte shutdown diagnostic has its own named array; this
avoids confusing the COFF literal pool's alignment gap with the
adjacent PE source label. Its entire string was independently checked.

At `728dddbb`, the 2,291-byte update state machine became exact
(2,468-byte complete contribution, six switch tables, 203 relocations).
The original signed-byte volume arithmetic and the if/else path for
returning to the menu account for the final differences. All display
mode cases, input queries, key configuration launch, save and retirement
are retained. KeyConfigTaskInf itself remains an outstanding callee.
At `4ced78b1`, the 1,670-byte draw path (1,736 compared bytes, two
switch tables, 149 relocations) and 332-byte shared menu entry style
also match. OptionTaskText owns six label pointers and ten CP932
display descriptions. All sixteen literal contents and pointer slots,
and the 80-byte shake table, were independently checked.

At `ff25b60e`, the 294-byte text submit at 0x0044FFF0 became exact.
The GDI core returns the actual trivial two-word extent in EDX:EAX,
not a scalar uint64_t. Direct aggregate return in both submit paths
naturally restores the original incoming callback cleanup and its two
previously missing NOPs. The 2,227-byte core retains all 2,316 compared
bytes, all 90 relocations and full EH ownership with the corrected
return signature. The submit's nine relocations, handler, FuncInfo,
unwind table and cleanup contribution match as well.

Scoped replay passed 10/10 lifetime units after the literal fix,
11/11 update-related units, 62/62 drawing-related units and 13/13
text-submit units. The first lifetime replay also checked the existing
TitleInf, Graphics and sound consumers before reaching the diagnostic
literal failure. The 586-byte centered-text renderer and 578-byte ASCII
renderer remain nonexact in the SSE expression. The option update now uses the reconstructed key-configuration task
described below. Evidence:
.analysis/gptweb-option/.

### Key configuration scene

At `f63cbd6a`, the real 0x114-byte KeyConfigTaskInf owns its Cursor,
three 32-byte edit arrays, three Timers, position, routing selection
and state fields. Eleven lifetime and dispatch functions match, including
the 339-byte constructor and 201-byte update dispatcher with its
original switch table. The virtual slots, owned EH data and folded
allocator/lifetime methods were checked. OptionTaskInf and Graphics
use the typed current_keyconfig owner.

At `cbb98da5`, the original InputInf routing and selected-device
accessors, device-kind predicates, raw button accessor, both eight-slot
binding copy directions and 301-byte conflict/swap edit match. The
shared default InputBindings object uses the actual existing native
constructor; its 16-byte compiler-generated static initializer matches
without authored coverage credit. InputInf::device_count is a verified
folded 17-byte accessor, not another physical function.

At `d70cbee5`, the 1,526-byte device-selection update and 2,272-byte
binding-edit update match their complete 1,548- and 2,292-byte
contributions. Both five-case switch tables and all 211 relocations
are anchored. Keyboard handling precedes the pad branch, uses the
native integer pressed flag, and shares the real save label.
The 72-byte selectable virtual-key table matches the original PE.
The persistent and live binding records retain the original separate
subrecord copy order.

At `6a418ac1`, the 1,584-byte binding drawing function, 1,335-byte
controller-selection drawing function and 181-byte locked input-name
lookup match. Two separate coordinate additions and direct nested
text expressions recover the original float and temporary lifetimes.
The lookup has the native no-EH profile and uses its original
ten-byte fallback formatter. Seven text pointer tables, totaling
300 slots (including 256 keyboard and 12 XInput names), match their
original pointed-to string contents and order. All 242 relocation
fields across these three functions were checked independently.

Scoped cold replay passed 18, 36, 25 and 27 units respectively.
Evidence: .analysis/gptweb-keyconfig/. Full-game linkage and runtime
have not been exercised. The HelpInf scene is now reconstructed as described below. The
remaining centered/ASCII text floating-point expression mismatches
and graphics device configuration remain useful frontiers.

### Help scene

At `bcb5399e`, the native 0x140-byte HelpInf owns a Cursor, Timer,
14 animation handles, page resource pointer and its 128-byte image
name. Fifteen lifetime, resource loading, callback and animation
operations match, including the 252-byte constructor, 154-byte
destructor, native vtable and EH records. The original handle assignment
and early return from unsuccessful ANM loading are retained. TitleInf
and Graphics now use the actual typed current_help owner. The folded
draw/enable and allocator support were independently compared without
additional physical coverage credit.

At `a37e4f17`, the 2,072-byte page navigation and resource-loading
state machine matches its complete 2,096-byte contribution. All 99
relocation fields and the six-entry switch table were verified.
The image filename uses the native one-based page index. Independent
direction exits and the original cancellation branch recover the
native stage convergence without artificial instructions.

Scoped cold replays passed 65/65 lifetime/consumer units and 21/21
update-related units. Evidence: .analysis/gptweb-help/.

Fifteen bounded ASCII width-expression/compiler-profile controls did
not improve the five ordinary SSE register bytes in the 578-byte
natural-conversion candidate; the maintained 574-byte source was
restored. The 586-byte centered-text body remains nonexact in
evaluation order. Four additional declarations of the first device
refresh result all leave the same seven stack-home differences in
the 697-byte configuration function. Neither source was changed.
Full-game linkage, runtime, and independent Factory acceptance remain
unverified.
