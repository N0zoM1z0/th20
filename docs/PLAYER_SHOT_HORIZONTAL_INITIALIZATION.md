# Horizontal target and sweep initialization

Natural C++ canonically reproduces the complete 590-byte callback at
`0x00500380`, its four EnemyState boolean queries and the 46-byte sweep
initializer at `0x00500EC0`. These six game-specific bodies total 737 bytes.
A separate 24-byte scalar forwarding layer is also complete, with original
authorship still under review. The owned compiler graph has an eight-byte
cleanup, five INT3 bytes, a 39-byte handler and 44-byte metadata. Fresh locked
builds, complete canonical replay and the complete EH comparison pass for all
453 affected units in 131 providers, accepting six authored roots / 737 bytes.

All comparisons use locked MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
The nine code entries cover 251 native instruction heads and 49 relocations;
the complete metadata adds two independently resolved HIGHLOW fields.

## Candidate selection

The horizontal initializer traverses the real Enemy list with IntrusiveIterator.
Its four ordered boolean tests reject EnemyState word00 bits 0 and 5, then
word04 bits 11 and 10. Their native heads are `0x00506910`, `0x005068F0`,
`0x00506930` and `0x005069E0`; sizes are 23/26/26/26 bytes. Each reads the
actual game-owned +0x2C8/+0x2CC words and returns a bool consumed through AL.
Their game-specific ownership is supported by the concrete EnemyState layout,
the callback's receivers, ECL 503/538/540 flag operations and spawn's
viewport-relative bit. Broader gameplay names remain neutral.

An eligible Enemy must have Y at least Shot Y minus 24. The callback selects
the smallest absolute X separation strictly below the current minimum,
initially 999. Ties retain the first candidate. It recomputes the separation
when accepting a candidate, then updates Motion's angle through direction_xy.
With no candidate, the previous angle remains. The original unchecked
controller use and ordered floating comparisons remain.

The 24-byte absolute_forward layer calls the existing 35-byte scalar_math
absolute owner. Calling that owner directly would lose a native call layer.
The complete wrapper independently locates `0x004FE850`; it receives no authored
credit. The maintained 19-byte Enemy::state_value control reproduces the
already canonical Session getter at `0x004989F0`, with no duplicate credit.

The sweep initializer clears EnemyHandle and the four-bit mode at Shot flag
bits 2..5. It complements the accepted targeted-sweep update, which begins its
selection protocol in mode zero. Both initializers retain RET 4.

## Lifetime and complete EH ownership

The iterator's scope ends before return zero. Keeping it alive through return
creates a saved return slot and a 597-byte root, moving the cookie/frame
layout to another valid native EH graph. Reversing the Y comparison's source
operands changes getter evaluation, adds a float spill and produces 605 bytes.
The accepted source keeps Enemy Y on the left and destroys the iterator before
the return; it matches all 590 bytes and 168 instruction heads.

The emitted cleanup, handler and self-referential metadata uniquely locate
`0x005683C0`, `0x005683CD` and `0x005A9E04`, independently of the root's handler
operand. All 13/39/44 bytes and metadata HIGHLOW fields agree. Ghidra's bounded
range omits the cleanup but lists the full handler; complete locked-target
decoding and the unique compiler graph establish the missing code entry.
Compiler contributions receive no authored credit.

The compiled twelve-entry initialize prefix contains null and entries 1..11,
including repeated length-mode-1 members. Its complete 48-byte pattern and
eleven HIGHLOW fields independently locate `0x00573178`. This extends the
earlier four-entry prefix; complete array bounds remain open.

## Evidence and publication scope

Keep `.analysis/gpt61-shot-horizontal-initialize/`: `inputs/`, `prove.py`,
`proof.log`, `items.json`, `eh.json`, failed comparison sources and logs,
attested helper/handler/sweep listings and their query logs. The main native
body is in `.analysis/gpt61-shot-data-identities/native.txt`. Retain
Horizontal-private.obj and StateAccessor.obj with receipts under
`build/gpt61-shot-horizontal-initialize/`.

The canonical owner is `src/PlayerShotHorizontalInitialization.cpp`, built as
`build/gpt61-shot-horizontal-publication/Horizontal.obj` with the profile above.
EnemyState.hpp and PlayerStorage.hpp gain only nonvirtual declarations.
Captured includes select 444 old units in 130 providers. With nine new units,
fresh locked builds and complete canonical replay pass 453/453 units in 131
providers. All 130 old providers retain complete runtime sections and relocation
identities. StateFrame.obj, Movement.obj, Infinite-context.obj and Line-context.obj
are refreshed and retain complete runtime and valid receipts.

The new provider conserves all private runtime, EH metadata and constants;
only the independently proved 48-byte analysis prefix is omitted. The target
and 1,252 unaffected/protected files retain their hashes, as do all captured
headers of four original isolated ABI baselines. Scalar forwarding remains
origin-pending; compiler code receives no authored credit.

Publication evidence is `.analysis/gpt61-shot-horizontal-publication/`:
`old.json`, `items.json`, `contexts.json`, `build.log`, `replay.log`,
`canonical-graph-proof.log`, `products-proof.log` and `accept.log` for
GPT61/SHOT-HORIZONTAL-INITIALIZE-01. The additional graph proof invokes
`prove.py build/gpt61-shot-horizontal-publication/Horizontal.obj` after the
fresh build, covering the complete 44-byte metadata and its links to both
canonical code entries.
