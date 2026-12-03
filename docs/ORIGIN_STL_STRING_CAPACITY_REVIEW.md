# MSVC string storage, growth and copy origins

Eighty-one original bodies implement MSVC narrow, wide and PMR string operations. The original value predicates distinguish the 15-character and seven-character inline capacities. The constructor and reallocation paths pass the original string size and capacity to the round-up/half-growth policy, allocate space for the terminator, copy the actual character width and retire the old allocation. The move paths copy the 24-byte value and reset the source to empty inline storage; their constant-evaluation branches separately manage the inline union and heap-pointer lifetime.

The Card payload's retained string calls identify the PMR constructors and `c_str`. The length-error path passes the original string diagnostic to a throw whose CatchableType array names `std::length_error`. Generic forwarding and default hooks are left pending where these identified calls do not establish their complete origin.

The audit covers 11,343 primary bytes and 641 trailing alignment bytes, including the independent decode of the narrow and wide character paths. Linked one-state constructor scopes release the original compressed pair on unwind. Per-entry call operands and scope checks are retained in `.analysis/origin-boundary/stl-string-capacity/`. No native build inputs changed.
