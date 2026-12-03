# UCRT time, directory and integer conversions

Eighteen original bodies match complete contributions from the pinned x86 `libucrt.lib`. Nine belong to the time and directory-conversion paths: `_time64`, leap-year and year computation, two time-zone name copy paths and three narrow current-directory buffer helpers. The conversion at `0x00552660` uses the no-resizing buffer policy; its allocation and nulling helpers are separate bodies.

The other nine come from `strtox.obj` and `xtoa.obj`. The three integer parsers distinguish narrow input and wide input, and the wide parser at `0x00550ABE` accumulates a 64-bit result instead of a 32-bit result. The corresponding `strtol`, `wcstol` and `wcstoull` forwarders bind to those exact targets. The reverse direction includes the wide radix conversion and its secure buffer check, called by `_itow_s`.

Attested listings and independent PE decoding cover 5,007 primary bytes and two alignment INT3s. All 69 relocation roles bind to original imports, reviewed symbols or complete independent archive providers. Related routines with unresolved time-zone globals or indistinguishable forwarding targets remain pending. Per-entry comparisons and boundaries are retained privately under `.analysis/origin-boundary/ucrt-files-time/` and `.analysis/origin-boundary/ucrt-number-conversion/`. Exact replay scope is zero.
