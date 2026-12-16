# Enemy ECL opcode 517 — ScreenInf creation fragment

Native jump-table case `0x43` (opcode 517) now lives in
`src/EnemyStateExecuteOpcode.cpp` and uses the exact ScreenInf factory.

## Original case and operand order

- Selector index: `67`
- Native block: `0x00493F8E..0x00493FF1` (99 bytes, 25 instructions)
- Ordered native calls: `0x004AB080` three times, then `0x004250F0`
- Operand reads: integer argument 2, then 1, then 0
- Factory call: `screen_factory_4250f0(1, arg0, arg1, arg2, 0, 0, 0)`
- Return: the factory result is discarded and the opcode returns zero

The source uses three explicit locals so the native reverse operand-read order
is not hidden inside function-argument evaluation. The pinned case keeps the same 99-byte extent and the native argument order.

## Existing callee reuse

`0x004250F0` is already the whole 81-byte `screen_factory_4250f0` C++ match,
including its original process allocator, diagnostic string, ScreenInf
initialization call and relocation destinations. Opcode 517 adds no duplicate
credit for that callee and is inline code within the 41,967-byte dispatcher, not
a separately accepted native function.

## Focused verification

`scripts/verify-enemy-live-owner-opcodes-source.py --object <dispatcher.obj>`
checks both the native branch and pinned caller, including the seven
arguments and caller stack cleanup. The dispatcher remains nonexact.
