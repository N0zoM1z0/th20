# Game allocator and initialization-policy origins

Seven existing complete game bodies receive authored credit after fresh
selected-unit replay. The native control-block RTTI independently names
the global DebugAllocator specialization; its actual allocation and release
implement project lock-slot-one policy, not a standard-library allocator.
The original callers reach those exact specialized bodies. The previously
checked allocation EH state releases the same lock.

Three interpolation operations have only project-owned typed aliases,
including the native Bullet cooldown clear and context/window field setters.
The TextLine array element constructor contains the original alignment
policy; the configuration constructor explicitly selects bit seven and
preserves uninitialized high bits. The source spelling of initializers
is inferred; the selected defaults themselves are project-specific.
The game owner/algorithm is distinct from pure memberwise lifetime support.

| Address | Bytes | Game role |
| --- | ---: | --- |
| 0x004848B0 | 138 | Project DebugAllocator specialization uses actual recursive lock slot 1 and scalar new for 88-byte native control blocks |
| 0x00485240 | 77 | Project DebugAllocator storage release uses lock slot 1 and scalar delete |
| 0x0049C260 | 21 | Project interpolation duration reset folded with Bullet collision cooldown clear |
| 0x0041DE90 | 22 | Project interpolation duration assignment folded with game window/input/context fields |
| 0x0041DF50 | 22 | Project interpolation duration assignment folded with game animation/window/player fields |
| 0x0046ABA0 | 219 | Original 320-byte text queue record sets game alignment defaults to one and initializes all other observed fields |
| 0x004B9B80 | 137 | Game configuration bitfield defaults preserve high bits and set bit seven |

Seven strict units pass in four refreshed objects. No source or match-unit
inputs changed. Private evidence: .analysis/gptweb-origin-99/game-selected.json
and game-replay.log. Ambiguous zero-only lifetimes and mixed SDK aliases
remain pending.
