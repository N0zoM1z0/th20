# Front displayed-score advance and publication

`FrontInf::advance_frame()` at `0x004B4490` reproduces the complete native
666-byte displayed-score update. All 186 instruction heads, branch targets
and 29 independently bound relocation fields agree. Four complete supporting
Session/PlayerTable methods add 147 proven bytes with unknown origins. The
five new units contain 813 bytes, 242 heads and 31 relocation fields; only the
666-byte game-specific parent receives new authored credit.

## Score widths and live observations

The first two comparisons use the full 64-bit value returned by
`Session::current_score()`, compared with the zero-extended low 32 bits of
Front `field_160`. A decreasing score replaces the whole displayed value.
The following active path calculates the unsigned 64-bit difference divided
by 32. It caps the step at `0x8D55E` (578,910) and raises zero to one.
The persistent step in `field_168` can increase to this candidate.

Later comparisons deliberately narrow each fresh score to a signed 32-bit
value before subtracting or comparing it with the 64-bit Front members.
MSVC emits the native CDQ instructions for these conversions. The displayed
value advances by the persistent step, which is bounded by the narrowed
remaining distance and cleared after reaching that observation.

The final saved-record comparison also sign-extends the low 32 bits returned
by `Session::field_60_value()`. Both Session getters retain their independently
proven 64-bit return ABIs; these casts belong to the caller. No decompiler
word-splitting locals are required. Each native score getter remains a separate
live call.

When the displayed value exceeds that saved observation, Session stores the
whole displayed score and snapshots the clamped continue count into field 68.
The count getter mutates the real PlayerTable field at `+0x1E8`, clamping it
to `[0,9]`, before returning through the Session wrapper at `+0x88`.
Publication sets Session flag bit 3 and then calls its DWORD getter to check
that same bit. The original zero branch requests HUD mode 3 with value zero
through the process Front pointer. This set/check sequence remains intact.

## Result HUD ownership

The existing 1,522-byte result method at `0x004B90E0` now belongs directly to
FrontInf. Its source uses the real three-element result-handle array at
`+0xBC`, ten digit handles at `+0x94`, front file at `+0x2CC`, field `+0x138`
and handle `+0x114`. Card finish and both PlayerRecord consumers use the real
process Front pointer. The implementation has one canonical body.

The original modes, inclusive score thresholds, repeated owner/file reads and
glyph calls are preserved. The complete 1,552-byte comparison includes its
two-byte alignment and seven-entry switch table. All twelve existing units
in four migrated providers retain their full code, extents and destinations.
The unchecked array-index specialization changes from the old two-element
view to the actual three-element member; its whole 22-byte folded head is
already independently accepted at `0x00414580`. These owner/index/global
alias changes add no physical exact credit.

The other start/clear HUD animation interfaces remain separate borrowed views.
The later [Front frame](FRONT_FRAME_EXACT.md) and [enable](FRONT_ENABLE_EXACT.md)
proofs establish the `+0x88` pair as real borrowed Animation pointers; owner
transfer can now use that evidence.

## Compiler and evidence

The target is the locked Japanese TH20 v1.00a Steamless executable. New code
uses MSVC 19.44.35211 with `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. Existing providers retain their captured profiles.
Attested native exports under `.analysis/gpt61-front-score/` are `advance.asm`,
`interfaces.c` and `continue.c`; the earlier complete parent decompilation is
`.analysis/gpt61-game-frame/frame-callees.c`.

The first parent candidate already had 666 bytes. Writing the final comparison
with the Front field first changed receiver/value temporary order and branch
orientation. Putting the narrowed Session value first reproduces the full
native sequence. The publication scope preserves the native NOP after marking
the flag. `prove_advance.py` verifies complete contributions, every instruction
boundary, internal branches and all PE HIGHLOW fields. New units' own fields
are excluded when gathering prior relocation roles. Complete support bodies,
the existing unsigned-division helper and accepted Session/Front bindings
provide independent anchors.

The result verifier follows the new method and the already maintained Ascii
owner/file getter names. Its whole native body/table smoke passes, and lookup
of the obsolete HUD-view method is rejected. The verifier's native hashes,
extent, branch table and physical call/data targets remain unchanged.

## Affected validation and continuation

Three declaration headers and four migrated implementation files select
390 old units in 77 providers. Including the new source, **395/395 affected-only
canonical comparisons pass from 78 fresh providers**. All old runtime sections
and relocation roles are retained after the independently verified Front
method/global/index alias mapping. Exactly four providers require that mapping.

Dialogue and Phase retain their previous complete candidate bytes and roles
and remain nonexact. VM, Line, Infinite, Particle, Progress and Draw have
unchanged captured closures and reuse their previous evidence. The complete
Game loading/default-array and Stage table/static-storage proofs pass again.
The target, 1,164 unaffected canonical products and twelve unchanged frontier
object/receipt files retain their hashes. Native jobs ran serially at reduced
priority.

Evidence is `replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json`, `frontier-recheck.log`, `loading-proof.log`,
`stage-proof.log` and `hud-verifier.log`. The canonical Advance object remains
in `build/gpt61-front-score/`. Current frontier paths are in
[the handoff](../RE_HANDOFF.md); the completed private contexts, before-objects
and superseded candidates have been retired.

Implementation changes require the affected source filters and
`prove_advance.py --canonical`. Shared declaration changes require the captured
consumer closure; result-body changes require the complete 1,552-byte result
unit and its native verifier. Front's [main frame](FRONT_FRAME_EXACT.md),
[draw methods](FRONT_DRAW_EXACT.md) and [enable](FRONT_ENABLE_EXACT.md) now have
complete exact proofs. Pause and Bullet reset remain separate interfaces.
