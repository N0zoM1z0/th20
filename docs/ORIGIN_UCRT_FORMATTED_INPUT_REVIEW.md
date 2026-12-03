# UCRT formatted input and conversion origins

Seventy-six previously pending entries match whole x86 contributions in Windows SDK 10.0.26100.0 `libucrt.lib(input.obj)`. The reviewed code covers the wide string scanf entry, format and scanset parsing, buffer adapters, integer conversion, and decimal/hexadecimal floating-point conversion. It is library code, not game logic.

`__stdio_common_vswscanf` at `0x0054FC13` passes the options and wide buffer to the 153-byte common entry at `0x0054A5FD`. The common entry rejects missing buffer and format pointers, measures at most the supplied element count, sets up the locale and processor, then calls the parser. Those native calls bind the wide string path; an identically shaped narrow or stream specialization is not evidence that it was the caller's selected instantiation.

Three parts of the native graph show where the ownership boundaries matter:

- `0x0054F1D1` dispatches parser state and tail-jumps to the complete literal and whitespace handlers. `0x0054F2E5` has a separate tail jump to the scanset parser. None of the destination bodies is annexed to the caller.
- `0x0054A88D` is the complete 2,824-byte floating-point parser. Infinity and NaN recognition have separate callees; the original readonly spelling literals agree with their whole COFF data contributions. The 7,423-byte decimal conversion at `0x0054CBF0` is a distinct later phase, not a continuation of the parser.
- Three contributions own one original trailing INT3 each: `as_double`, `as_float`, and wide character output conversion. In each, the nearby `_invoke_watson` path does not flow into the next function. The body/compare sizes remain distinct.

All 19,979 primary code bytes decode to the same instruction heads and bytes as the attested Ghidra listings. The archive comparison covers 19,982 bytes including the three INT3s. All 305 relocation fields have independent bindings: reviewed runtime symbols and data, whole initialized COFF data, or complete separately identified provider bodies. Accepted DIR32 sites correspond to original PE HIGHLOW entries. Eighteen physical bodies admit multiple archive aliases after binding; these retain a family or operation name instead of choosing one specialization. Short identities and unbound lookalikes were not used to infer library origin.

Private evidence: `.analysis/origin-boundary/ucrt-input/` (`archive-proof.json`, `reviewed.json`, `native.txt`, `native.log`), using the sibling archive and boundary probes. The installed archive's SHA-256 is `1100af192005ac3a0991b35e5919fde9b9a9c3bc794530fa67894efb339c78de`. No source, object, match or target state changed. Exact replay scope is zero.
