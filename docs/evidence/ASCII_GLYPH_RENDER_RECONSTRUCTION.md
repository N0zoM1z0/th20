# ASCII per-character rendering

AsciiInf::draw_text_line at 0x0046D300 is reconstructed from the
native 5639-byte body and all four original switch tables. The complete
5848-byte contribution includes the natural one-byte alignment and
208 bytes of table entries. All 224 relocations match, including the
56 table-base and case-target fields. The real renderer operates on
AsciiInf::animation_10, with fourteen font selectors, proportional and
fixed-width glyph measurement, punctuation-specific advances, horizontal
and vertical alignment, newline and space handling, rotation and shadow
draws. The native 12/13 measurement passes both initialize the same
0x2C8 sprite family base, then use direct indices instead; the observed
local initializations are retained and no later read is claimed.

The original native geometry methods use AnimationBase::vector_2c for
X/Y and vector_70 for sprite size. The X setter shares the physical
26-byte DamageRegion head at 0x00470B20; its typed Animation alias was
compared separately without additional physical credit. The 26-byte Y
setter at 0x00470B40 and 60-byte size setter at 0x00470E90 have their own
canonical units. The blend setter's word argument is necessary for the
native caller's load from TextLine::blend, while its byte store and
all four previously mapped caller contributions stay exact. The
original integer-to-byte truncation is retained.

Native loop tests are reached directly from their bottom increments.
The horizontal alignment cases preserve the separate punctuation
accumulation branches; proportional font metrics must be read as the
native shared external floats to retain their runtime divisions.
Seven new constant values were checked against both the locked PE and
their emitted read-only COFF storage. Existing physical constants
are reused from the already recovered owners.

The first full candidate emitted 5788 bytes including the tables.
Restoring loops, native constants, switch ordering, the observed
sprite base stores and the word argument reduced the remaining
differences to a redundant jump in the space branch. Removing the
inner else after the explicit glyph-draw jump restores the original
5848-byte contribution.

Checkpoints: `d83ae6c2`, `5774971f`. Scoped cold replay passed
39/39 geometry units, 29/29 blend-consumer units and 46/46 render-related
units. Evidence: `.analysis/gptweb-ascii-render/`.

The adjacent TextJob/AnimationFile shared PMR default constructor
(0x00447CC0) also has an independently verified EH-enabled provider
in TextJobLifetime.cpp at `82b86c02`. Its 87-byte body, natural five
trailing alignment bytes, no-unwind handler and FuncInfo, 43-byte
compressed-pair constructor and 97-byte empty-storage initialization
match. Those three SDK support units add no authored game credit.
The owner TUs compiled without EH still emit a different inline
COMDAT; explicit extern template declarations did not suppress it.
The unsuccessful experiment is retained privately, and the owner TUs
were restored. Link-time provider selection remains open. The final
PMR scoped cold replay passed 22/22 units.
