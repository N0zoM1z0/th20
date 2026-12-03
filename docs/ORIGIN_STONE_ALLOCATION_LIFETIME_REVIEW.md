# Weapon-stone factories and constructors

Sixteen original caller stubs pass a relocated `game/weapon*.cpp` diagnostic to the game's `DiagnosticAllocator`. Each factory allocates and clears the same storage, then passes it to a constructor that installs the exact RTTI class named by the diagnostic. This binds the sixteen factories and sixteen concrete constructors to game source. Their common base constructor installs the `StoneBaseInf` vptr and initializes the two embedded timers.

The review covers 3,104 body bytes and 240 trailing alignment bytes. Each factory's one-state unwind action deletes the same allocation with the original size, from 56 to 152 bytes. Shared unwind records were checked without counting them again. The base vptr-only destructor stays pending. Per-entry original operands, class bindings and unwind checks are in `.analysis/origin-boundary/stone-allocation-lifetime/`. No native build inputs changed.
