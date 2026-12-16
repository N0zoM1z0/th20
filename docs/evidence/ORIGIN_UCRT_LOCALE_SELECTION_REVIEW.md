# UCRT locale selection and qualification

Forty-five native entries match whole x86 contributions from Windows SDK 10.0.26100.0 `libucrt.lib`. The bodies cover the locale getters and `setlocale` entry, wide locale-name conversion and caching, BCP 47 parsing, and the modern and downlevel locale qualification helpers. Neither address proximity nor Ghidra's library labels were used as origin evidence.

| Archive member | Reviewed entries | Native role |
| --- | ---: | --- |
| `initctype.obj` | 3 | Thread-aware code page, locale name and maximum multibyte-width getters |
| `setlocale.obj` | 2 | Narrow public entry and the wide-locale call bridge |
| `wsetlocale.obj` | 19 | Wide entry, locale conversion and cache, BCP 47 component parsing |
| `get_qualified_locale.obj` | 9 | Locale-name lookup, Ex enumeration callbacks and code page selection |
| `getqloc_downlevel.obj` | 12 | LCID lookup, legacy enumeration callbacks and hexadecimal LCID decoding |

The three getters share the required PTD lookup and locale refresh but read different fields. The cache constructor, destructor and two commit paths preserve distinct wide-string operations instead of folding all publication into the locale owner. The component parser recognizes language, script, region and code page with separate predicates. Its findings belong to the UCRT representation, not the game's own locale selection.

The modern enumeration uses the reviewed Ex API wrappers and locale-name buffers. The legacy path passes the original callback to the older enumeration API and parses a NUL-terminated UTF-16 hexadecimal LCID at `0x00561A92`. `GetPrimaryLen`, `ProcessCodePage`, `TestDefaultCountry` and `TranslateName` are separate bodies in the two member files; a common short name does not identify one linked body or one ABI. Where an internal call uses such a name, its full destination contribution is checked against the object supplying that definition.

Attested Ghidra and independent PE decoding agree on all 7,093 body bytes and every local branch. The archive check covers 7,109 bytes including 16 terminal INT3s, all following separately bound `_invoke_watson` transfers. The 217 relocations bind to original PE imports, independently matched provider bodies, known runtime anchors or complete initialized data. The locale category record array and unresolved runtime-global bindings were not accepted on shape alone; the high-level owners that still depend on those bindings remain pending here.

Private `.analysis/origin-boundary/ucrt-locale/` retains the selected archive proof, full listings and per-entry boundary decisions. Existing [locale refresh](CRT_LOCALE_REFRESH_CONVERSION_ORIGIN_REVIEW.md) and [downlevel LCID/name tables](CRT_DOWNLEVEL_LOCALE_TABLE_ORIGIN_REVIEW.md) remain separate. Only classification, evidence and progress changed; exact replay scope is zero.
