# StoneEnemyController lifetime

Game destruction's `0x00513CC0` call retires StoneEnemyController, not an
unidentified HUD object. The existing `process_stone_enemies` getter and native
startup publication independently bind its global slot at `0x005C6118`.
The maintained controller already has its complete `0xB4` layout and exact
90-byte constructor. Its lifetime now uses that actual type in
`src/StoneEnemyControllerLifetime.cpp`.

| Entry | Address | Body | Full contribution | Origin |
| --- | --- | ---: | ---: | --- |
| Controller destruction | `0x00511A30` | 186 | 191 | Authored |
| Global retirement | `0x00513CC0` | 32 | 32 | Authored |
| Scalar deletion | `0x00512090` | 49 | 49 | Compiler |
| Controller destroy_at | `0x00511900` | 16 | 16 | Library |
| Controller allocator release | `0x00511770` | 97 | 97 | Pending |
| Noexcept handler | `0x00568D50` | 39 | 39 | Compiler |

The destructor traverses the actual intrusive record list and releases each
record through the shared allocator. Its named list reference, iterator,
end pointer, link and record locals reproduce the native frame. StoneEnemyRecord
retains its existing trivial destruction: its unconditional destroy_at call
shares the complete empty fold at `0x0040C6B0`, followed by lock-slot-1 scalar
storage release. No record destructor, link-detach or animation-retirement
operation is added to this path.

Controller release uses a different specialization. Its 16-byte destroy_at
calls the generated deletion wrapper with flag zero; the wrapper invokes the
186-byte destructor and retains the native `0xB4` sized-delete branch for flag
one. The outer 97-byte allocator instance performs its usual null gate,
destruction before locking, scalar storage release and cookie check. The
32-byte global wrapper calls it unconditionally and then clears the global
pointer. The generic allocator instance remains origin-pending and adds no
authored credit.

The source preserves the controller destructor's implicit noexcept behavior.
Its complete 39-byte handler and shared 36-byte FuncInfo at `0x005A91B8` agree;
there is no iterator unwind table on this path. The proof also includes all
five compiler-owned INT3 bytes after the destructor and the complete shared
record allocator, empty destroy_at and intrusive-helper folds. The handler is
added to the boundary ledger as a separately proved compiler contribution.

Game now calls `destroy_stone_enemy_controller` directly. No shared header or
layout changes. Validation scope is the new provider and Game's three existing
units: nine units in two providers. Attested listings, private source, full
proof `accept_stone.py`, canonical replay and protected hashes are retained
under `.analysis/gpt61-game-final-retirement/`. The canonical product is
`build/gpt61-game-final-retirement/Stone.obj` with its adjacent receipt.

All nine fresh complete canonical comparisons and the independent release/EH
proof pass after serial low-priority builds. Game's complete destructor,
metadata and vtable proof passes with the actual Stone call. The target and
1,280 unaffected canonical objects/receipts retain their hashes. Other existing
provider evidence is reused because no shared input changes.
