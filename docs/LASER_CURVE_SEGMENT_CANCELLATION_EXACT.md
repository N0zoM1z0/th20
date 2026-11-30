# Curve segment retirement and remaining shape cancellation

Curve's mutable-mask splitter and its ellipse/star cancellation callers now
reproduce complete native contributions. The same analysis separates the
Timer subtraction facade from its existing arithmetic core and preserves the
temporary parameter record's exception cleanup.

| Contribution | Address | Body bytes | Complete comparison | Origin |
| --- | --- | ---: | ---: | --- |
| `Timer::subtract` core | `0x00429E70` | 28 | 28 | Authored; existing exact unit |
| `Timer::operator-=(int32_t)` | `0x004C9170` | 26 | 26 | Authored |
| `LaserCurveInf::cancel_segments` | `0x004CDEF0` | 802 | 802 | Authored |
| `LaserCurveInf::cancel_ellipse` | `0x004CC690` | 690 | 690 | Authored |
| `LaserCurveInf::cancel_star` | `0x004CE8E0` | 694 | 694 | Authored |
| Split parameter unwind | `0x00569B00` | 8 | 13 | Compiler |
| Split EH handler | `0x00569B0D` | 42 | 42 | Compiler |

## Mutable mask and retained runs

The +0x38 method takes a mutable byte mask and signed segment count, returning
integer zero or one. It first counts leading marked samples. A nonzero prefix
is removed by shifting the remaining mask bytes forward. When `field_1324`
is nonzero it also shifts complete 0x20-byte sample records. It subtracts the
prefix from Timer +0x48 and `parameters.count`; fewer than four remaining
samples set retirement phase one and return one.

It then records the length of the first unmarked run. Later unmarked runs of
at least four samples create child Curves only when `field_1324` is zero.
Each attempt copy-constructs `LaserType2Parameters`, sets its path to the
parent's embedded head, sets the run count and adjusted time, disables sound
with `sound = -1`, sets `field_50 = 999` and calls the Controller creator with
type two. The creator result is ignored. The parameter copy owns its command
vector and is destroyed after each attempt; the raw path pointer is borrowed
for the initializer's established forward-chain copy.

Finally, a first run of at least four samples becomes the parent's new count
and sets `field_1320 = 9999`. A shorter run sets retirement phase one. Both
final paths return zero. The incoming segment-count break test, signed loop
bounds and nonzero-mode behavior remain as observed.

The first candidate assigned the minus-one sentinel to `command_index`.
The native store is at copy+0x3C, identifying `sound`; the accepted initializer
also confirms that a negative sound suppresses the request. The corrected
source preserves that real field rather than the misleading decompiler local.

## Timer interface correction

The native 26-byte entry forwards its unchanged integer argument to the
28-byte subtraction core. The core performs modulo-32-bit negation and calls
integer `+=`. The outer assignment operator gives the Curve caller its native
right-operand-first evaluation. An ordinary method call introduced a receiver
temporary and produced an 814-byte splitter instead of 802 bytes.

The existing exact 28-byte unit is therefore named `Timer::subtract`, while
the new 26-byte entry owns `operator-=`. Postfix decrement continues to call
the core directly and retains all 24 native bytes. Both subtraction methods
are reviewed as authored parts of the game's custom sixteen-byte Timer
protocol, corroborated by the established Ending/clock consumers and Curve's
Timer+0x48 receiver. The old core receives its first authored classification;
its previously exact bytes are unchanged. The separate integer `+=` candidate
still has the known extra XORPS and remains nonexact.

## Shape predicates and exception ownership

Virtual +0x3C is a six-argument ellipse cancellation method; +0x40 is a
seven-argument star method with two radii and an integer side count. Both
return the hit count and retain the original 512-byte mask, sample traversal,
counter updates, periodic effects and whole/partial retirement. They use the
existing exact ellipse and star predicates. The shared provisional void
declarations are replaced by these real interfaces.

The splitter's complete 55-byte EH code graph and 44-byte unwind/FuncInfo
block are located together independently of its incoming handler field.
The cleanup tail-calls `LaserType2Parameters::~LaserType2Parameters` and owns
five original INT3 bytes after its eight-byte body. The handler checks both
cookies. Metadata at `0x005AAD54` contains the two verified HIGHLOW fields;
FuncInfo starts eight bytes into it. Vtable bindings, full instruction heads,
branch destinations and every code/data relocation agree.

## Compiler and replay scope

The Timer provider retains its pinned MSVC 19.44.35211 `/GS- /fp:precise`
profile. The new cancellation provider uses `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. One maintained body owns each operation.

Adding the real Timer declaration requires its captured include closure:
1,217 existing units across 376 source providers. The three Curve bodies,
Timer facade and two compiler units add six units in one new provider,
selecting 1,223 units across 377 builds. No previously stale provider belongs
to this closure. All 1,223 units passed fresh locked-compiler canonical replay,
including complete owned extents and relocations. Twelve supporting checks
also passed for the cancellation metadata, Curve vtables and existing
Curve/Line/Controller code and data graphs. Private evidence and compiler
controls are retained in
`.analysis/gpt61-curve-split/`; canonical providers are the existing
`build/core141-canonical/Timer.obj` and new
`build/gpt61-curve-split/Cancellation.obj`, with their receipts.
