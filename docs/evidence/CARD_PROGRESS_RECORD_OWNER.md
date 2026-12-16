# Actual ProgressSpell record and fixed-array owner

The native spell-record subscript at 0x00486E10 is the real
`std::array<ProgressSpell,123>::operator[]`. The maintained type already
establishes the array extent, 0xE0 record stride, name field, and the
capture/attempt arrays at +0xC0/+0xC8. Its explicit instantiation matches
the original 23-byte contribution, with no extra wrapper. The actual
ProgressSpell::increment_capture and increment_attempt definitions match
their complete 61-byte original bodies at 0x00488510 and 0x00488590,
including saturation at 99999.

The Card start (1,896 bytes), finish (602), draw (797), and
GameController loading (4,152) now use those actual typed members.
Complete before/after ordinary bytes and relocation positions agree,
with only the intended record/array symbol substitutions. Both borrowed
record receiver views are removed. ProgressTitleQueries already calls
the actual increment_attempt declaration, which now has its definition.

The source and header dependent closure was replayed across 60 objects,
322/322 strict canonical units. No layout or vtable changes, and no
additional authored credit: the subscript is the existing library
contribution and the two counters are existing game contributions.
Private evidence: .analysis/gptweb-origin-final/card/{affected.json,
replay.py,replay.log}, with the initial full-body controls under the
same directory.
