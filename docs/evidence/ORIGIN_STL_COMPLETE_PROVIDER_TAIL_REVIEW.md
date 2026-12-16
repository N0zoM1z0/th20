# Complete SDK provider tails and rooted dependencies

A further 91 pending entries are identified as MSVC SDK library bodies using
historical pinned-compiler objects with matching receipts. Their 6,545 primary
bytes belong to complete contributions totaling 6,857 compared bytes. This
pass admits the original compiler-emitted alignment and table tails rather
than cutting the provider at the provisional primary extent.

Four complete switch contributions include the pointer table, compressed
selector map where applicable, and original alignment:

| Entry | Operation | Primary bytes | Complete bytes | Pointer slots | Selector bytes |
| --- | --- | ---: | ---: | ---: | ---: |
| 0x004EC6C0 | Integral format prefix | 201 | 283 | 6 | 55 |
| 0x004EC7E0 | Wide integral format prefix | 206 | 287 | 6 | 55 |
| 0x004FBA80 | UTF decoding | 715 | 757 | 5 | 21 |
| 0x004FF0D0 | Format argument retrieval | 575 | 632 | 14 | 0 |

Original bounds checks establish selector extents. Every table slot targets
a decoded instruction in its owning body; selector values are within range.
All table relocations and complete associated EH code and metadata are
compared. Ordinary bytes, HIGHLOW relocation census, and typed reference
roles are checked against the locked target. Unique body fingerprints are
checked against the entire candidate inventory, not only pending rows.

Reference-driven decisions are rooted in existing canonical callers, the
previously reviewed CRT/SDK bodies, or the independently identified whole
provider fingerprints from this batch. Nine proposed decisions remain pending
because their full contributions or originating caller chains are ambiguous.
Known game/library folded accessors are not resolved by short byte matches.

Per-entry evidence records the provider, actual SDK symbol, primary extent,
complete extent, relocation census, and incoming reference witness. Private
audit: .analysis/gptweb-origin-sweep/{scan_extended.py,object-extended.json,
demangle-extended.txt,select_sdk2.py,audit_sdk2.py,sdk2-supported.json}.
No source, exact-credit ledger, or canonical match-unit changes are made.
