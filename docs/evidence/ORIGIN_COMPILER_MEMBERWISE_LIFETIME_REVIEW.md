# Compiler memberwise lifetime contributions

Eight pending native contributions are mechanically generated special-member
bodies. Their real class declarations already produce the entire native
code through implicit/defaulted C++ operations; there is no additional
game algorithm, diagnostic, branch, or explicit resource-management body.
The original source declaration spelling (implicit, explicitly defaulted,
or an equivalent empty destructor) remains inferred. The decision is to
attribute the observed mechanical member operation to compiler support,
not to claim the precise historical spelling. Pure vptr-only empty
destructors and ambiguous default-member initialization remain pending.

| Address | Bytes | Actual emitted operation |
| --- | ---: | --- |
| 0x0048B400 | 248 | Defaulted EtamaArgInf copy: memberwise scalar transfers and one actual PMR vector copy at +4 |
| 0x0048BB00 | 241 | Defaulted EtamaArgInf move assignment: memberwise scalar transfers and one actual PMR vector move at +4 |
| 0x0047C450 | 23 | Defaulted EtamaArgInf destruction: only the nontrivial PMR vector member at +4 |
| 0x0047C470 | 26 | Defaulted Bullet destruction: only the shared_ptr member at +0x98 |
| 0x004D8DA0 | 40 | Defaulted Graphics destruction: two Worker member destructors in reverse declaration order |
| 0x004492F0 | 20 | Implicit PooledAnimation destruction: only its actual Animation member |
| 0x004491E0 | 78 | Defaulted fixed array destruction: original vector EH destructor iterator, count 65536, stride 0x600, actual PooledAnimation destructor; flag-5 empty FuncInfo and five original INT3 tail bytes |
| 0x0041F5F0 | 23 | Defaulted DiagnosticAllocator destruction: only its DebugMemoryResource member |

EtamaArgInf copies its actual scalar/short/byte fields and delegates only
the nontrivial vector operation to the already reviewed SDK provider.
The complete 248/241-byte bodies are emitted by the defaulted copy/move
operations on the actual game record. Destructors contain only the
language-mandated member lifetime operations. AnimationPool destroys the
actual fixed array through the native compiler iterator; its original
29-byte handler and 36-byte empty FuncInfo retain their previously
established roles.

Eight strict comparisons pass; four stale providers were refreshed,
and unchanged current receipts were reused for the other units. The
source, canonical graph and authored-credit ledger remain unchanged.
Private evidence: .analysis/gptweb-origin-final2/member-lifetimes.log.
