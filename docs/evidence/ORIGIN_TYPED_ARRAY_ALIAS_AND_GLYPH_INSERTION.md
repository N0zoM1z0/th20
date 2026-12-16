# Typed array aliases, closure construction and glyph insertion

The original 104-byte front-dialogue voice operation writes the actual
ProgressMetadata::music_heard byte array at +0x36. The maintained source
now invokes std::array<uint8_t,32>::operator[] directly instead of the
borrowed NativeCardStageVoiceFlagsView. The complete parent bytes and all
eleven relocation positions are unchanged, with the actual SDK symbol
replacing the temporary receiver at the final call. The full 19-byte
index function at 0x00411C10 is shared with original byte-array callers
in the lock registry, ending/title metadata and replay writer. It is a
library contribution. The existing physical unit is renamed, not counted
again. Both affected units replay exactly.

The complete 20-byte 72-stride accessor at 0x00449490 is emitted by both
the actual std::array<EffectRequest,1024> and the animation lookup group
array; the current renderer receiver view represents the same original
array role. Its real SDK instantiations match every byte with no relocations.
The shared 26-byte capture constructor at 0x0040B670 has six typed closure
roles (ECL, Cursor, Ending and two allocator construction callables); the
actual ECL lambda constructor matches in full. The compiler-generated
one-word capture operation is distinct from its game callback.

The 35-byte GlyphMaskOffset vector insertion wrapper at 0x00416330 is
identified by both original compositor calls and the complete independently
verified SDK backend. The current natural specialization emits 34 bytes,
missing the original NOP. It is reviewed as library but remains nonexact.
The already exact 2245-byte game compositor retains its existing credit.

| Address | Bytes | Reviewed origin |
| --- | ---: | --- |
| 0x00411C10 | 19 | library |
| 0x00449490 | 20 | library |
| 0x0040B670 | 26 | compiler |
| 0x00416330 | 35 | library |

Private evidence: .analysis/gptweb-origin-last70/voice/replay.log and
aliases-reviewed.json. Only FrontDialogueVoiceSound104.cpp and its two
canonical units require replay. No other source or profile changes.
