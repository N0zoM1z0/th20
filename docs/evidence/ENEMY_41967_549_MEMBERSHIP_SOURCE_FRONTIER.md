# CORE/RECON-1156 — natural-C++ Enemy opcode 549 intrusive membership query

Opcode 549 now lives in `src/EnemyStateExecuteOpcode.cpp`. The list lookup completes before the VM destination is resolved, and the result is zero-extended to a full 32-bit store.

## Original native branch

The locked TH20 1.00a Steamless PE case is `0x00495D7F..0x00495DDE`: **95 bytes / 20 x86 instructions / 4 direct E8 calls**, SHA-256 `94b89a73ee263e02923ec465dfaada31723c147463a95e99b68fe07b02e77b87`.

| Native call site | Target | Role |
| --- | --- | --- |
| `0x00495D8B` | `0x00412730` | Context's cached EnemyController getter body |
| `0x00495D9E` | `0x004AB080` | `EnemyState::integer_argument(1)` |
| `0x00495DB6` | `0x0049BF00` | complete 244B `EnemyController::has_identifier` |
| `0x00495DCC` | `0x004AA9E0` | late `EnemyState::integer_argument_destination(0)` |

## Restored evaluation and write order

1. Read and cache the live `EnemyController*` from `state.context`.
2. Read integer operand 1.
3. Call the real `EnemyController::has_identifier(uint32_t)` on the cached owner. This is the full intrusive-list traversal with native iterator cleanup and full 32-bit Identifier32 comparison.
4. Only after the predicate returns, resolve integer destination 0.
5. Write the `bool` result as a full 32-bit `0` or `1`.

The order matters: operand evaluation may retarget Context, but the native predicate still runs on the previously cached EnemyController; destination resolution is deliberately late. The source does not substitute `find()`, an early destination lookup, or a fake membership service.

## Scoped verification and exactness boundary

`scripts/verify-enemy-live-owner-opcodes-source.py --object <dispatcher.obj>` checks the locked PE and pinned caller, including native operand order and call roles. See [the 12-function argument forwarding boundary](ENEMY_ARGUMENT_FORWARDING_BOUNDARY.md) for the operand and destination accessors.

This is a source fragment, not a standalone original function. No parent byte credit is added. The 41,967B Enemy root now has a partial C++ entry (CORE/RECON-1196); remaining inline cases and whole-root equivalence are still NONEXACT. No full cold replay was performed.

## Maintained root-host integration

The focused dispatcher verifier now rechecks selector index 95, the complete
95-byte/20-instruction branch and all four ordered E8 targets. The ASan/UBSan
root host executes the production membership helper, checks its cached Context
receiver, operand-1 identifier and late full-word destination write for true
and false results. The root fixture uses a narrow `EnemyController::has_identifier`
boundary; the actual 244-byte intrusive query was independently replayed
**14/14** in its one affected canonical object. The 41,967-byte root remains
NONEXACT and receives no case-byte credit.
