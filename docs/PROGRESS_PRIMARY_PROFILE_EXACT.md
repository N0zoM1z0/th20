# Primary Progress profile and canonical record owner

`ProgressSaveManager::primary_profile()` at `0x0050FC50` is a complete
55-byte member function. It reads the primary character index first, then
the primary profile kind, and returns `profile(kind, index)`. Both selections
come from the live `Session::contexts[0].player_record()`. The existing
64-byte profile lookup supplies its original signed bounds checks and null
result. The wrapper adds no fallback or cached selection.

The natural expression
`return profile(session.primary_profile_kind(), session.primary_character_index());`
reproduces all 55 bytes, 19 instruction heads and five relocation fields with
locked MSVC 19.44.35211 and `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. The original ECX receiver, pointer result in EAX and
three out-of-line member calls agree. The former borrowed `__fastcall` free
function declaration is removed; it had obscured the actual owner and return
type. Ghidra's inferred void result is contradicted by the complete native
callers consuming EAX.

The process slot at `0x005C6108` now has one maintained declaration and
four-byte zero-filled definition, `progress_save_manager_5c6108`. Its address
is independently anchored by the already-exact Game lifetime consumer.
The definition lies in BSS without a dynamic initializer, corresponding to
the target PE loader's zero-filled `.data` tail.

Two existing 19-byte contributions move to their actual owner without new
exact credit:

| Address | Actual member | Layout evidence |
| --- | --- | --- |
| `0x00488700` | `ProgressSaveManager::fallback_profile()` | `current.fallback` at `+0x8A460` |
| `0x004640E0` | `ProgressSaveManager::metadata()` | `current.metadata` at `+0x91F48` |

The complete snapshot layout and its independently reconstructed construction,
parsing and writing establish these members. Card start, finish and draw now
use the real manager and primary/fallback profiles. Dialogue voice marking
uses the same manager's metadata reference. Every original repeated lookup
remains present. The remaining small views describe individual spell records
and byte-array indexing rather than a fictitious enclosing archive.

## Evidence and reproduction

Attested Ghidra disassembly is
`.analysis/gpt61-progress-primary/native.asm`; the earlier whole decompilation
is `.analysis/gpt61-game-load-profile/profile.c`. The private probe and its
receipt are `build/gpt61-progress-primary/Selection-private.obj` and the
adjacent receipt. `prove_primary.py` independently binds relocations from
existing canonical consumers, checks complete COFF extents and PE HIGHLOW
positions, and checks all three complete instruction-head sets against Ghidra.
The two transferred leaves retain their unknown authored/compiler origin.

The canonical primary body, transferred leaves and static pointer share
`build/gpt61-game-load-profile/Selection.obj`. For a change confined to the
selection implementation, replay `--source src/ProgressSelection.cpp` and run
`prove_primary.py` on that canonical object for the static-storage check.
Header changes require their captured consumer closure.

The three changed headers and direct source edits select 66 existing units
in 19 providers. Including the new wrapper, **67/67 affected-only canonical
comparisons pass from 19 fresh providers**. Twelve providers retain complete
COFF contents apart from timestamps and literal-label numbers. The other seven
retain every existing runtime section and relocation role after accounting
for the verified new function and process slot, the fallback transfer and
removal of the duplicate metadata body. Linker directive token multisets and
SafeSEH handler identities agree; directive order and COFF symbol indices
change. Compiler checksum/debug bookkeeping is excluded from that runtime
comparison. All guarded functions' complete native EH contributions remain
covered by canonical replay.

The only recent nonexact frontier with changed captured inputs is Front
dialogue. Its fresh complete candidate retains all 622 bytes and 30 relocation
roles. The target and 1,270 unaffected canonical object/receipt files retain
their hashes. Evidence is `replay.log`, `canonical-proof.log`,
`products-check.log`, `runtime-differences.json` and `dialogue-check.log` under
`.analysis/gpt61-progress-primary/`. The latest dialogue candidate is
`build/gpt61-progress-primary/Dialogue-context.obj`.
