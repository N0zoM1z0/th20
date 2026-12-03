# UCRT integer formatting and secure string output

Twenty-four previously pending entries match complete x86 contributions in Windows SDK 10.0.26100.0 `libucrt.lib(output.obj)`. They cover the secure `vsprintf_s` entry and its buffer checks, output parser state and width handling, integer formatting in octal/decimal/hexadecimal, and the `c`, `n`, `p`, `s` and `Z` dispatch leaves. The 32- and 64-bit integer-to-buffer helpers remain distinct even when they serve the same radix.

The public common entry at `0x0054A498` reaches the complete secure formatter at `0x005488AF`. The validation-base string formatter at `0x0054873B` is a separate contribution. The output kind and format-validation policy need not be uniquely recoverable from every helper: twenty bodies agree with multiple archive instantiations after checking their original relocations. These are recorded as library operation families, not distinct claims for every archive symbol.

Attested disassembly and the independent PE decode agree over all 3,875 body/comparison bytes. All 56 relocation roles resolve to independent imports, runtime anchors, complete archive provider bodies or initialized data. The output-processing wrappers whose destination only resembles a console or stream specialization were not promoted. This avoids treating an eleven-byte forwarding shape as an origin proof.

Private `.analysis/origin-boundary/ucrt-output/` retains the archive, relocation and boundary reports and attested listings. The [existing floating-point output review](CRT_FLOAT_OUTPUT_OWNER_ORIGIN_REVIEW.md) covers a different part of the graph. Exact replay scope is zero.
