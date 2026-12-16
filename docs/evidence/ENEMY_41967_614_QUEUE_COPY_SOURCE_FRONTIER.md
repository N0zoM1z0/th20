# CORE/RECON-1149 — natural-C++ source for Enemy ECL opcode 614 queue copy

Opcode 614 now lives in `src/EnemyStateExecuteOpcode.cpp`. The current
check preserves the 19 ordered roles and unsigned advances; see the
[dispatcher frontier](ENEMY_41967_DISPATCH_TABLE_FRONTIER.md#inline-queued-shot-record-copy-614).

## Original native case evidence

The locked TH20 1.00a Steamless PE audit `.analysis/core207-native-op614-audit.json` confirms the exact case interval `0x004925C7..0x00492803`: **572 bytes / 129 x86 instructions / 19 direct E8 calls**, SHA-256 `86502facaafd3ae67358babf1d91fb44682ce14248911264714d48ccf29ebfa9`.

The 19 original call destinations form this multiset: two integer-argument reads; two end/begin iterator pairs; two `std::distance` calls; two PMR forward-list resizes; two compiler-emitted iterator zero initializations; two `std::advance` calls; two iterator dereferences; and one `EnemyQueuedRecord::operator=` call at `0x0048BC00`.

## Restored algorithm and state semantics

1. Read destination index with `integer_argument(0)` and source index with `integer_argument(1)` **before any list mutation**.
2. Query end then begin, compute the original unsigned size comparison, and resize to `destination+1` only if necessary.
3. Repeat the end/begin/distance/resize sequence for `source+1`, preserving destination-before-source growth order.
4. Advance to the destination, save that iterator, then restart the cursor at begin and advance to the source. Both counts are unsigned. Copy the full source record into the saved destination.

This is a full record copy, not a swap, raw `memcpy`, ShotParameters-only copy, or metadata COW clone. The destination's previous shared owner may be released, and the destination receives a copy of the source's real `shared_ptr<EtamaArgInf>`; the source record and its metadata remain unchanged. Same-index copy uses the real copy-assignment self-assignment behavior.

The final call is the already accepted whole-exact **119B `EnemyQueuedRecord::operator=`** (CORE/EXACT-206). It copies the complete 76B record: shared_ptr owner, 40B ShotParameters, `field_30`, and both 12B position vectors. The helper's 119B body is reused as a real typed method, not reimplemented.

## Scoped verification and exactness boundary

`scripts/verify-enemy-queue-copy-opcode-source.py --object` compares the
locked PE's 19 ordered calls with the pinned dispatcher object and also
checks the unsigned advance specialization.

This is a source fragment, not a standalone original function. No `config/functions.csv` mapping or parent byte credit is added. The 41,967B Enemy root now has a partial C++ entry (CORE/RECON-1196); remaining inline cases and whole-root equivalence are still NONEXACT. No full cold replay was performed.

## Maintained root-host execution closure — CORE/RECON-1249

The maintained ASan/UBSan Enemy dispatcher host previously returned false
from a test-only execute_enemy_queue_copy_opcode stub. CORE/RECON-1249 removes
that stub and links the real 614 helper plus the existing whole-exact
EnemyQueuedRecord::operator= source.

The root test exercises the actual std::pmr::forward_list<EnemyQueuedRecord>
owned by EnemyState and the actual 119B typed copy assignment. It verifies
the full record: shared_ptr<ShotMetadata> ownership, every ShotParameters
field, field_30, and both Vector3 values. The source metadata owner and its
BulletCommand vector remain shared and unchanged; the destination's previous
owner is released. Same-index self-assignment preserves the original owner
count. Separate cases exercise destination growth and source growth.

A referenced second-operand exception is injected after the first VM index
has been read. The helper must leave the original two-node queue and both
record images untouched, proving both indexes are read before either resize.
The verifier independently rechecks the immutable native 572B / 129-head /
19-E8 case and the natural-C++ COFF call sequence: two integer reads,
destination end/begin/distance/resize, source end/begin/distance/resize,
independent iterator advances/dereferences, and the final typed assignment.

The maintained root verifier now compiles 33 locked-profile i386 COFF
source units and executes the helper under ASan/UBSan. The existing
EnemyQueuedRecord assignment was replayed affected-only: 1/1 exact,
119/119 bytes. No full cold replay, standalone-function mapping or
41,967B parent byte credit is claimed.
