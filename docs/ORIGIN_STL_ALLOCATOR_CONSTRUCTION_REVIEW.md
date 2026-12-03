# MSVC allocator-aware element construction origins

Fifty-nine original bodies implement MSVC allocator-aware construction and the vector backout path. Eight original backout helpers pass the live destination and allocator into the construction chain. Only after construction do they advance the end pointer by the concrete element width. The verified closures call the placement allocation overload with the captured destination, then copy exactly that width with scalar stores or `rep movsd`. This ties `apply`, tuple expansion, and `invoke` to allocator-generated closures rather than to unrelated matching wrappers.

The same protocol identifies two append construction paths, including the ECL record vector's eight-byte specialization. The reference-tuple path binds the original forwarded source reference to the tuple constructor; that constructor's linked handler uses the complete zero-state FuncInfo. Other matching one-call wrappers were left pending when their terminal operation or owner differed.

The audit uses the locked PE, attested listings and retained glyph compiler controls. It covers 3,566 primary bytes and 368 trailing alignment bytes. Per-entry calls, element widths and boundaries are in `.analysis/origin-boundary/stl-allocator-construction/`. No native inputs or exact acceptance changed.
