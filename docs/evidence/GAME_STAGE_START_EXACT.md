# Game first-frame and delayed stage start

`GameController::initialize_first_frame()` at `0x004BA940` and
`prepare_stage_frame()` at `0x004BBF90` reproduce their complete 1,013-byte
and 656-byte native bodies. Their 279/194 instruction heads and 66/39
independently bound relocation fields agree. The complete related protocol
has eight new units, 1,889 bytes, 554 heads and 114 relocation fields. Six
game-authored functions add 1,869 exact bytes; two process-pointer getters
retain unknown origins.

## Startup decisions and task activation

First-frame initialization sets game flag bit 26. If loading failed (bit 3),
it closes the Graphics worker, requests scene 3 and returns 1. Otherwise it
enables the current Background through the actual TaskInfo virtual slot.

A saved Background takes the transition path: the saved owner begins a
30-frame fade out, the current owner begins a 60-frame fade in, game bit 12
is set, and Front's first handle at `+0xBC` is cancelled. The fade-out helper
requests a mode-2 Screen effect with duration 30 and priority 10, assigns its
Timer, then sets owner state bit 1. Fade-in assigns its Timer before setting
state bit 2. These are separate live owners and separate state flags.

Without a saved Background, initialization clears bit 12 and resets Bullet,
Player, Item, Enemy and Laser state in order. It then clears the two clamped
PlayerTable frame counters. The play-state task is enabled only when nonnull.
A real 84-byte EnemySpawn supplies the `main` entry call. Front and pause
tasks enable before the one-iteration controller loop: Hit, Player, Bullet,
Enemy, Item, Laser, Bomb, popup, Card and particle effects. All activations
retain virtual dispatch through the TaskInfo protocol, including the Bullet
and Card owners whose maintained concrete classes are final.

Stage voice selection is skipped for Session's mode-2 state and demo bit 5.
The voice comes from element zero of the current StageDefinition's two-ID
array. Session bits 0 and 1 clear, Ascii's transition and loading handles
retire, the Graphics transition handle retires, and WeaponStone/Menu enable.
Success returns zero.

At timer 30, `prepare_stage_frame()` checks bit 12. Its active path clears
the bit, resets the same five gameplay owners, enables the play-state task
without a null check, creates the `main` entry and enables the controllers
in its own native order. This path has no Hit activation or controller loop.
It stops background music, selects the stage voice, clears Ascii's loading
handle and resets the Game Timer. It always returns a 32-bit zero.

The 592-byte Bullet reset remains a separate implementation interface.
Its receiver and void result are established by its independently exported
body; these exact callers retain the real method call.

## Real owners and shared physical heads

The Background allocation path allocates `0x336C` bytes and constructs the
owner at `0x00471480`. Its constructor calls the already accepted TaskInfo
constructor at `0x0041FD20` on the same receiver before writing its own vptr.
That independent base evidence supports borrowing the TaskInfo prefix for
the virtual activation. The existing StageResource layout is preserved.

Front's 42-byte handle clear uses its actual three-element AnimationHandle
array and the complete folded 22-byte index head at `0x00414580`. Ascii's
42-byte clear cancels `loading_handle` at `+0x1A24C`, then assigns zero through
the existing 21-byte handle assignment head. The two ten-byte task getters
read the independently bound Front/pause slots. Folded support receives no
duplicate credit.

Worker cleanup at `0x004D9E30` now belongs to `Graphics` directly. Its one
definition and four source consumers use the same real owner. The complete
53-byte method and its existing Window/Graphics callers retain their native
code, extents and relocation destinations. The decorated name changes in
five providers; this owner correction adds no physical exact bytes.

## Compiler observations and evidence

The target remains the locked Japanese TH20 v1.00a Steamless executable.
The new source uses locked MSVC 19.44.35211 with `/std:c++20 /Od /Ob0 /GS
/Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. Migrated providers keep their
existing profiles, including GraphicsScenes' strict floating-point profile.

The initial first-frame candidate was 1,000 bytes. Grouping the gameplay
resets and counter clears in one lifetime block preserves the native final
call NOP. Keeping EnemySpawn construction before the scoped entry-name call
preserves both native statement NOPs and the live name argument's pointer
temporary. Default, brace and elided-copy packet initialization otherwise
give the same 1,012-byte candidate. No maintained packet defaults change.

Raw `main` byte searches also find the suffix of the CRT message `argument
out of domain`. The complete NUL-delimited entry name uniquely identifies
`0x00570BC8`, independently of either compared code field. Existing canonical
roles, full helper bodies and native interface exports bind the remaining
relocations. The new units' own fields are excluded from prior role evidence.

Attested exports in `.analysis/gpt61-game-start/` are `start.asm`,
`interfaces.c`, `background-factory.c`, `background-allocation.c`,
`background-base.asm` and `main-string-xrefs.txt`. The earlier complete parent
decompilations are `.analysis/gpt61-game-frame/frame-callees.c`.
`prove_start.py` compares every owned byte, instruction boundary, internal
branch destination and PE HIGHLOW field, plus the whole folded array index.
Private sources and bounded failed-attempt observations remain available.

## Affected validation

Five declaration headers and five migrated implementation files select
364 existing units in 149 providers. Including the new source, **372/372
affected-only canonical comparisons pass from 150 fresh providers**.
All 149 old providers retain their complete runtime sections and relocation
roles after applying the single verified Graphics symbol migration. Exactly
five providers require that name mapping. The worker-close verifier follows
the new symbol; its complete native smoke and rejection of the obsolete
derived-view symbol both pass. Final review removes an unused Bullet declaration
so the reset interface belongs only to BulletController. Its captured 133-unit,
53-provider header subset passes again; all final inputs have passing evidence.

The recent VM, Dialogue and Draw candidates retain their previous complete
bytes and relocation roles; they remain nonexact. Phase, Line, Infinite,
Particle and Progress have unchanged captured include closures and reuse
their previous evidence. The complete Game loading/default-data proof passes
again. StageDefinition's unchanged provider and its full table/static-storage
proof retain their earlier evidence.

Final evidence is `replay.log`, `bullet-replay.log`, `canonical-proof.log`,
`products-check.log`,
`runtime-differences.json`, `frontier-recheck.log`, `loading-proof.log` and
`worker-verifier.log`.
The target, 1,018 unaffected canonical products and ten unchanged frontier
object/receipt files retain their hashes. Native jobs ran serially at reduced
priority. The canonical Start object and refreshed VM/Dialogue/Draw candidates
are in `build/gpt61-game-start/`.

Implementation changes require source-filtered replay and
`prove_start.py --canonical`; shared declaration changes require their captured
consumer closure. Front advancement at `0x004B4490` (666 bytes), the pause
transition at `0x004E5F30` (359 bytes), and Bullet reset at `0x00483AD0`
(592 bytes) remain concrete next implementation work.
