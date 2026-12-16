# Enemy ECL variable readers

The 5,102-byte routine at `0x004995D0` is `Enemy::read_float`; the
4,157-byte routine at `0x0049ABC0` is `Enemy::read_integer`. The attested
`EnemyInf` vtable at `0x005703CC` binds them at slots `+0x10` and `+0x08`.
The adjacent write destinations are already maintained as
[`Enemy::float_destination` and `Enemy::integer_destination`](../../src/EnemyVariables.cpp).
The readers return floats in x87 `ST(0)` and signed integers in `EAX`.

Both readers add 10,000 to the signed operand and dispatch through an
unsigned `<= 126` bound. Their tables are not interchangeable. The float
reader has 106 non-default entries, and the integer reader has 111. For
example, `-9998` takes a separate early branch in the float reader but
dispatches to the integer default. The shared initial physical order is
`-10000, -9999, -9987, -9878`; these cases consume the live process RNG in
both readers. Do not sort the maintained cases by operand or route integer
reads through the floating-point reader.

| Reader | Body | Alignment and table | Compared extent |
| --- | ---: | --- | ---: |
| Float | 5,102 bytes, 1,117 heads, 184 calls | `66 90`, 127 pointers at `0x0049A9C0` | 5,612 bytes |
| Integer | 4,157 bytes, 951 heads, 179 calls | `0F 1F 00`, 127 pointers at `0x0049BC00` | 4,668 bytes |

All 127 table words have HIGHLOW relocations in each reader. The float body
has 33 HIGHLOW fields and the integer body has 18. The integer body includes
an unreachable jump at `0x0049BAEF` that Ghidra omits from its function
listing. Preserve it when reconciling that case's exit.

## Float reader and direct helpers

[`src/EnemyReadFloat.cpp`](../../src/EnemyReadFloat.cpp) matches the entire 5,612-byte
float contribution with 344 relocations. The locked MSVC x86 build preserves
the `0x278` frame and the complete physical case order. `-10000` masks the
unsigned RNG result with `0x7FFFFFFF`; seven unsigned-to-float conversions use
the same 16-byte double bias at `0x0056CDD0`. Signed counters stay signed when
converted, despite their maintained unsigned storage. `-9988` reads the
fraction of the timer at `Enemy+0x130`; the integer sibling reads its whole
frame count.

The selected-Enemy float branches check the handle and resolve it again on a
hit. `-9963` and `-9962` return `0.0f` and `128.0f` on a miss, respectively.
The integer branches with those IDs do not have the null fallback. The
`-9874` distance path gates on graze-reward activity in controller zero, then
resolves the first nonzero handle; it does not skip a stale result and search
later entries. The distinct `-9908` query traverses the controller's observed
list and counts enemies for which `Enemy::hud_hidden()` is false.

The visible-count method compares 219 body bytes and separately matches its
52-byte EH text extent at `0x00568380` and 44-byte unwind map and FuncInfo at
`0x005A9E30`. The float reader has no disjoint EH. The motion Y-vector read and
a controller field read fold to existing physical entries at `0x00474D40` and
`0x00438500`; they add no duplicate credit. The 92-byte first-target method
matches, but the separate stock `std::ranges::find_if` instantiation is 201
bytes with the pinned headers versus 219 native. The exact 47-byte predicate takes `EnemyHandle` by value and tests its
identifier, not the result of resolving it.

Evidence for the locked Japanese 1.00a Steamless target is under
`.analysis/gpt62-enemy-frame/`: `variables.tsv`, `variable-extents.log`,
`canonical-primary.log`, and `owned-check.log`. Run
`scripts/repo-python scripts/verify-enemy-variable-read-extents.py` for the
conversion constant and visible-count EH. The two changed owner headers
required only their captured closure: 716 existing units across 199 providers.
The ten new physical units passed separately.

## Integer reader and the remaining exit

[`src/EnemyReadInteger.cpp`](../../src/EnemyReadInteger.cpp) preserves all
111 active cases and the original `0x154` frame. MSVC's floating-point
exception mode emits the three native `WAIT` instructions after conditional
x87-to-integer conversions (`-9874`, `-9911`, `-9910`). The signed animation
script-index accessor at `0x00498950` and 219-byte marked-Enemy count at
`0x00499210` are canonical exact. The marked count tests state word `+0x354`
bit 28 and shares the visible count's complete EH extent.

The maintained reader now preserves the native redundant case terminator
following the return from operand -9892. At 0x0049BAEA the actual return
branches to 0x0049BBF7; the following jump at 0x0049BAEF instead targets
the zero-result switch exit at 0x0049BBF5. None of the 127 native table
entries targets the redundant jump. A scoped case followed by an ordinary
C++ break reproduces this control flow. The break is unreachable, and its
precise original source spelling is inferred, not established by debug
information. It is retained as the observed switch terminator, rather than
as arbitrary byte padding or a fabricated runtime condition.

The complete locked-compiler 4,157-byte body and its 4,668-byte contribution
match, including the three original alignment bytes, 127-entry jump table,
and all 324 independently bound relocations. The earlier 4,152-byte
candidate omitted the terminator and is superseded. The two existing
helper bodies and their shared exception region retain their exactness.
The old private probes remain useful evidence for the rejected explicit
default and the independently compared case layout.
