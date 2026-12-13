# CP932 legacy format codec origin closure

The original narrow-string format implementation uses the legacy multibyte
execution-character-set iterator, not the default self-synchronizing UTF-8
grapheme iterator. The installed MSVC format header chooses the legacy
iterator when the execution character set is not self-synchronizing.

The actual PlayerInitialize.cpp format provider was rebuilt privately with
the existing out-of-line move/forward profile and /source-charset:utf-8
/execution-charset:.932. The 252-byte prefix measurement function now matches
all ordinary bytes and the complete relocation positions. The previously
tested UTF-8 variant had 34 different ordinary bytes despite the same size.
The native legacy iterator, codec singleton and InitOnce construction
chain are now matched as actual installed SDK contributions.

| Address | Bytes | SDK operation |
| --- | ---: | --- |
| 0x004ED640 | 252 | Measure string prefix |
| 0x004EC500 | 38 | Get format codec |
| 0x004F30F0 | 163 | call_once codec initialization |
| 0x004F4FD0 | 74 | Legacy iterator construction |
| 0x004F56C0 | 49 | Legacy iterator sentinel equality |
| 0x004F5810 | 82 | Legacy iterator increment |
| 0x004FCF50 | 73 | Update units |
| 0x004F31A0 | 49 | construct_at codec |
| 0x004F36C0 | 14 | Invoke initialization closure |
| 0x004F3E20 | 23 | Codec constructor |
| 0x004F3E40 | 40 | Codec base constructor |
| 0x004F5510 | 42 | InitOnce completer destructor |
| 0x004F5FC0 | 24 | Codec initialization closure |

Thirteen original primary contributions total 923 bytes. The typed
incoming edge from the previously reviewed narrow-string formatter roots
the prefix iterator, and the reviewed format diagnostic parser roots the
codec. Complete primary intervals, relocation census and associated EH
contributions are compared through the actual SDK object. The 1,916
address/symbol traversal pairs also recheck previously reviewed roots.
Production compile profiles and authored exact credit remain unchanged.

Private evidence: .analysis/gptweb-origin-final2/{cp932.log,cp932-rooted.py,
cp932-rooted.log,cp932-reviewed.json,cp932-verified.json}; provider object
and receipt under build/gptweb-origin-final2.
