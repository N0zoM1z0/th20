# Title, Session and Trophy state boundaries

The original `title.anm` loader registers `0x0052C210` as its render callback, with the same TitleInf receiver it saves into the task node. The callback forwards to the dispatcher at `0x0051F220`. That dispatcher reads mode `+0x18`, bounds the selector to 23 values, and maps those values to ten relocated destinations, including the common default. The 175-byte body ends before a one-byte NOP, the 40-byte destination table and the 23-byte selector map. The table entries are not separate functions.

Bound callers distinguish the Title animation-handle paths from the Session counters and bits accessed at `0x005BA568`. The input helper uses the original InputInf global, retrieves the keyboard device at `+0x2E10`, and reacquires it after a failed sample. ProgressSaveManager paths use `0x005C6108`, preserve the original lock scopes and iterate the selected profile groups. The trophy lookup and setter operate on the same checked 128-byte array. The distinct 16-word metadata array and trophy-byte array accessors are STL exclusions; their callers are game-owned.

The original `game/trophy.cpp:92` call identifies the TrophyMsgInf array allocator. It constructs elements at the original `0x704` stride. The award path forwards its argument through TrophyInf's embedded member at `+0x14`. Its generic container dependencies still need separate origin review.

The locked PE and attested Ghidra listings agree over 44 physical bodies (3,468 bytes). The review also checks the switch data, alignment and the lock-guard cleanup for nine bodies. Per-entry operands and boundaries are recorded in the ledgers and `.analysis/origin-boundary/title-trophy-state/`.
