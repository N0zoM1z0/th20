# Game operation and DirectX identity origins

The installed DirectX SDK header d3dx9math.inl defines D3DXMatrixIdentity.
A natural header consumer produces the complete 452-byte function at
0x00472840. All four DIR32 fields bind to the previously established 1.0f
literal at 0x0056C8CC. The comparison uses the entire emitted definition,
not a copied game-side reimplementation. This is SDK library origin.

The 264-byte Screen flash callback at 0x00424350 belongs to the game:
case four of the original matched Screen initializer registers its actual
address with the scheduler. The existing native verifier covers all four
Timer calls and both PE HIGHLOW references. It remains nonexact because of
the SSE operand/temporary order.

Six game operation bodies now gain authored exact credit after fresh
selected-unit replay. The original direct calls or scheduler callback
references establish the game-specific roles. Game-only physical aliases
are counted once.

| Address | Bytes | Game role |
| --- | ---: | --- |
| 0x00449690 | 26 | Native renderer generation mask assignment |
| 0x00505F80 | 19 | Game shot pool end at 256 concrete PlayerShot slots |
| 0x00438500 | 17 | Game interpolation duration accessor shared with vector and triple interpolation |
| 0x0041CAF0 | 17 | Game interpolation and Context pointer accessors, shared physical game body |
| 0x0049DEA0 | 13 | Game callback return policy shared by Stone, Notice, Help, Ending, Trophy and Effect |
| 0x00532850 | 33 | Native reward threshold initialization to 1500 |

Private evidence: .analysis/gptweb-origin-final2/{Matrix.cpp,matrix.log,game.json,game-replay.log}. The Worker capture constructor remains pending because another SDK role was observed. No source or manifest change.
