# Cursor stack, Title exclusions and menu state

The cursor save and restore methods use a standard-allocator deque for their snapshot stack. Push, top, pop and empty reach the same four-element block layout as the Trophy PMR deque, but the two allocator paths differ: the cursor map and blocks scale the count before standard allocation or sized deallocation. The original checked map growth binds both wrapped copy spans and the zeroed slots. The game-owned Title cursor separately appends to its exclusion vector, skipping duplicates and advancing past excluded selections.

The native uninitialized pointer copy at `0x004C52E0` jumps over a compiled element-wise fallback. Ghidra lists the bulk path but not the 82-byte fallback. Independent PE decoding confirms the fallback's loop, the guard's finish-pointer updates, the common epilogue and the absence of incoming edges. The linked one-state handler calls the guard destructor at `0x004C5690`. The Title vector's growth uses the same verified rollback handler as the result cursor vector.

The menu leaf routines retain the original record stride and state checks. Its draw adapter is bound by the callback operand in the task registration. Title construction binds the original cursor bounds and the four flag clears.

The 52 reviewed entries cover 4,142 primary bytes and 402 further alignment bytes. The attested calls, independent decoding and per-entry bindings are in `.analysis/origin-boundary/cursor-deque-and-vector/`.
