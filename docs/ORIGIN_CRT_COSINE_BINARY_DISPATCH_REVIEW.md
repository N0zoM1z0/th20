# CRT cosine and binary math dispatch origins

Fourteen tracked entries have library origins. The complete UCRT cosine contributions identify the public dispatcher, x87 default implementation and SSE adapter, including the six-byte stack-input head that falls through to the shared kernel. The `fmod` and `atan2` heads load distinct original descriptors and both enter the checked `__ctrandisp2` body. Their exception and finite-input targets bind to the complete x87 dispatch, remainder and arctangent sections.

The archive audit checks 4,080 bytes of code and data and all 81 relocation roles. It includes the two sixteen-slot descriptor tables, the shared cosine/sine constants and the original indirect-call guard pointer. Untracked internal continuations and alignment are covered by the section comparisons without adding ledger entries. Four small float adapters match the SDK's x86 inline wrappers and call the independently identified double providers.

The private `.analysis/origin-boundary/crt-cosine-and-binary-dispatch/` retains the attested listings and complete section comparisons. No native build input or exact-match acceptance changed.
