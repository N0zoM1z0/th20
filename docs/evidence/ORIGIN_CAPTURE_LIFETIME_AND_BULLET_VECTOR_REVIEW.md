# Native capture lifetimes and BulletCommand vector dependencies

Ten remaining physical entries are reviewed. Original erased callable
constructors install RTTI-backed vptrs for the glyph, Card, Ending and
Msg lambdas. Their five native copy/move helpers only copy captured
members and invoke the corresponding string/function member lifetime.
They are compiler contributions, not new game algorithms. The actual
lambda type is established by the original complete object locator; the
precise historical closure declaration and modern aggregate-copy
encoding remain inferred. No canonical exact claim is made for these five.

The already reviewed unequal-allocator BulletCommand vector move
calls its native _Move_unchecked and _Copy_memmove helpers. Their
whole native control flow uses a 44-byte element stride, an eleven-DWORD
copy and the original _Copy_memmove_tail. Current SDK provider code
sizes differ; this is library origin review only. The string_view
range helper is rooted in _Check_offset and its actual diagnostic
literal, ending at the native nonreturning exception call.

The actual TextJobTask implicit move constructor matches 53 bytes,
and the game graze-reward lambda predicate matches all 41 bytes.
Only the latter is authored credit. Both receive canonical units.

| Address | Bytes | Origin | Role |
| --- | ---: | --- | --- |
| 0x00413D80 | 145 | compiler | native glyph lambda move; geometry and region copies, function move at +0x30 |
| 0x00413E20 | 145 | compiler | native glyph lambda copy; geometry and region copies, function copy at +0x30 |
| 0x00486B30 | 64 | compiler | native Card lambda copy; pointer, PMR string and trailing captured word |
| 0x0049EA80 | 88 | compiler | native Ending/Msg lambda move; pointer, PMR string and three trailing captured words |
| 0x0049EAE0 | 88 | compiler | native Ending/Msg lambda copy; pointer, PMR string and three trailing captured words |
| 0x00489C10 | 100 | library | std::_Move_unchecked for the 44-byte BulletCommand: constant-evaluation branch, memmove fallback, eleven-DWORD element loop |
| 0x00489830 | 113 | library | std::_Copy_memmove for BulletCommand: unwrap endpoints, compute 44-byte count and byte distance, forward to actual _Copy_memmove_tail |
| 0x0046EF70 | 13 | library | fatal string_view range error, native invalid-position literal |
| 0x0046A5A0 | 53 | compiler | th20::TextJobTask::TextJobTask(move); complete strict unit |
| 0x0048BE50 | 41 | authored | EnemyCtrlInf::graze_reward_active::predicate; complete strict unit |

Private evidence: .analysis/gptweb-origin-99-next/captures/{review.py,
origin-only.json,exact.json,replay.log}. Source and header inputs unchanged.
The selected canonical units are replayed from their actual providers;
all unrelated objects are left untouched.
