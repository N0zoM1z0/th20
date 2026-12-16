# Native WAV chunk traversal

The 100-byte routine at 0x004283B0 scans the original RIFF chunks by
their four-byte tag and following size word. The successful return is
the first payload byte, eight bytes past the header. The original
remaining-length subtraction and unaligned chunk advance are retained;
this reconstruction does not add RIFF alignment or validation that the
original routine did not perform.

The natural byte-subscript expressions use the size of the tag and
eight-byte header, rather than indexing through fabricated uint64_t
records. MSVC emits the native constant shift instructions for both
header offsets, which were absent from earlier typed pointer-index
and pointer-addition candidates. The complete routine matches, with
its sole strncmp relocation independently bound to 0x0054FDA0.
The existing SoundEffectInitialization provider and all its canonical
units, including the WAV effect loader, pass scoped replay.

Private evidence: .analysis/gptweb-last-origin-exact/wave.
