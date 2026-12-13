# Disjoint CRT integer and wide-input conversion contributions

The remaining overlapping floating-to-integer entry and the oversized
wide-input dispatch span now match four complete installed CRT sections.

| Address | Primary bytes | Whole contribution | Archive symbol |
| --- | ---: | ---: | --- |
| 0x00542D20 | 47 | 47 | __dtoul3_legacy |
| 0x00542D50 | 175 | 175 | __dtol3 |
| 0x0054F093 | 76 | 116 | wide string input process_conversion_specifier |
| 0x0054F107 | 48 | 48 | wide string input process_floating_point_specifier |

The former 223-byte __dtoul3_legacy span joined the 47-byte entry, one
alignment INT3 and the entire adjacent 175-byte signed converter. The
installed ftol3.obj separately defines both sections. The native local
getbits entry at 0x00542D98 (54 bytes) is called inside __dtol3 and is
retained as internal evidence, not an overlapping primary contribution.
The final sign/range tail at 0x00542DCE belongs to the same signed section.
No new function is invented for that continuation.

The former 164-byte wide-input candidate contained 76 code bytes, its
ten-entry 40-byte switch table and the adjacent 48-byte floating conversion
routine. The native bound of nine and every original table target are
verified. Both complete input.obj sections match.

The four full archive contributions total 386 bytes, including the 40
owned table bytes; the primary coverage is 346 disjoint bytes. Three
pending inventory rows are replaced by four reviewed physical entries.
The remaining orphan six-byte global-address getter and nine-byte x87
constant-return entry are still unclassified.

Private evidence: .analysis/gptweb-origin-last/crt_partition.py and
crt-partition.json. No target, native source, canonical match unit or
existing exact-credit interval changes.
