# Game position access and finite-domain range origins

Five existing natural C++ bodies now have complete canonical units. Their
actual native direct callers establish game ownership, including the Bullet
rectangle-clear path, the renderer's concrete pooled Animation extent,
Stage object draw, and ProgressSaveManager's finite character/profile loops.
The 18-byte range end functions independently call the established
IntegerIterator constructor with the original domain endpoints two and nine.
The complete five bodies cover 89 bytes. Fresh selected-unit replay passes;
no changes to their natural implementations are required.

| Address | Primary bytes | Game owner |
| --- | ---: | --- |
| 0x00499370 | 17 | Bullet position reference |
| 0x0044B7D0 | 19 | AnimationPool end |
| 0x00474D40 | 17 | Animation/Motion y value |
| 0x0050AE60 | 18 | ProgressCharacters end |
| 0x0050AE80 | 18 | ProgressProfiles end |

Four other game origins are established without exact credit:
EnemyID::position (61 bytes), intrusive reset (42), prepend (66), and
sentinel construction (40). The first resolves the actual Enemy twice
or returns the static zero vector; all ordinary bytes match, but the
zero object has no independent address binding. Reset and prepend
retain one and two ordinary-byte differences, respectively. The
40-byte sentinel constructor calls the base initializer and assigns the
tail to its own address twice, whereas the current source emits 31 bytes.
The repeated native store is not recreated solely to force a match.

All original callers refer to concrete game owners, not standard-library
aliases. Native layout and call roles establish these game operations.
The four nonexact candidates remain outside the canonical exact ledger.

Private evidence: .analysis/gptweb-origin-final2/leaves/ with fresh compiler
logs, independent comparison records, verified.json and replay.log.
