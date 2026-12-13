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

## Maintained class key and canonical closure

The maintained AnimationCallback definition and its Animation.hpp forward
declaration now both use class. The existing virtual layout is unchanged.
The actual C++17 allocator instantiations are registered in their dedicated
providers, including a new EffectPyramidAllocation.cpp; the Pyramid caller
uses the matching extern template. All seven complete primary bodies and
their associated EH contributions were rechecked on the maintained objects.

All 71 objects containing the complete callback definition (182 canonical
units) passed fresh strict replay, including the 39,470-byte Animation VM,
the callback release/registration methods and the other existing derived
effects. The independent native callback verifier also passes.

Changing the forward declaration makes a further 373 objects (1,458 units)
depend on an updated header receipt. Those objects have not been cold
replayed at this checkpoint. They are not counted among the 182 passes;
no receipt is rewritten or silently refreshed. The seven newly admitted
units themselves have current build receipts and full strict comparisons.
The remaining scoped validation can resume from the private affected
object list and completion log.

Evidence: .analysis/gptweb-next-exact/base-class/{verify.py,allocations.json,
verify-maintained.py,maintained-allocations.json,affected.json,replay.py,
replay.log,remaining-forward-consumers.json}. The earlier private C++17
and C++20 controls remain under build/gptweb-next-exact/base-class.
This supersedes the hypothesis that each effect requires an additional
direct pointer field.
