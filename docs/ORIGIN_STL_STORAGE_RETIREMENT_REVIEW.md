# MSVC uninitialized move and storage retirement origins

Thirty-six original bodies belong to MSVC allocator-aware storage operations. Seven vector reallocation paths use an uninitialized move loop with the verified element constructor and a matching backout cleanup. The replacement and tidy paths destroy the old range and deallocate it with the original element count and stride. Replacement installs the new three-pointer storage view; tidy zeros it.

The original `forward_list` resize path also binds the before-head view, chain attachment, insertion-guard destructor and single-node retirement. These operations preserve the 80-byte node and its value at `+4`. The glyph PMR release path forwards an eight-byte element stride and four-byte alignment to the original memory resource.

The attested listings and PE decode cover 4,508 primary bytes and 212 trailing alignment bytes. The move scopes share one original one-state cleanup; the two other exception-enabled paths have zero-state FuncInfo. The per-entry operands and scope checks are in `.analysis/origin-boundary/stl-storage-retirement/`. Shared mixed-origin leaves called by these paths remain pending. No native build inputs changed.
