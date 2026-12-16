# Game frame entry points and draw resets

`GameController::update()` at `0x004BA4A0` now reproduces the complete
972-byte native frame protocol. Its 276 instruction heads and 60 independently
bound relocation fields agree. The 52-byte draw member at `0x004BA870` and
the two 13-byte C callbacks at `0x004BD0B0` / `0x004BD3C0` also match in full.
The exact loader already registers these callbacks at priorities 19 and 2.

The bounded protocol contains fifteen complete functions, 1,633 bytes,
495 instruction heads and 77 relocation fields. Eight game-authored functions
add 1,280 exact bytes; the seven isolated accessors/wrappers retain unknown
origins. The complete empty PlayerRecord hook binds an existing folded head
without duplicate credit.

## Frame and scene behavior

The frame member increments the load-stage count and clamped PlayerTable
counter before checking the renderer's asynchronous mode. That gate returns
zero. Flag bit 7 enables a transition countdown: frame 120 can request the
pause-screen transition, frame 180 can start a screen effect at priority
`0x67`, and a signed count of at least 240 selects scene 15 or 16. The signed
`>= 240` comparison and the non-mode-4 branch precede their alternatives in
the native instructions.

Timer zero invokes the first-frame initializer; timer 30 prepares the stage.
The saved scene pointer is the actual StageResourceOwner published by Game
lifetime code. Its state bit 3 is at `+0x3344`; testing TaskInfo's flags would
read the wrong owner state. Release remains the existing cdecl scene-release
call. Timer 5 sets the input latch. Game flag bit 2 sets bit 8 and returns 1.

Session flag bit 5 enables the demonstration exit checks. Channel zero keeps
the original even/odd mode guard before its pointer-table null check, followed
by `current_bits(0x8010F)`. The natural negated disjunction has a matching
independent example in `WindowSnapshotScene574.cpp`. The screen fade is
requested at timer 3540 with priority `0x6D`; timer 3600 requests scene 4.
Graphics flag bit 9 overrides any requested scene with scene 2.

Front advances before the final game flag checks. Bits 4 and 5 each return 3.
Otherwise four Graphics sprites update in order, PlayerRecord receives the
actual empty hook call, both counters clamp through zero additions, the stop
count can decrement, the Timer advances, and the frame counter increments.
The two PlayerTable helpers preserve 32-bit wrapping addition followed by a
signed clamp to `[0,999999999]`.

The draw member resets AnimationPool fields and then tests game flag bit 2.
Both paths return 1. Ghidra's decompiler omits this branch, but the complete
native listing and comparison retain it. The C callbacks return the signed
32-bit member result rather than following the decompiler's void annotations.

## AnimationPool reset order

The directly used 63-byte reset writes `+0xBC`, `+0xC0`, `+0xB8`, then
`+0xC4`. The earlier semantic source wrote those fields in address order and
cached an extra byte pointer. Direct receiver accesses now preserve the native
order and receiver reloads. Ghidra's `CMFCPropertyPage::CommonInit` label is
an analyzer observation; the isolated function's origin remains unknown.

The same maintained file now matches its complete 119-byte post-stage-draw
orchestration, 37-byte high-field cache reset, 17-byte owner invalidation and
25-byte draw-mode setter. The orchestration keeps all ten calls in native
order, then clears the floats at `+0xCC` and `+0xC8`. Existing authored origins
for the orchestration/cache/invalidation are retained. The byte setter remains
an unknown origin.

## Evidence and validation

The locked Japanese TH20 v1.00a Steamless target and MSVC 19.44.35211 are
unchanged. The profile is `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. Attested Ghidra exports in
`.analysis/gpt61-game-frame/` include `frame.asm`, `frame.c`,
`frame-interfaces.c`, `scene-request.c`, `reset.asm` and `frame-callees.c`.

`prove_frame.py` checks complete contributions, every instruction boundary,
internal branch targets and the full PE HIGHLOW field set. Existing canonical
roles, independently exported callees, uniquely located whole support bodies
and the previously bound scene pointer establish relocation destinations.
The fifteen new units' own relocation fields are excluded from prior role
collection. The empty eleven-byte hook is independently located in full.

The first input-block spelling put the null path first; an equivalent positive
conjunction instead emitted a five-byte-longer true-constant test. Keeping
the native negated mode/null disjunction resolves both differences. The
initial `> 239` spelling and reversed scene blocks had equal sizes but five
ordinary byte differences; the native signed comparison and block order
resolve them. The final private context and the useful failed spellings in
`input-mode-attempts.md` remain under `.analysis/`.

Eight declaration headers select 607 existing units in 172 providers.
Including the two new source providers, **622/622 affected-only comparisons
pass from 174 fresh providers**. Every old provider retains all runtime
sections and relocation roles. VM, Dialogue, Phase and Draw retain their
complete previous candidate bytes and roles and remain nonexact. Line,
Infinite, Particle and Progress have unchanged captured include closures and
reuse their previous evidence.

Independent callee export confirms stage preparation returns a 32-bit zero,
although the frame ignores it. Correcting its initial void declaration requires
only the 56-unit, 17-provider Game-header subset to be rebuilt and replayed.
Every affected unit has passing evidence for its final inputs. The complete
Game loading/default-data and Stage table/static-storage proofs pass again.

`replay.log`, `interface-replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json`, `frontier-recheck.log`, `loading-proof.log` and
`stage-proof.log` contain the final evidence. The target, 968 unaffected
canonical products and eight unchanged frontier object/receipt files retain
their hashes. Native jobs ran serially at reduced priority. Canonical Frame
and Reset objects and the four refreshed frontier candidates are in
`build/gpt61-game-frame/`.

Implementation edits require replay of the affected source providers and
`prove_frame.py --canonical`; declaration edits require the captured consumer
closure. The subsequent [Game startup checkpoint](GAME_STAGE_START_EXACT.md)
implements first-frame initialization and stage preparation. The subsequent
[Front score checkpoint](FRONT_SCORE_ADVANCE_EXACT.md) implements advancement
at `0x004B4490`; the pause transition at `0x004E5F30` remains separate work.
