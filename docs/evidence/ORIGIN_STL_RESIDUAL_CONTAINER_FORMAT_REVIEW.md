# Residual SDK container, math and format origins

Sixteen additional native entries (659 primary bytes) have concrete SDK
origin evidence. Four agree with the complete receipt-verified provider
body and original reference roles; seven have a whole native operation
and a typed caller but differ from the current emitted contribution.
The other five are the allocator_traits max_size fallback, with original
stride and vector capacity parent verified against the installed xmemory
formula. These are origin decisions, not new canonical exact units.

| Address | Native bytes | Provider bytes | Evidence |
| --- | ---: | ---: | --- |
| 0x0040E830 | 11 | 11 | filesystem attribute bitwise intersection |
| 0x00414B60 | 13 | 13 | PMR iterator orphan-range no-op in the native nondebug vector profile |
| 0x004FE870 | 37 | 37 | double absolute-value header overload calling the CRT fabs |
| 0x004FE8A0 | 37 | 37 | long-double absolute-value header overload calling the shared double wrapper |
| 0x004EF4D0 | 66 | 77 | format widen-and-copy loop: increment source/output, dereference output, assign byte, return iterator |
| 0x004F6FA0 | 24 | 54 | custom-handle visitor fatal unreachable path: five zero arguments to invoke_watson |
| 0x004A9D70 | 13 | 16 | vector range-error helper: original invalid vector subscript string and nonreturning _Xout_of_range |
| 0x00467080 | 95 | 83 | eight-byte record backward move with constant-evaluation check and memmove fast path |
| 0x0048A990 | 107 | 104 | EnemyID array any_of: range verification, unwrap, four-byte stride, actual predicate, short-circuit boolean |
| 0x0053F1B0 | 156 | 114 | PMR vector pop_back of 56-byte interpolation records; orphan range, destroy last, decrement end pointer |
| 0x004AE9D0 | 17 | 5 | allocator_traits destroy of a trivial record, forwards the object to the folded no-op destroy helper |
| 0x00428FF0 | 13 | not compared | allocator_traits max_size fallback for stride 16: unsigned _Max_limit / sizeof(value_type), consumed by original vector max_size |
| 0x0049C110 | 13 | not compared | allocator_traits max_size fallback for stride 4: unsigned _Max_limit / sizeof(value_type), consumed by original vector max_size |
| 0x0049C120 | 19 | not compared | allocator_traits max_size fallback for stride 20: unsigned _Max_limit / sizeof(value_type), consumed by original vector max_size |
| 0x0049C140 | 19 | not compared | allocator_traits max_size fallback for stride 388: unsigned _Max_limit / sizeof(value_type), consumed by original vector max_size |
| 0x0053F050 | 19 | not compared | allocator_traits max_size fallback for stride 56: unsigned _Max_limit / sizeof(value_type), consumed by original vector max_size |

The strict floating-point profile emits the actual double/long-double
absolute-value overloads. The other standard-library contributors retain
original callback and allocator semantics despite modern SDK differences.
The fatal range/format visitors end at the original nonreturning call;
we do not extend those native primary extents to include the modern dead
continuations. The ECL pop_back retains the original EH registration and
the actual 56-byte record stride; its modern 114-byte contribution is
not accepted as exact.

Private audit: .analysis/gptweb-origin-99/sdk_residual.py and sdk-residual.json.
No production source, canonical relocation binding or acceptance input changed.
Replay scope: zero.
