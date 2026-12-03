# Original Pbg file and LZSS owner boundaries

Fourteen bodies belong to the game's archive implementation. The original `Pbg::File` RTTI and relocated slots bind close, position, size, read, write and seek. The source-location-backed `File` factory identifies the separate constructor, which initializes the invalid-handle sentinel and access mode. The destructor restores the concrete vptr and calls that same close routine before base teardown. Its original zero-state EH scope is complete. The similarly shaped base `IFile` lifetime bodies remain pending.

The original archive compressor and its tree helpers bind six further bodies to the persistent dictionary and node state. The factory and virtual calls distinguish the file wrapper from the Win32 providers it calls; the original compression callers independently distinguish reset, root selection, predecessor lookup, unlink, remove and replacement.

Complete original decoding and retained comparisons cover 1,070 body bytes and five trailing INT3s. Private `.analysis/origin-boundary/pbg-lzss-owners/` retains the 18 original witnesses and boundary audit. No exact acceptance input changed.
