# Record-driven target and Option initialization

Five canonical natural C++ contributions reproduce 1,115 complete native bytes:
three launch callbacks and two controller accessors. Their owned compiler
graph includes an eight-byte cleanup, five INT3 bytes, a 39-byte handler and
44-byte metadata. All seven new code entries match 340 instruction heads and
72 relocations; the metadata adds two independently bound HIGHLOW fields.
Fresh locked builds, complete canonical replay and the full EH graph comparison
pass all 320 affected units in 97 providers, accepting five authored exact roots.

| Head | Bytes | Recovered operation |
| --- | ---: | --- |
| `0x005009F0` | 608 | Choose improving signed vertical deltas and apply record-scaled random aim |
| `0x00500DD0` | 236 | Place at the Option's previous fixed position and apply stored controller angle/spread |
| `0x00500EF0` | 226 | Aim within radius 128 using a local EnemyHandle |
| `0x004FF6F0` | 25 | Convert controller +0x12560 Angle through its real float owner |
| `0x005064D0` | 20 | Read controller +0x12564 as float |

The locked profile is MSVC 19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.

## Target selection and evaluation order

The vertical callback reuses the four canonical EnemyState bit queries from
the horizontal initializer. Its comparison is signed Enemy Y minus Shot Y,
with an initial minimum of 999; it does not take an absolute value. Every
improving candidate updates the minimum, looks up the Shot record, draws from
the real bullet RNG and publishes direction_xy plus draw times record +0x68.
Intermediate improvements consume draws even if a later Enemy replaces them.
If no candidate qualifies, the previous angle remains. Position getters stay
nested in direction_xy's arguments, retaining the native interleaved RNG order.
The intrusive iterator's scope ends before return zero.

The radius-128 callback keeps its EnemyHandle local. It neither writes Shot
+0xA0 nor retains a new target. A present handle resolves through the existing
owner and selects direction_xy; no target selects negative pi/2. The original
unchecked resolved-Enemy use and RET 4 remain.

The Option callback converts `field_110->previous_fixed_ref()` into a real
Vector3, sets Motion position, then sets the angle to controller angle plus
record angle plus record +0x68 times controller +0x12564. It consumes no RNG
draw. The controller accessors preserve Angle's conversion call and x87 float
return, rather than replacing the Angle view with a raw scalar read.

The three void operations belong to one comma sequence returning zero.
Separate expression statements produce 239 bytes with three extra NOPs.
Putting record spread before the controller-factor call also preserves the
native record-pointer load before the SSE load. Both changes reproduce the
complete 236-byte contribution without changing call interfaces.

## Independent ownership and table evidence

The emitted cleanup/handler and self-referential metadata uniquely locate
`0x0056A610`, `0x0056A61D` and `0x005AB4B0`, without using the root's handler
operand. Complete 13/39/44-byte comparison and both metadata HIGHLOW sites
agree. Ghidra lists the handler but omits the cleanup, whose full code and
padding are established by the compiler graph and locked-target decoding.
Compiler code receives no authored credit.

A natural 15-byte no-op Shot initializer independently and uniquely matches
the existing ECL default head at `0x00414B50`. Both use one ignored stack word
and return zero; the typed Shot member needs no cast to a different class.
This alias receives no second mapping, unit or physical-byte credit.

The compiled sixteen-entry initialize prefix matches all 64 bytes and fifteen
HIGHLOW fields at `0x00573178`. It includes that no-op at index 13 and the two
adjacent callbacks at 14/15. This covers every initialize selector observed in
the original SHT audit; complete array bounds remain open.

## Evidence and publication scope

Evidence is `.analysis/gpt61-shot-record-initialize/`: attested `native.txt`,
`neighbors.txt`, `controller-getters.txt`, `eh-range.txt`, their query logs,
`inputs/`, `prove.py`, `proof.log`, `items.json`, `eh.json`, the failed
`SeparateStatements.cpp` and its instruction diff. Keep Record-private.obj
and its receipt under `build/gpt61-shot-record-initialize/` for the typed prefix.

The canonical owner is `src/PlayerShotRecordInitialization.cpp`, built as
`build/gpt61-shot-record-publication/Record.obj` with the profile above.
PlayerStorage.hpp gains six nonvirtual declarations, including the folded
no-op. Captured includes select 313 old units in 96 providers. With seven new
units, fresh builds and complete canonical replay pass 320/320 units in 97
providers. All 96 old providers conserve their complete runtime sections and
relocation identities. StateFrame.obj and Movement.obj are refreshed and retain
complete runtime and valid receipts.

The new provider preserves all private callback/no-op runtime, EH metadata and
constants; only the independently proved 64-byte analysis prefix is omitted.
The target and 1,328 unaffected/protected files retain their hashes, as do all
captured headers of four original isolated ABI baselines. Compiler code and the
folded no-op add no authored credit.

Evidence is `.analysis/gpt61-shot-record-publication/`: `old.json`,
`items.json`, `contexts.json`, `build.log`, `replay.log`,
`canonical-graph-proof.log`, `products-proof.log` and `accept.log` for
GPT61/SHOT-RECORD-INITIALIZE-01. The graph proof invokes
`prove.py build/gpt61-shot-record-publication/Record.obj` after the fresh build
to verify the entire metadata and its links, together with the folded no-op.
