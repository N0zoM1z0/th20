# Front stage-resource loading and complete stage storage

Front's 370-byte stage loader now has a maintained body under the actual
`FrontInf` owner. It loads the stage-logo ANM into slot 6, stores the file in
`message_file`, then takes either the prefetched-message path or the archive
read path. Either missing resource logs through the append-only diagnostic
entry and returns -1. Success resets `timer_140`, snapshots the primary score
and writes the two original -1 sentinels before returning zero.

The prefetched path transfers the existing pointer into `message_bytes`, logs
the selected filename and clears the shared pointer after logging. It does not
copy or free the prefetched bytes. The ordinary path calls the actual shared
message-path builder and `read_game_resource` with null size output and mode
zero. The builder remains a declared interface with its existing native
shared-buffer contract.

## Complete typed stage owner

The later [Front marker reconstruction](FRONT_PROFILE_MARKER_EXACT.md) groups
the script sets and their trailing marker words into four 52-byte records.
It preserves every row value and rechecks the complete table. The separate-field
model described below records the earlier checkpoint.

`StageDefinition.hpp` describes all 308 bytes of a row. It contains actual
filenames, voice identifiers, two three-word spell-background descriptors per
script set and three two-word animation references. The marker words at
`60/94/C8/FC/130` remain separately named fields. This preserves their physical
positions without assigning an unproven leading/trailing ownership to a script
group or inserting padding. A script set occupies 48 bytes; the intervening
word gives the observed 52-byte indexing stride.

The complete eight-row table is initialized in `StageDefinition.cpp` from
independently decoded target values. All **2,464 bytes and 156 non-null filename
relocations** agree, including every PE HIGHLOW field. Each filename target is
bound through its unique native string before comparing the table; no selector
field is solved to obtain the table address. The table is writable static data.
The current-row pointer and prefetched-message pointer have actual four-byte
zero-filled process slots and require no dynamic initializer.

Card start and Front dialogue now refer to the single
`current_stage_definition` owner. Their previous borrowed byte-pointer
declarations are removed. Existing indexed readers retain their original
pointer reloads; the Card reader's seven relocation roles now bind the actual
typed global instead of an additional storage alias.

The physical message table remains a flat sixteen-pointer C++ array. Its two
families each contain eight filenames. The original loader's archive path
queries character before family, while its logging path queries family before
character. The original index expression and its two call contexts preserve
that order without caching a session snapshot.

## Complete native methods

| Native address | Operation | Bytes |
| --- | --- | ---: |
| `0x004B5960` | Front stage-resource loading | 370 |
| `0x004B7F70` | Primary record's profile family | 34 |
| `0x004B8340` | Primary record's character index | 34 |
| `0x004BE390` | Set stage and current-row pointer | 42 |
| `0x004BD8A0` | Conditionally advance stage and update the pointer | 69 |
| `0x004DD8D0` | Restore stage from the raw saved field | 54 |
| `0x004BE360` | Session stage-set forwarder | 39 |

These seven complete functions total 642 bytes. Advancement increments only
values below seven; restoration reads `field_1f8` directly. Neither path adds
index validation or a mutating clamp. The primary-record selectors use the
actual `contexts[0].player_record()` path, including the native constant-index
address calculation. New field-08/field-0C getters share already-owned 17-byte
physical contributions and add no duplicate credit.

An initial synthetic Session-level record getter omitted the native Context
array calculation and produced 26 bytes. Saving that pointer locally produced
32 bytes. The actual Context array expression produces all 34 native bytes
without either extra interface. An initial archive-first spelling of the Front
loader emitted 373 bytes; restoring the original prefetched-first branch order
produces the complete 370-byte contribution.

## Evidence

The target is Japanese TH20 v1.00a Steamless, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
The locked candidate is MSVC 19.44.35211 with `/std:c++20 /Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc`. Current evidence is under
`.analysis/gpt61-front-stage-load/`: attested `native.c`, `native.asm`, prefetch
xrefs, `prove_stage_load.py` and its proof logs. The independent message-prefetch
writer at `0x004B6304` binds the shared message slot. Earlier
[stage-layout evidence](STAGE_DEFINITION_NATIVE_LAYOUT.md) retains the consumer
analysis behind the field decomposition.

The shared-header closure selects 414 old units in 68 providers. With the new
units, **421/421 complete canonical comparisons pass from 71 fresh providers**.
Sixty-six old COFF files retain their complete contents apart from timestamps
and literal labels. Card start retains every complete section and relocation
role after the global rename. A bounded old-header HudGauge compile confirms
that its runtime sections, symbols and relocations are unchanged; its section
order and non-runtime object-name/checksum records differ.

Fresh before/after Front dialogue candidates retain all 622 bytes and 30
relocation roles after the owner migration. The fresh Phase candidate retains
all 580 bytes and 37 roles. Both remain nonexact. Other recent frontier inputs
are unchanged. The target and 1,166 unaffected canonical products retain their
hashes. Logs are `stage-replay.log`, `canonical-proof.log`,
`products-check.log`, `frontier-recheck.log` and `hud-before-build.log` in the
same directory. The old-header probe stays private; no public header was
restored during the investigation.

Game's whole 4,119-byte loading member is still pending. The remaining direct
work includes the message-path builder implementation, primary Progress profile
selection, the remaining typed factories and the complete loading transitions.
Its final virtual call at offset +4 is the established `TaskInfo::enable`
slot, on both success and failure. It activates the owner's callback nodes;
the older description of this call as virtual cleanup was incorrect.
