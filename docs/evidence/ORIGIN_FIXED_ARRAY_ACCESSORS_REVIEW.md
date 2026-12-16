# Fixed-array accessors and polygon iterator origins

Nine original entries have complete matching definitions from the installed
MSVC array header using the actual game element types and dimensions.
Independent original array construction and the ribbon/polygon range
loops establish 60 floats, 60 points, one or three ribbon segments,
three polygon segments, and 123 progress spell records. The native
index/end operations do not implement an additional game policy. The
ProgressProfile spells array is independently at +0xB08.

The polygon mutable iterator dereference calls the matching const
iterator implementation at 0x0040C300. That lower address also has
game Identifier/getter aliases and remains pending; this review does
not decide its mixed origin. The original array consumers and canonical
units retain their maintained descriptive wrapper names. No exact
credit, source change or new canonical binding is introduced.

| Address | Bytes | Actual SDK operation |
| --- | ---: | --- |
| 0x0045D690 | 23 | Ribbon three-segment index |
| 0x0045DCA0 | 19 | Ribbon 60-float radius end |
| 0x0045DCC0 | 19 | Ribbon 60-point end |
| 0x0045DCE0 | 19 | Solo ribbon one-segment end |
| 0x0045ECA0 | 19 | Ribbon three-segment end |
| 0x0045F400 | 23 | Polygon three-segment index |
| 0x0045F420 | 19 | Polygon dropped-radius iterator dereference |
| 0x0045FD40 | 19 | Polygon three-segment end |
| 0x00486E10 | 23 | Progress profile 123-spell index |

Private evidence: .analysis/gptweb-origin-last70/{ArrayOrigins.cpp,review_arrays.py,arrays-reviewed.json}. The receipt-verified object is under build/gptweb-origin-last70. Replay scope: zero (unchanged native inputs).
