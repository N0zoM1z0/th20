# Semantic reconstruction history

Append-only records of accepted semantic batches, in the format described in
[SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md#batch-record). Current
declarations live in the linked sources; exact status lives in the ledgers.

### SoundInf levels and stream base — 2026-12-15

Question: are the separate globals `music_volume`, `effect_volume`,
`option_music_attenuation_5c0014` and `wave_file_base_offset` distinct
objects, or members of `process_sound`?

Observed: `process_sound` is the 0x57E8-byte `SoundInf` at 0x005BA830. The
four globals sit at 0x005C000C, 0x005C0010, 0x005C0014 and 0x005C0004, which
are `SoundInf`+0x57DC, +0x57E0, +0x57E4 and +0x57D4. The sources wrote the
same values through both names: `SoundInf::update_levels` stores
Configuration `value_7e`/`value_7f` into `music_level`/`effect_level` and the
music DirectSound volume into `field_57e4`. `OptionTaskInf::apply_volume`
writes the same three values through the globals. `CSound` reads
`music_volume` for the music buffer volume and `effect_volume` for effect
buffers. The stream reader adds `wave_file_base_offset` to every file
position; the only write is the constructor's zero. The game link had bound
these names to the container as member views.

Names:
- `music_level`, `effect_level` keep their names (structural role:
  configured 0-100 levels applied by `CSound`).
- `field_57e4` becomes `int32_t music_directsound_volume` (structural role).
  It is written as `5000*scale - 5000` or -10000 when muted, then scaled by
  9/10 in hundredths of a decibel, and it is signed. No reader is known in this
  build.
- `field_57d4` becomes `wave_file_base_offset` (lifecycle fact: cleared at
  construction, added to stream positions).
- Kept as observed, not renamed: both level writers choose between the muted
  value and the computed volume on `effect_level`, although the volume uses
  `music_level`.

Consumers outside `SoundInf` now use `process_sound.<member>`. This emits the
same absolute access as the former global, and the manifest relocations name
`process_sound` at 0x005BA830 with the member offset as addend.
`known-globals.csv` records the four addresses as members.

Layout: `offsetof(SoundInf, ...)` assertions for all four members.

Oracles: `SoundInf.hpp` include closure, 94 objects, 359/359 units exact. The
game relinks with 18 instead of 22 member views. `verify-game-pi.py` result
unchanged. The game starts and enters gameplay headless.
