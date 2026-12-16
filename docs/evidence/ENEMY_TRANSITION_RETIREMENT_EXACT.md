# Enemy transition retirement

`EnemyController::retire_for_transition` at `0x004A80F0` reproduces its
complete 362-byte native contribution, 107 instruction heads and 21
independently bound relocations. Its maintained source is
`src/EnemyControllerTransition.cpp`.

The method retires animation-file indices 25 through 32 using the existing
eight-entry array's size and the shared file-retirement interface. It then
destroys every Enemy through the process allocator. The intrusive iterator
remains alive during each destruction so a disappearing node can update its
pending link. The iterator is destroyed before handle and name clearing.

Next, the method fills all 16 Enemy handles with zero, clears the PMR name
vector, disables the two TaskInfo callbacks, and resets `field_cc`,
`data.field_34`, `data.field_30` and the EnemyCounters subobject in native order.
It does not release animation-file objects or the script loader here. The
vector clear destroys its strings while retaining its storage.

## Construction and shared code

The handle fill requires the real integer constructor on EnemyHandle. Its
complete 24-byte emission matches the existing word-constructor fold at
`0x004142A0`; the existing PackedColor instance remains the canonical physical
owner. EnemyHandle retains its four-byte layout, default construction,
copy/assignment behavior and identifier-resolution protocol.

The complete 97-byte Enemy allocator instance and 27-byte virtual destroy_at
fold agree independently before the owning call is compared. The 123-byte
handle fill_n shares the existing color-fill fold. Its Seek helper retains
the previously reviewed external interface described in
[Effect lifetime](EFFECT_LIFETIME_EXACT.md); that auxiliary specialization is
not assigned new exact credit.

The PMR vector graph is proved from complete emitted functions and independent
native locations, including the 28-byte string stride, allocator access,
string destruction and generated deletion. Seven new support units accompany
the authored method:

| Entry | Address | Body | Full contribution |
| --- | --- | ---: | ---: |
| Animation-file array size | `0x004AB9F0` | 16 | 16 |
| Enemy handle-array fill | `0x004AA960` | 31 | 31 |
| Loaded-name vector clear | `0x004AA770` | 116 | 116 |
| PMR string range destruction | `0x004A18A0` | 95 | 100 |
| Allocator string destruction | `0x004A2980` | 17 | 17 |
| String destroy_at | `0x004A29B0` | 16 | 16 |
| Generated string scalar deletion | `0x004A4000` | 46 | 46 |

These support contributions have library/compiler origins and add no authored
bytes. Existing physical folds receive no duplicate units.

## Exception handling and verification scope

The iterator's full EH graph matches: an eight-byte cleanup plus five owned
INT3 bytes at `0x00568670`, the 39-byte handler at `0x0056867D`, and the
44-byte unwind table/FuncInfo contribution at `0x005A9F1C`. Its two data
relocations are independently resolved. The string helpers' four complete
shared handlers and their 36-byte FuncInfo records also agree. Every source
function extent and branch is reconciled with the attested Ghidra listings.

The EnemyHandle declaration's captured include closure selects 107 existing
units in 27 providers. Eight new units select 115 units in 28 final providers.
All 115 fresh canonical comparisons pass after serial low-priority builds.
Twenty old providers retain their complete COFF contents except timestamps.
The remaining providers pass their selected complete comparisons and twelve
complete consumer EH graphs; Game destruction's full code, metadata and vtable
proof also passes. The target and 1,224 unaffected canonical products retain
their hashes. Fresh Line/Infinite rectangle candidates retain all 1,808/1,606
bytes and 73/63 relocation records, respectively, and remain nonexact.

Evidence is retained in
`.analysis/gpt61-enemy-transition/`, including `accept_transition.py`, native
listings, include selections, protected hashes, `replay.log`,
`canonical-proof.log`, `consumer-eh-proof.log` and `rectangle-proof.log`. The canonical
object is `build/gpt61-enemy-transition/Transition.obj` with its adjacent receipt.
