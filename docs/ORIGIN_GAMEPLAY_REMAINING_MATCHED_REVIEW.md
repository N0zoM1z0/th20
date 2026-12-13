# Remaining matched gameplay origins

Nine already reconstructed native game functions are admitted to the
game-authored ledger (2,365 primary bytes). Each has an independent native
game caller, project-specific semantics, and a complete maintained C++
implementation. These are distinct physical ranges, not additional credits
for shared SDK operations.

| Address | Game operation | Primary bytes |
| --- | --- | ---: |
| 0x00453500 | Grouped score formatting | 1462 |
| 0x004C9490 | LaserController cancel-all | 238 |
| 0x00504A60 | Centered random launch angle | 141 |
| 0x00423EE0 | Locked game RNG next | 99 |
| 0x00497470 | Locked game RNG raw word | 94 |
| 0x004297D0 | Signed random radians | 45 |
| 0x004298B0 | Signed random range | 44 |
| 0x005091D0 | Replay input reset | 167 |
| 0x004641D0 | PlayerRecord configuration selector | 75 |

The grouped-score body constructs decimal comma placeholders around SDK
integer conversion calls; it is not the integer conversion library itself.
The laser method uses the actual game list and virtual erase slot, not a
generic list algorithm. The five random operations wrap the game-owned
stream, locked state, modulus and angle semantics. Replay reset clears two
native history arrays and the actual game replay fields. The configuration
selector has independently typed PlayerRecord consumers.

The locked PE primary bodies decode without overlap. Original direct CALL
operands are independently verified against the canonical caller sites and
the attested Ghidra incoming-reference query. Existing exact evidence covers
the complete contributions, including the configuration selector table and
native iterator/lock EH dependencies. None of these bodies matched the
previous SDK-only origin scans. The WMI classifier, generic Timer forwards,
and ambiguous default-constructor/folded bodies remain pending.

A source-scoped cold replay of eight existing providers passed 44/44 units.
No source, compiler profile or match-unit changes were needed. This adds
authored credit for the nine previously uncredited bodies only, not for
their already-counted callers. Private evidence:
.analysis/gptweb-origin-sweep/{game-xrefs.txt,game-reviewed.json,game-cold-replay.log}.
