# MSVC erased-callable virtual methods

The original x86 image has 53 RTTI-backed `std::_Func_impl_no_alloc` vtables. Their six slots identify 185 previously pending standard-library functions, totaling 8,811 instruction bytes. The captured lambdas may contain game code, but these reviewed roots implement the standard library's type-erasure contract. The lambda bodies and forwarding callees are separate from the virtual methods.

The proof follows the original HIGHLOW-backed complete-object locator, its decorated type descriptor, and the two-entry class hierarchy ending in `std::_Func_base`. Each table has six relocated code pointers and at least one decoded constructor write of that vptr. The order agrees with the pinned x86 MSVC `functional` header and with the [independently reconstructed Card callable](CARD_TEXT_CALLBACK111_STRICT_EXACT.md).

| Slot | Header member | New physical roots | Native distinction |
| --- | --- | ---: | --- |
| 0 | `_Copy` | 52 | Passes the stored callable to a heap constructor or uses placement storage and a concrete copy constructor. |
| 1 | `_Move` | 44 | Uses placement storage and the callable's move path; completes the x86 noexcept frame. |
| 2 | `_Do_call` | 31 | Invokes the stored callable at +4 or +8, forwarding an argument where present; no game callback body is added to the virtual extent. |
| 3 | `_Target_type` | 52 | Returns the relocated type descriptor of the captured callable, not the enclosing `_Func_impl_no_alloc` type. |
| 4 | `_Delete_this` | 5 | Tests the low-byte deallocation flag and uses the concrete size; nontrivial variants first call destruction. |
| 5 | `_Get` | 1 | Passes the stored callable address to the addressof helper. |

Counts are by unique code entry, not table slots. Several nested lambda descriptors spell the enclosing call operator with type-name backreferences (`R0` versus `R1`); that difference does not change the vtable binding. The apparent extra `_Move` entry at `0x00414B50` is shared with non-STL game slots. It remains pending: a library use of a folded return body does not settle its disposition. Previously reviewed slots retain their existing classification.

## Boundaries and noexcept sharing

Every admitted body's bytes agree between the attested Ghidra listing and independent PE decoding. Entry traversal reaches all decoded instructions; every local branch stays in the body and lands at an instruction start. Calls and their fallthroughs are accounted for individually. The final return and following INT3 padding are separate; near-identical bodies have not been extended into one another. The audit records 273 direct call sites, five local branch sites and 140 original HIGHLOW operands. No jump-table targets or interior relocation-backed entries were found in these bodies.

All 44 admitted `_Move` bodies share `0x00567750`, the already reviewed 29-byte cookie-checking EH handler. This is genuine code folding with existing noexcept users, not 44 extra function entries. The handler calls `0x005429EE`, loads the full `FuncInfo` at `0x005A91B8` and jumps to `__CxxFrameHandler3`. The 36-byte metadata has flags 5 and zero unwind states, try blocks and IP map entries; it has no per-capture cleanup table. The copy, invoke, type, deletion and get bodies admitted here do not register this frame.

Private evidence is under `.analysis/origin-boundary/std-function/`: the attested `native.txt` and `native.log`, the PE/flow cross-check `review.py`, its `reviewed.json` bindings, and the sibling RTTI discovery probe. Exact replay scope is zero. No source, manifest or exact acceptance changes.
