# Whole Enemy dispatcher control flow and compiler tables

**Later [CORE/RECON-716](ENEMY_41967_NATIVE_LASER_OPCODE_CASE_GRAPH.md) independent original PE check:** original 704-byte compressed opcode map and 174 real PE HIGHLOW case pointers were reverified from the immutable target. Native opcodes 702/703/711/713 map to selectors 154/155/163/165 and all four genuine LaserType0/1/2/3 construction/destruction branches. This confirms those older opcode identities without giving the still-nonexact 41,967B parent original body credit.

Batch counts and open-work statements describe the checkpoint documented here.
For present acceptance and remaining work, read the [current handoff](../RE_HANDOFF.md).

EXACT-065 closes the complete direct animation sub-dispatcher 00496B90/967,
including its nineteen-entry table and actual parameter protocol. Its 1,044-byte
compiler contribution is separate from the still-pending 0048C010 root. See
[the animation checkpoint](EXACT_ENEMY_ANIMATION_RECONSTRUCTION.md). Reuse these
actual interfaces during whole-root integration; no partial root credit follows.

EXACT-063 subsequently closes the five actual temporary construction/destruction
owners and ShotMetadata move assignment, including complete PMR/EH support.
That checkpoint had453units/86objects/85406bytes; the whole dispatcher and queue/
factory protocol remain pending. See EXACT_ENEMY_TEMPORARY_RECONSTRUCTION.md.
The CORE-062 graph and counts below record the historical investigation.

CORE-062 continues the complete 0048C010 dispatcher. This is a native protocol
and boundary investigation; no new source function or exact unit is accepted.
The accepted graph remains 442 units / 84 objects / 84,017 comparison bytes.

## Full native graph

CORE208 additionally integrates the complete original **252-byte**
Enemy opcode 632 (62 native instructions / ten calls) into the *same*
41,967-byte whole-root draft. Two ECL integer reads precede the genuine
396B exact COW selector and real PMR command-vector resize. The original
command's `script` receives the **borrowed pointer to EclInstruction+0x1C**
without copying script bytes. **324** new true-owner/pointer-identity/
exception cases raise whole-root O2/UBSan and ASan+UBSan passes to
**44,554/44,554**, covering **141 values / 109 original primary heads**.
The native root remains machine-code nonexact. See
[opcode 632 whole-root integration](ENEMY_WHOLE_ROOT_OPCODE_632_SCRIPT_POINTER.md).

CORE207 integrates the complete original **572-byte Enemy opcode 614**
(129 native instructions, 19 original calls) into the same 41,967-byte
source-draft root. Both ECL index arguments precede independently ordered
PMR queue resizes; the actual native-exact 119-byte
`EnemyQueuedRecord::operator=` copies the complete record rather than
swapping pointers. **308** new real owner, shared-copy, early error and
614→602→700 COW tests raise the full-root GCC UBSan and ASan+UBSan
host to **44,230/44,230**, covering **140 values / 108 native primary
heads**. The full original root itself remains machine-code nonexact.
See [complete opcode 614 queue copy](ENEMY_WHOLE_ROOT_614_QUEUE_COPY.md).

CORE205 integrates *three distinct complete original Enemy native heads*
into the same 41,967-byte full-root source draft: opcode 602 (181B/43
instructions), 603 (189B/43 instructions) and 604 (213B/51 instructions).
Their actual 305B byte-exact ensure-only queued selector, raw type/color
writes, float XY stores and independent angle normalization now execute,
including failures after earlier writes. **483 additional** full-owner
cases yield **43,922/43,922** complete GCC O2/UBSan and ASan+UBSan
host passes, covering 139 opcode values / 107 original primary heads.
The native complete root remains byte nonexact. See
[602/603/604 whole-root integration](ENEMY_WHOLE_ROOT_602_604_QUEUED_PARAMETERS.md).

CORE204 now adds the *complete 593-byte* original Enemy opcode 601
(136 native instructions, 16 independently verified calls) to the **same
whole 41,967-byte Enemy source draft**. Its actual 305B ensure-only
`EnemyState::shared_shot`, two original real **26B scalar setter** calls,
0.9f position gate and copied shared metadata into the still-open **339B
Bullet firing producer** are tested. **314** new cases bring the intact
85-TU GCC O2/UBSan and ASan+UBSan complete-root tests to
**43,439/43,439**, covering 136 opcode values / 104 primary heads. The
original entire root remains x86 nonexact. See
[whole opcode 601 integration](ENEMY_WHOLE_ROOT_OPCODE_601_BULLET_FIRE.md).

CORE/EXACT-203 closes the complete **26-byte native BulletController
scalar field setter** at `0x0049C740` with zero relocations, called twice
by the still nonexact original **593-byte opcode 601**. All **35/35**
actual `Bullet.hpp` affected native units across six source providers
passed strict scoped cold replay, retaining the 20B Bullet file getter and
151B EnemyController resource selector byte-exact. The 41,967B Enemy root
remains unchanged; see
[real opcode 601 Bullet field dependency](ENEMY_BULLET_SCALAR_601_DEPENDENCY.md).

CORE202 adds the original whole **403-byte opcode 600** queued record
reset into the *same entire 41,967-byte Enemy boss draft*. It uses the
accepted 396B native COW selector and real `ShotParameters` and
`EtamaArgInf` value/move semantics, rather than zeroing the full 76B
record. The native record's `vector_34.z` remains bitwise preserved.
**152** new cases give **43,125/43,125** complete-root O2/UBSan and
ASan+UBSan host scenarios, now covering **135 opcode values / 103 native
primary heads**. The whole original Enemy root remains nonexact. See
[the complete opcode 600 reset audit](ENEMY_WHOLE_ROOT_OPCODE_600_RESET.md).

CORE201 integrates those two separately exact queued selectors into the
*same complete 41,967-byte Enemy source-draft host*: all unhooked 609–612,
700/701, 702/703 and 711/713 routes call the **real production 396B COW**
method. Direct ensure-only tests also invoke the **real production 305B**
method. Old injected-failure tests remain explicitly private.
**42,973/42,973** O2/UBSan and ASan+UBSan whole-host cases pass with
230 new ownership/record/VM-exception tests. The original 41,967-byte native
root remains nonexact, despite its full-host behavioral integration. See
[real accepted selectors in the complete Enemy root](ENEMY_WHOLE_ROOT_EXACT_QUEUED_SELECTOR_INTEGRATION.md).

CORE/EXACT-200 now closes **both original EnemyState queued metadata
selectors**: the 396B native writable COW function `0x00498B80` and the
305B ensure-only function `0x00498D10`. Their authentic `forward_list`,
shared `EtamaArgInf` and two-pointer record/value return ABI now produce
**701/701 original code bytes and 38/38 native relocation anchors**, after
all **112/112** affected native units across **20** source objects strictly
replayed. The current 41,967B whole Enemy root is **still nonexact** and
its older CORE199 host has *not yet* linked these new production methods.
See [complete queued selector byte-exact reconstruction](ENEMY_QUEUED_SELECTORS_EXACT_RECONSTRUCTION.md).

CORE199 additionally integrates two complete larger Laser opcode heads
in the **same entire 41,967-byte Enemy source draft**: opcode 711
(619 original bytes / 141 instructions) and opcode 713 (611 bytes /
137 instructions). Real LaserType2/3 parameter owners, 0.9f position
semantics, PMR command deep copies, COW metadata and late Context dispatch
are exercised, including actual calls into the separately byte-exact 474B
Laser creation and 75B registration methods. **42,743/42,743** whole-host
GCC13 UBSan and ASan+UBSan cases pass; the original Enemy root remains
**machine-code nonexact**, covering 134 effective values / 102 original
primary heads of 174. See
[whole-root 711/713 Laser branch integration](ENEMY_WHOLE_ROOT_711_713_LASER_TYPED_CREATION.md).

CORE198 independently re-attests the queued-parameter branch integration adds two complete
original Enemy primary heads, **opcode 700 (269B / 59 native instructions)**
and **701 (289B / 67 instructions)**. The same whole-root draft now covers
**132 effective opcode values / 100 native heads**, with 337 new real queue
record/COW/VM operand scenarios. The current **42,424 / 42,424** O2/UBSan
and ASan+UBSan complete-root fixture tests pass. No canonical native
replay was required because no production source changed; the whole
**41,967-byte Enemy original remains machine-code nonexact**. See
[complete 700/701 queued-parameter audit](ENEMY_WHOLE_ROOT_700_701_QUEUED_PARAMETERS.md).

CORE196 now executes that exact 474-byte LaserController creator and its
independently exact 75-byte registration **inside the same complete Enemy
root host** for original 702/703, while retaining all prior cases.
**1,146** new scenarios (including 96 genuine original Enemy-to-factory
paths) bring the complete-root fixture to **42,087 / 42,087** O2/UBSan and
ASan+UBSan tests. Four concrete 92-byte allocation factories remain explicit
private boundaries, and the entire **41,967-byte Enemy root remains
machine-code nonexact**. See
[whole-root real Laser creator integration](ENEMY_WHOLE_ROOT_REAL_LASER_CREATOR_INTEGRATION.md).

CORE/EXACT-195 now closes the **entire 474-byte** native
`LaserController::create_laser` at `0x004D47F0`, consumed by opcode 702/703.
The accepted source matches **474/474 original instruction bytes** plus the
compiler's complete 2-byte alignment and 16-byte 4-entry switch table:
**492/492** native original compared bytes and **21/21** independently
grounded relocation targets. All **223/223** exact native units from the
33 actual header-affected source providers passed strict scoped cold replay.
Four concrete type factories and the **41,967-byte** whole Enemy boss remain
open. CORE192's older 40,941-case host still captures this newly exact
callee and must be updated explicitly before claiming it executes there.
See [the complete LaserController creation native proof](LASER_CONTROLLER_CREATE_WHOLE_EXACT_RECONSTRUCTION.md).

CORE192 extends the same complete-root source candidate with **two large,
distinct native Laser shot cases**: opcode702 (682B/153 instructions) and
opcode703 (787B/176 instructions). Their real typed Laser temporary owners,
record/metadata COW pair, 0.9f position gate and copied PMR commands are
now exercised. The host covers **130 values / 98 native primary heads** and
**40,941/40,941** O2/UBSan and ASan+UBSan scenarios. The 474B Laser
factory remains a captured boundary, so the 41,967-byte boss root is **not
codegen exact**. See
[702/703 complete-root Laser integration](ENEMY_WHOLE_ROOT_702_703_LASER_CREATION.md).

CORE191 now links the **real already accepted 151-byte**
`EnemyController::animation_file` into the entire Enemy source-draft host,
instead of its former fake selector. With the original 555 calling path,
**146 additional tests** exercise real four-route lookup, signed bounds,
nested Context owners, Stage failure and native callback ordering. All
**40,638/40,638** complete-root UBSan and ASan+UBSan fixture cases pass;
**the original 41,967-byte boss remains nonexact**. See
[real-selector full-root integration](ENEMY_WHOLE_ROOT_REAL_FILE_SELECTOR_INTEGRATION.md).

CORE188 corrects the native 396B/305B queued selector result to a pair of
record and metadata pointers, verified through their 55B native pair
constructor and whole caller, not a by-value `shared_ptr`. The unchanged
128-value / 96-head whole-root draft now passes **40,492 / 40,492**
O2/UBSan and ASan+UBSan host scenarios, adding 631 actual COW/ensure-only
owner cases. **Neither selector nor the complete root is byte exact.** See
[the selector ABI and COW audit](ENEMY_QUEUED_SELECTOR_PAIR_COW_RECONSTRUCTION.md).

CORE187 subsequently integrated the larger 609–612 shared head, whose
complete **1,457-byte / 314-instruction / 29-call** native branch updates
real ShotMetadata/BulletCommand PMR storage. The active private whole-root
host now covers **128 effective values / 96 primary heads** with
**39,861/39,861** GCC13 O2/UBSan and ASan+UBSan (vptr excluded) cases.
Its original 396-byte queued-owner/COW selector remains a captured boundary.
See [the shared command-family native and host audit](ENEMY_WHOLE_ROOT_609_612_SHOT_COMMAND_INTEGRATION.md).
No Enemy root byte-exact credit was issued; the same 174 original heads remain.

CORE186 subsequently integrated original opcode 555 (its separately
byte-verified 20B Bullet animation-file getter and 388B native caller
control flow) into the *same* entire root host. That intermediate private draft
covered 124 opcode values / 95 primary heads with 38,973/38,973 whole-root
host cases. See [the native 555 and integration audit](ENEMY_OPCODE_555_EFFECT_RECONSTRUCTION.md).
**The 41,967-byte native root, switch tables and EH are still nonexact.**

The locked PE and attested Ghidra listing agree on all 8,896 instructions over
41,967 body bytes. The signed opcode is reduced by 300 and unsigned-range checked
through 1003. The 704-byte compressed index selects 174 distinct primary heads:
173 nondefault heads cover 224 opcode values; the normal default covers 480.

Normal paths initially left four indirect branches and 240 instruction heads
unresolved. Independently reviewing the rank switches closes four nested tables:

| Opcode | Indexed jump | Table | Pointers | Native rank bound |
| --- | --- | --- | ---: | ---: |
| 529 | 00491F68 | 00496978 | 4 | 3 |
| 530 | 0049203C | 00496988 | 4 | 3 |
| 570 | 00492123 | 00496998 | 8 | 7 |
| 571 | 004922AB | 004969B8 | 8 | 7 |

The jump operands, preceding unsigned bounds, Ghidra data xrefs and every decoded
pointer independently establish these tables. Argument reads occur before
argument-destination resolution. The last listed rank and the unsigned default
share the final argument branch. An indexed argument calculation in the reference
adapter does not establish the original nested switch emission.

With these explicit bindings, the 174 case paths reach 8,856 instruction heads.
The remaining 40 are exactly the entry/prologue/primary dispatch sequence through
0048C0AD. There are no unresolved indirect jumps, external successors or unselected
primary entries. Calls are recorded but not traversed; implicit exception paths
are a separate protocol. Case paths share the normal exit, and opcodes309..312
can enter the common300-family body. Reachable sets are not disjoint function
contributions and cannot justify partial exact credit.

The complete direct-call inventory contains 1,264 sites and 236 distinct targets.
55 canonical entry addresses cover 590 sites. Physical aliases and library support
are excluded from these navigation counts; they do not measure root completion.

### CORE144 handoff dependency refresh

Against the unchanged CORE/EXACT-143 graph of 896 units, the private navigation
audit revalidates the complete body SHA-256 and every recorded E8 call encoding
and destination against the locked PE. There are still 1,264 sites / 236 targets;
90 canonical entry addresses now cover 749 sites. This refresh supersedes the
CORE-062 dependency coverage count for navigation only. It accepts no dispatcher
source, compiler extent, authored origin or partial exact credit.

The read-only audit source and result are
`.analysis/core144-enemy-dependencies.py` and
`.analysis/core144-enemy-current-dependencies.json`. Reuse this bounded inventory
when resuming the complete root; original boundary and EH evidence below remains
applicable.

CORE145 continues actual whole-root source construction for the movement family
and accepts the required complete raw random-word dependency. Read the
[movement source frontier](ENEMY_DISPATCH_MOVEMENT_RECONSTRUCTION.md) for its
bounded host checks and current dependency inventory. The production root and
its complete compiler extent remain open; no switch fragment is accepted.

The subsequent 500..575 state-family catalog now has complete canonical phase
and timeout producers, implicit record defaults and four STL access/growth
support units. See [phase protocol](ENEMY_PHASE_PRODUCER_INVESTIGATION.md).
These dependencies add no partial dispatcher credit; complete state-family
control flow and the remaining real receiver owners are still open.
The CORE151 private whole-root draft contained 90 values / 61 heads after the
phase/counter, drop, health/boss/parameter and ten Card paths. The [state opcode frontier](ENEMY_DISPATCH_STATE_RECONSTRUCTION.md)
retains phase/counter evidence; the [drop protocol](ENEMY_DROP_PROTOCOL_RECONSTRUCTION.md)
records the actual Item-backed producers, caller order and nonexact scatter boundary.
The [health and boss state evidence](ENEMY_HEALTH_BOSS_STATE_RECONSTRUCTION.md)
records checked publication, real storage and exception write order.
The [Card caller protocol](ENEMY_CARD_STATE_RECONSTRUCTION.md) records decoding,
live metadata, cached receivers and the genuine unimplemented Card producers.
Later whole-root source work and its remaining state paths are recorded in
[rank destinations and script-time control](ENEMY_RANK_CONTROL_RECONSTRUCTION.md);
use the current handoff for live acceptance.

## Comparison extent still needs compiler ownership

The native body ends at004963FE. A single NOP at004963FF precedes the main
696-byte pointer table00496400 and704-byte index table004966B8. The four nested
tables add96bytes and end at004969D8. The raw contiguous block is therefore
43,464 bytes, followed by eight INT3 bytes before the next entry004969E0.

This corrects the earlier two-table inventory. All five pointer tables, the
compressed indices, alignment and trailing-byte attribution must be reconciled
with the complete cold COFF contribution. Neither43,464 nor a shorter prefix is
an accepted comparison size yet. Do not omit the nested tables or silently drop
the eight trailing bytes merely to obtain a match.

The native EH handler at005694AC decodes42bytes and references FuncInfo005AA704.
Its observed flags are1, distinct from the flags5 nonthrowing constructors.
Five unwind entries at005AA728 point to11-byte cleanup thunks00569470/47B/486/491/49C.
State stores associate them with opcode600 and laser opcodes702/703/713/711.
The cleanup targets are47C450,47C4B0,47C490,48B890 and48B8B0 respectively.
Actual temporary record ownership and complete compiler/EH replay remain open;
do not add a nonthrowing root contract or use raw trivial replacement records.
Ghidra has no function membership for the handler, so these observations come
from read-only decoding of the independently locked PE, not repaired database data.

## Reproduce the complete case audit

```bash
scripts/repo-python scripts/audit-dispatcher.py \
  --entry 0x48C010 --size 41967 --jump-table 0x496400:174 \
  --index-table 0x4966B8:704 --opcode-base 300 \
  --nested-table 0x491F68:0x496978:4 \
  --nested-table 0x49203C:0x496988:4 \
  --nested-table 0x492123:0x496998:8 \
  --nested-table 0x4922AB:0x4969B8:8 \
  --ghidra-export .analysis/exact055-enemy-range.asm \
  --output .analysis/core062-enemy-case-catalog-complete.json
```

Each nested binding must name the actual indexed JMP operand and complete valid
instruction destinations. Unknown indirect branches, unselected table entries
and disconnected instructions remain explicit. Synthetic tests cover shared
case tails, opcode aliases, disconnected code, external/indirect branches and
invalid table/operand bindings; they contain no original game bytes.

Private evidence includes core062-enemy-case-catalog-complete.json,
core062-enemy-dependency-inventory.json, the attested nested-table xrefs and
argument/owner exports, and core062-enemy-exception-info.json. A natural C++ draft
of the four rank statements is kept privately for whole-root integration; it is
not a separate function, compile target or accepted partial dispatcher.
Continue with actual destination wrappers, shared shot metadata and four real
laser temporary owners, then the complete natural dispatcher source/COFF replay.
