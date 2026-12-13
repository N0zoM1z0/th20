# Shared Stone option-position selectors

The two folded native functions at 0x005301C0 and 0x00530370 select a
Vector2 from the original stone record, focus state, and one-to-four
option group. The default uses the first position. All sixteen concrete
weapon classes share these two physical entries through their verified
vtable slots.

The native control flow contains an unreachable case exit after each of
the first four returns, but not after the final case. The maintained
shared include now uses scoped cases and their trailing switch terminators
to preserve that observed pattern. The precise original source spelling
is inferred; no new reachable condition, behavior, instruction bytes
or explicit padding are introduced.

Both 384-byte bodies and their four-entry tables (400 compared bytes
each) match the pinned compiler with fifteen relocations per function.
The native case destinations follow from the original switch table and
independently identified player and shot-data accessors. Folded instances
are not counted again.
