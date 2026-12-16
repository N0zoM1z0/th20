# Front stage-resource retirement

`FrontInf::release_stage_resources` at `0x004B64A0` matches its complete
183-byte native contribution: 45 instruction heads and 11 independently bound
relocations. The maintained implementation is `src/FrontStageRetirement.cpp`.

The method destroys an existing Dialogue through the shared allocator and
clears its owning pointer twice, as the original does. The existing
`has_dialogue` interface returns a full 32-bit value; the native branch tests
EAX rather than a Boolean byte. If both Session flag 0 and flag 4 are clear,
it releases animation-file slot 6, clears the message-file pointer, releases
the message buffer through the C-heap allocator and preserves both buffer
pointer resets. It does not free the buffer through object deletion.

The real `DiagnosticAllocator::release_object<Dialogue>` instantiation matches
the complete existing 97-byte fold at `0x004AE830`, including its destroy_at,
lock, scalar-delete and cookie roles. The original separate release view
already supplies independent evidence for those roles. Game destruction
independently identifies the Front entry. No new helper extent receives
duplicate exact credit.

Only this new source provider changes; shared headers and existing consumers
are unchanged. One fresh low-priority locked-compiler build passes 1/1 complete
canonical comparisons. Full code search, instruction/branch coverage, PE
HIGHLOW sites and the allocator fold pass in the independent proof. The target
and 1,270 existing canonical objects/receipts retain their hashes.

Attested native listings, private source, `accept_front.py`, complete canonical
proof, replay and protected hashes are retained under
`.analysis/gpt61-game-dependent-retirement/`. The canonical product is
`build/gpt61-game-dependent-retirement/Front.obj` and its adjacent receipt.
