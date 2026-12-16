# Residual member and vector guard lifetimes

Nine pending origins are resolved. Five ordinary base special members
write only the original RTTI-backed vptr. Their complete maintained
canonical units are exact; the historical empty versus defaulted source
spelling is not recoverable from that emitted body. We classify the
observed language-mandated vptr operation as compiler support, consistent
with the memberwise lifetime policy. No extra authored behavior is inferred.

The two AnimationPoolOwner handle-search lambdas share a physical
26-byte capture constructor. The current compiler emits a different
register sequence, so that entry remains nonexact. The 50-byte text-job
capture constructor retains the actual JPrintf closure role and matches.
The Worker capture constructor is not classified: a standard-library
floating conversion lambda also uses that physical body.

The original PMR uint32 vector reserve calls its 240-byte reallocation
body, including normal guard cleanup and one EH unwind action. The
handler, FuncInfo and cleanup entry are independently identified;
the modern SDK emits 171 bytes instead, so reallocation is origin-only.
Its actual 53-byte _Simple_reallocation_guard destructor matches all
bytes with the independently reviewed PMR deallocation destination.
That guard alone gains a new canonical unit.

| Entry | Bytes | Origin | Role |
| --- | ---: | --- | --- |
| 0x0041FDF0 | 20 | compiler | Base vptr-only destruction of TaskInf |
| 0x00446BA0 | 20 | compiler | Base vptr-only destruction of SprtFuncBaseInf |
| 0x00532950 | 20 | compiler | Base vptr-only destruction of StoneBaseInf |
| 0x00538A30 | 20 | compiler | Base vptr-only destruction of IFile@Pbg |
| 0x00539040 | 23 | compiler | Base vptr-only construction of IFile@Pbg |
| 0x00447960 | 26 | compiler | Shared one-word value-capture initialization of two native handle-search lambda objects |
| 0x0046A5E0 | 50 | compiler | Original text-job capture construction (job pointer plus PMR string copy) |
| 0x00489CB0 | 240 | library | SDK reserve reallocation, allocation and uninitialized movement, replacement and normal/exception guard cleanup |
| 0x0048B9E0 | 53 | library | Actual vector reallocation guard; new exact unit |

Private evidence: .analysis/gptweb-origin-last70/lifetime-reviewed.json and
lifetime-replay.log. Seven existing selected units and the new guard
were verified; no other native input changed.
