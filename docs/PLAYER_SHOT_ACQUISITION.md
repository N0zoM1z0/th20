# PlayerShot pool and heap acquisition

Three private natural C++ roots reproduce 385 complete native bytes, 113
instruction heads and seventeen independent relocations. The existing
413-byte Shot constructor, 86-byte padded pool constructor, 29-byte handler
and 36-byte pool metadata also agree in full. Public adoption is next; these
private results add no exact credit.

| Head | Bytes | Operation |
| --- | ---: | --- |
| `0x00506210` | 214 | Reuse a free Shot, or allocate and prepend a heap Shot |
| `0x00505FC0` | 79 | Advance a nonzero low-16 identifier and pack the player index |
| `0x005041B0` | 92 | Allocate and value-initialize one 0x124-byte Shot |

The free path detaches the front link, prepends it to the active list, writes
the current identifier and advances the controller counter. The heap path
sets state bit 24, selects player zero, advances the counter and returns the
new Shot. Its unchecked allocation result and explicit player-zero selection
remain. The debug label retains its original doubled backslashes. An explicit
else after the returning free branch adds a two-byte unreachable jump; the
maintained candidate lets the heap path follow that branch.

## Class construction and compiler controls

The current struct with a user-provided constructor produces a 122-byte
exception-enabled factory. Moving the same field initializers into the class
and defaulting the constructor preserves all 413 native constructor bytes.
The defaulted struct's factory is 141 bytes with EHsc and 79 with EHs-c-.
Changing only the class key to class, with public members and the same layout,
adds MSVC's /sdl preclear call. The defaulted class factory is 154 bytes with
EHsc; EHs-c- reproduces the complete native 92-byte factory.

The potentially throwing constructor trait stays unchanged and is checked in
the private factory source. No noexcept annotation is added. The caller uses
EHsc and the separately instantiated generic factory uses EHs-c-. Both use
MSVC 19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl`.
The factory shares DiagnosticObjectFactories.hpp's existing new-expression
body. Its class preclear and intrusive helpers fold to existing physical code
and receive no duplicate credit. Generic factory authorship remains pending.

Evidence is `.analysis/gpt61-shot-acquire-class/`: frozen `inputs/`,
`class-model.diff`, `prove-allocation.py`, `prove-caller.py`, `prove.py`,
`proof.log`, `pool-proof.log`, `ehsc-control.log` and `items.json`. Keep
Caller-private.obj, Acquire-private.obj, Allocation-private.obj and
Allocation-EHsc.obj with their receipts under the matching build directory.
The earlier struct and defaulted-struct controls remain under
`gpt61-shot-acquire` and `gpt61-shot-acquire-defaulted`, including their frozen
headers and the failed WithElse.cpp. Attested disassembly and query log are
under `.analysis/gpt61-shot-acquire/`.

Public adoption changes PlayerStorage.hpp's class key, member defaults and
constructor declaration, removes the duplicate out-of-line constructor body,
and corrects DamageRegion.hpp's forward declaration. Captured includes select
390 old units in 108 providers; three new units make the planned scope 393
units in 110 providers, plus valid private contexts. Review the UPlayerShot to
VPlayerShot symbol correction separately from machine-byte conservation.
