# Effect allocator class-key recovery

The seven outstanding 156-byte DiagnosticAllocator effect instantiations
all call the same 31-byte compiler autoclassinit2 contribution before the
concrete constructor. The actual base vtable at 0x0056E1AC has a complete
object locator at 0x005A3758 whose type descriptor spells
`class SprtFuncBaseInf`. Its maintained semantic alias AnimationCallback
had instead been declared as a struct.

Changing that base to a public class (the original pointer member remains
at +4) causes the pinned C++17 /sdl compiler to generate autoclassinit2 for
every tested derived effect. No additional pointer field, manually called
clear helper, altered layout or replacement allocation algorithm is needed.
The C++20 controls emit the preclear but inline forward, producing 139
bytes; the actual C++17 forwarding profile retains the native call.

| Native head | Effect | Primary | EH code | EH table |
| --- | --- | ---: | ---: | ---: |
| 0x00460040 | EffectLineStoneInf | 156 | 52 | 44 |
| 0x00460870 | EffectLineStone2Inf | 156 | 52 | 44 |
| 0x00461530 | EffectPyramidInf | 156 | 52 | 44 |
| 0x00465CB0 | EffectShortLineEffectInf | 156 | 52 | 44 |
| 0x004662A0 | EffectShortLineEffect2Inf | 156 | 52 | 44 |
| 0x00466890 | EffectShortLineEffect3Inf | 156 | 52 | 44 |
| 0x00467100 | EffectStoneGaugeLineInf | 156 | 52 | 44 |

All seven private objects match their full native bodies with the actual
scalar allocation, previously anchored forwarding, actual effect constructor,
and folded preclear (the latter independently matches all 31 bytes with
its memset call). Each exception contribution contains the 18-byte sized
delete cleanup, five original alignment bytes, 29-byte handler, eight-byte
unwind entry and 36-byte FuncInfo. The exception state and allocation size
independently identify each original cleanup. All 1,092 primary bytes,
364 EH code bytes, 308 EH data bytes and all respective relocation fields
compare without difference.

Private evidence: .analysis/gptweb-next-exact/base-class/{verify.py,allocations.json}
and its receipt-verified C++17/C++20 objects. This supersedes the earlier
hypothesis that a new direct pointer field must exist in each derived
effect. A production class-key change also requires changing the forward
declaration in Animation.hpp; preserve consistent MSVC decorated signatures
and recheck its captured header consumers before admitting canonical credit.
The current checkpoint retains the existing maintained code and exact
ledger until that migration is validated.
