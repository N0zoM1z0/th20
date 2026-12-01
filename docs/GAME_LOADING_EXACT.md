# Complete Game loading

`GameController::load()` at `0x004BAD40` reconstructs the complete native
loading orchestration. Its 4,119-byte body preserves renderer readiness and
abort polling, live configuration reads, record/replay decisions, resource
creation, Context publication, music preparation, sound/effect waits and
graphics/worker transitions. Success returns zero. Every failure converges
on `0x004BBD18`, sets game flag bit 3, updates Graphics, detaches the Graphics
Worker and invokes the owner's virtual `TaskInfo::enable` slot before
returning -1. Success also enables the task nodes after its state transitions.

The comparison owns 4,152 bytes: all 4,119 code bytes, one compiler alignment
NOP and the complete eight-entry, 32-byte path-selection table. Its 1,064
instruction heads contain 219 direct and five indirect calls. All fourteen
unreferenced failure jumps omitted by Ghidra's listing remain included.

## Native protocols retained in source

Configuration choices are fetched independently for all eight writes. The
first four target live record offsets `1C/24/20/28`; the next four target
`0C/14/10/18`. Folded helper names in the provisional ledger identify other
callers' types, so their actual store offsets must be reconciled before
assigning PlayerRecord meanings. The five added Context/PlayerRecord setters
are ordinary field assignments on the real owners. Their complete 22-byte
bodies locate their already-known physical heads independently and receive
no duplicate exact credit.

Normal play initializes the two relevant progress counters to 2. The practice
paths use 7, or the retained practice selection minus one. The stage test is
the original signed `<= 1`. Progress counters retain signed comparisons,
score comparison uses both unsigned 32-bit halves through a natural 64-bit
expression, and the saved byte is sign-extended. Live pointer/getter calls
remain repeated rather than cached.

The renderer wait reads signed field `+0x18` in the first `0x28`-byte slot
through a byte-strided borrowed view. The two frame-time setters return
`double`; their ignored results still require the native x87 stack pops.
The existing EnemyController reset accepts the ECL filename even though its
native body does not read that argument. Draw callbacks are the real typed
Graphics function pointers and are cleared to null.

The three writable mode-default arrays form a complete 72-byte data
contribution. Their six signed entries are:

| Destination | Initial values |
| --- | --- |
| Session `+78` | `5, 5, 5, 5, 0, 0` |
| PlayerTable `+218`, before multiplying by 100 | `10000, 10000, 10000, 10000, 10000, 100000` |
| PlayerTable `+21C`, before multiplying by 100 | `200000, 500000, 700000, 1000000, 500000, 1000000` |

The complete compiled data uniquely locates the group at `0x005AFD08` in
the target's writable `.data`, independently of the three loading code fields.
The source preserves unchecked indexing and static initialization.

## Compiler and evidence

The target remains the locked Japanese TH20 v1.00a Steamless file. The locked
MSVC 19.44.35211 profile is `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. Attested Ghidra exports under
`.analysis/gpt61-game-loading/` include `loading.asm`, `interfaces-1.c`,
`interfaces.asm`, `global-xrefs.txt`, `replay-name-peer.asm` and
`start-mode-peer.asm`. Earlier factory/allocator exports supply the remaining
creation interfaces. The caller's 363 relocation fields use existing canonical
roles, independently reviewed callee bodies/ABIs, complete folded setters,
uniquely located data and strings, and source-local control-flow labels.
Peer consumers establish the replay filename and signed start-mode globals.
The unit's own manifest fields are excluded when gathering prior role evidence.

An initial word-matrix renderer view emitted an extra integer multiply;
the reviewed byte stride plus field offset produces the native addressing.
The initial ordinary/practice block order and one default value were corrected
from the full native control flow. Grouping the live-record reset statements
in one scope reproduces the native post-call NOP. An int-returning setter
hypothesis emitted 75 bytes instead of the complete native 69 and did not
resolve that NOP; its private probe is retained, and the validated void
contract is preserved.

`private-proof.log` and `prove_loading.py` cover the complete body, owned
table/alignment, instruction heads, branch targets, PE HIGHLOW fields,
folded setters and all writable default data. The private source/headers and
receipts remain in `.analysis/gpt61-game-loading/context/` and
`build/gpt61-game-loading/`.

## Affected validation

The ten shared declaration headers and two setter implementation files select
850 existing units in 257 providers. Including the new loading unit,
**851/851 affected-only canonical comparisons pass from 258 fresh providers**.
Of the old providers, 255 retain complete COFF contents apart from timestamps
and literal-label numbers. The remaining two retain every old runtime section
and relocation role, adding only the five verified 22-byte setter bodies.
SafeSEH handler indices are compared by identity; compiler debug/checksum
bookkeeping is excluded from the runtime-section comparison.

The fresh complete VM, Dialogue, Phase, Line, Infinite, Particle, Progress and
Draw candidates retain their previous bytes and relocation roles. All eight
remain nonexact. The complete Stage table/static-storage proof passes again.
The target and 796 unaffected canonical object/receipt files retain their
hashes. Native jobs ran serially at reduced scheduling priority.

Canonical evidence is `replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json`, `stage-proof.log` and `frontier-recheck.log` under
`.analysis/gpt61-game-loading/`. The loading object and eight latest frontier
candidates are in `build/gpt61-game-loading/`.

For a loading implementation change, replay
`--source src/GameControllerLoading.cpp`, then run `prove_loading.py --canonical`
for all 72 data bytes and folded bindings as well as the complete code/table.
Shared-header changes require their captured consumer closure. The remaining
21 loading callee bodies are still separate interfaces; Game update/draw and
their two registered callbacks also remain pending. This checkpoint establishes
the complete loading orchestrator and its default data.
