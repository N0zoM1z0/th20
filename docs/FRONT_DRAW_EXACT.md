# Front drawing and signed numeric text

`FrontInf::draw()` at `0x004B5790` and `draw_secondary()` at `0x004B4730`
reproduce their complete 52-byte and 4,179-byte contributions. The secondary
draw has 1,046 instruction heads and 354 independently bound relocations.
Twenty supporting heads add 2,393 bytes. The 22 new units contain 6,624 bytes;
fourteen game-specific methods contribute 6,173 authored bytes. Isolated
accessors, setters, Timer forwarding and the generic pad formatter retain
pending origins.

## Drawing behavior and widths

The primary draw selects graphics clip four, draws the actual PlayerFeedback
owner and returns integer one. Secondary drawing preserves the spell elapsed
clock, decoded saved clock, saved/current scores, progress denominators, power
fractions and gated boss clock. Alpha comes from the real Animation color
word at `+0x490`, with separate live observations for text and shadow. The
existing Animation pointer slots supply the final clock's position and color.
Font, layer, alignment, scale and color changes retain their original order.

The saved-score getter still returns 64 bits. This caller snapshots that value
and the sign-extended continue value before setting alignment, then passes the
signed low score word and continue word to score formatting. The current
displayed score instead zero-extends its low 32-bit word. The 103-byte Ascii
score method accepts a signed 64-bit score, computes `score * 10 + continues`,
formats into the selected buffer and submits text. Its grouped-score callee
at `0x00453500` remains a reviewed interface.

Card decoding returns `999/99` for invalid encoded time. Otherwise it preserves
the original division/remainder and `934/67` offsets. Repeated Card and
PlayerRecord lookups stay live, including separate divisor queries in the
fractional displays. The standard threshold selector uses the existing
31-integer table at `0x005AFED8`. Its mutating getter clamps `+0xC4` to
`0..100`; the subsequent unchecked index is preserved rather than inventing
a larger table.

PlayerFeedback drawing preserves combo catch-up, the 120-frame feedback timer,
six-frame color alternation, enabled-dependent alpha, `hit`/`hits`, and ordered
Ascii state restoration. Its complete 683-byte contribution has 183 heads and
61 relocation fields. The combo query uses the genuine Timer base and returns
the original full integer result.

## Signed Ascii queue protocol

The numeric Ascii overloads take **signed 32-bit values**. The native converter
at `0x004524F0` explicitly tests negativity and writes `'-'` before converting
the magnitude. This corrects the earlier provisional unsigned declaration of
the padded overload. Its existing caller keeps the same machine code and
physical call target; only the independently verified `IHD` to `HHD` symbol
identity changes.

The 78-byte buffer selector chooses the actual 320-row TextLine array or the
owner's scratch buffer when full. Variadic formatting and plain numeric
formatting retain recursive-mutex slot 18. Prefix/suffix variants preserve
string_view copying and termination. The 104-byte text method returns early
when the queue is full and otherwise passes `text.data()` to `strcpy_s` with
the original 256-byte capacity. Text enqueue at `0x0046CA40` remains a reviewed
interface on the real Ascii owner.

The 214-byte pad helper converts a signed value, shifts existing characters
backward, writes the requested pad and terminates. Its return is
`length + padding`, including when the requested width is shorter than the
number. Shadow alpha uses the real packed color word's alpha byte; the union
preserves the Ascii layout and existing constructor behavior.

## Complete comparison and useful compiler findings

The target is the locked Japanese TH20 v1.00a Steamless executable. New units
use locked MSVC 19.44.35211 with `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. Existing providers keep their captured profiles.
Evidence lives in `.analysis/gpt61-front-draw/`:

- `draw.asm`, `support-full.asm`, `children.c`, `charconv.c`,
  `charconv-peer.c` and `charconv-eh.asm` are attested native exports.
- `prove_draw.py --canonical` checks complete contributions, all exported
  instruction boundaries, internal branches and native HIGHLOW fields.
- `prove_support.py` additionally checks both formatters' complete 13-byte
  cleanups, 39-byte handlers and 44-byte metadata blocks. Their metadata
  bases are `0x005A95D0` and `0x005A95A4`.
- The signed charconv support comparison covers all 728 owned bytes: 659 code
  bytes, alignment, eight jump-table entries, the case map and trailing INT3
  bytes. Its 39-byte handler and complete 36-byte noexcept FuncInfo also agree.
  Digit-table binding comes from the separate unsigned converter's indexed
  reads; FuncInfo comes from unique complete data. Local table targets derive
  from compiled layout. These library bodies add no authored credit.
- Existing canonical roles, whole independent helper searches, the complete
  aligned HUD format group, the accepted Front vtable anchor and separate
  float readers bind data and call targets. No drawing relocation is solved
  from its own target field. See `data-xrefs.txt` and `digits-xrefs.txt`.

The unsigned hypothesis was disproved by the native negative-sign path; its
obsolete private build copies have been retired. Switching this full support
translation unit to C++17 fails the real Worker header's `std::jthread`. The
later [isolated score experiment](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md)
compiles without that header and records both language modes. Correct signed
conversion reproduces the whole backend with C++20, while the deeper copy
chain still needs its own profile/provider evidence.

Braced construction of the shifted progress position preserves X evaluation
before the Y/Z constructor arguments. Parenthesized construction changes that
sequence. Explicit indexed buffer endpoints and the positive-padding branch
reproduce the complete pad helper; changing them to pointer addition or an
opposite early branch does not. These findings apply to this compiler/profile.

Six public headers select 578 old units in 117 captured providers. Validation
uses those source filters plus the two new providers: **600/600 canonical
comparisons pass from 119 fresh providers**. All 117 old providers retain
their complete runtime contents and relocation roles after the verified
padded-int32 symbol migration. Four affected frontier candidates retain
their complete prior code/roles and remain nonexact; four reuse unchanged
closures. The complete Game loading/default-array proof passes. The target,
1,090 unaffected canonical files and sixteen prior frontier files retain
their hashes. Canonical objects and receipts are
`build/gpt61-front-draw/Draw.obj` and `Support.obj`; results are
`replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json`, `frontier-recheck.log` and `loading-proof.log`.
Future implementation changes need the affected filters and full owned
support proof; shared-header changes expand through current include closures.

Front [enable/resource activation](FRONT_ENABLE_EXACT.md) is now accepted.
The grouped-score formatter and text enqueue have [private complete
candidates](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) awaiting canonical
integration. The boss-profile marker, Dialogue interpreter and full pause
owner remain separate reviewed frontiers.
