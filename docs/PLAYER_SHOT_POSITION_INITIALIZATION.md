# PlayerShot position and retained-target initialization

Eight natural C++ contributions reproduce 1,375 complete native bytes, 382
instruction heads and 76 independently bound relocations in the locked Japanese
TH20 Steamless target. The canonical provider uses MSVC 19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Fresh locked builds and complete canonical replay pass 599/599 affected units
in 166 providers. Seven authored roots add 1,343 exact bytes; the complete
32-byte Motion utility remains origin-pending.

| Head | Bytes | Recovered operation |
| --- | ---: | --- |
| `0x005010A0` | 111 | Add signed random X displacement scaled by 32; set animation scale to 2,2 |
| `0x005011D0` | 97 | Set Y to 480, then apply the same X displacement |
| `0x00501240` | 362 | Retain a valid target, or search within radius 640; set aim |
| `0x005013B0` | 451 | Use the same target gates, then add signed pi times 5/90 spread |
| `0x00501580` | 25 | Set Shot byte +0x114 to one |
| `0x00501650` | 278 | Set that byte, clear flags bit zero and select a six-degree biased angle |
| `0x00506030` | 32 | Add a float to Motion position X |
| `0x00479020` | 19 | Return Player's Vector3 at +0x20C4 by reference |

## Retained-target gates and complete extents

Both target callbacks clear the saved EnemyHandle when the Context has no
EnemyController. Otherwise they search with radius 640 only if the saved
identifier is zero. A nonzero identifier must pass the Controller's existing
has_identifier query. A nonzero targeting_disabled result also rejects the
resolved Enemy; either rejection clears the handle and joins the final return.
A successful lookup sets direction_xy from Shot to Enemy. If no target
qualifies, the prior angle stays unchanged. Original unchecked resolved-Enemy
use remains.

The spread callback obtains both position references, consumes signed_unit,
computes draw times pi times 5 divided by 90, then evaluates direction_xy and
adds the spread. The resulting direction stays in a float local before set_angle.
Both callbacks use a common final zero return. Natural if/else clauses and
goto joins emit the complete native jump sequence, including eight unreachable
jumps omitted by Ghidra's function/range listing:
`0x00501271`, `0x00501276`, `0x00501330`, `0x00501362`,
`0x005013E1`, `0x005013E6`, `0x005014A3`, `0x005014DB`.
Locked-target decoding and compiler output agree on those heads and every
branch destination. The complete local CFG reaches 104/119 heads respectively
and confirms all eight omitted jumps are unreachable from entry. All 362/451
bytes are compared.

## Position and biased angle

The X-addition helper updates only Motion.position.x. The two callers retain
one signed random draw and the separate animation/Y operations in native order.
This generic Motion utility's original authorship remains under review.

The biased callback reads Player +0x20C4.x through the 19-byte reference getter.
Values below -0.1 select negative pi/180 times six plus negative pi/2; values
above +0.1 select the positive deviation; all remaining values select negative
pi/2. The nested ternary retains the second Player lookup and getter when the
first comparison is false. The broader role of this Player vector remains unknown.
The -0.1 literal independently has one aligned occurrence at `0x005732D0`.

The compiled twenty-nine-entry member-pointer prefix uniquely locates
`0x00573178`, matching all 116 bytes and 28 HIGHLOW fields. It covers entries
0..28, including existing wandering and zero-length-mode4 owners, the folded
no-op and repeated byte-114 callback. The no-op is rechecked from the retained
complete 15-byte Record-private.obj contribution. Full table bounds remain open.

## Evidence and publication scope

Evidence is `.analysis/gpt61-shot-position-initialize/`: frozen `inputs/`,
`native.txt`, `complete-range.txt`, `player-getter.txt`, their attested query
logs, `prove.py`, `proof.log`, `items.json` and `prepare.log`. The complete
older jitter/helper exports remain in `.analysis/gpt61-shot-angle-initialize/`.
The private provider is `build/gpt61-shot-position-initialize/Position-private.obj`
with its receipt and source `inputs/Position.cpp`.

The canonical owner is `src/PlayerShotPositionInitialization.cpp`, built as
`build/gpt61-shot-position-publication/Position.obj`. PlayerStorage.hpp gains
six nonvirtual declarations, Motion.hpp one and Player.hpp one. No layout
changes. Captured include closures select 591 old units in 165 providers;
with eight new units, fresh builds and complete canonical replay pass all
599/599 in 166 providers.

All 165 old providers conserve complete runtime sections and relocation
identities. Seven affected contexts retain full runtime and fresh valid
receipts: Movement, StateFrame, Infinite, Line, VM and the Hits/Callbacks typed
prefix probes. All 1,802 protected files retain their hashes. Four original
isolated ABI baselines retain every captured header hash. The new provider
preserves the complete private runtime except its 116-byte analysis prefix.

Evidence is `.analysis/gpt61-shot-position-publication/`: `old.json`,
`items.json`, `contexts.json`, `build.log`, `replay.log`, `driver.log`,
`canonical-proof.log`, `products-proof.log` and `accept.log` for
GPT61/SHOT-POSITION-INITIALIZE-01. The canonical proof additionally verifies
both complete local CFGs. Documentation and closed-preimage cleanup require
no additional replay.

The next initialize-table entries to review are 29/31, pointing to
`0x00501770` and `0x005017C0`. Entry 30 repeats the accepted byte-114 callback;
extend the independently compiled prefix only after complete callback review.
