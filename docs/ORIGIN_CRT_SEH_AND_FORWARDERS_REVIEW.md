# CRT forwarding, array lifetime and guarded-call contributions

38 pending native entries are accounted for by 19 complete short archive
functions and ten complete exception-aware code sections. The latter include
nine separately inventoried cleanup entries; the same section is not counted
twice. Total primary inventory coverage is 1,137 bytes.

The entry at 0x005435E0 is the PE entry point. Its linked common-main body
calls wWinMain; the startup, UCRT query and debugger-hook wrappers are
consistent with the previously reviewed archive startup graph. The vectorized
find forwarders and array allocation wrapper have typed incoming or resolved
outgoing references. The five time-zone accessors are identified by the
actual relocation roles in both reviewed tzset implementations. The short
localtime, gmtime, environment and realloc wrappers preserve their native
destinations; the locale flag setter matches the installed archive member.

The array construction/destruction and unwind sections retain native local
cleanup/filter code, original inter-entry bytes and SEH metadata. The
guarded locale/time/environment bodies have matching complete section extents
and exception tables, with separate cleanup entries checked as decoded native
intervals. No source or canonical exact unit is changed.

| Address | Primary bytes | Archive member | Whole section root / bytes | Identity |
| --- | ---: | --- | --- | --- |
| 0x005417B0 | 9 | vector_algorithms.obj | 0x005417B0 / 9 | `___std_find_trivial_1@12` |
| 0x005417C0 | 9 | vector_algorithms.obj | 0x005417C0 / 9 | `___std_find_trivial_2@12` |
| 0x00542A01 | 9 | new_array.obj | 0x00542A01 / 9 | `??_U@YAPAXI@Z` |
| 0x00542EAF | 90 | ehvecctr.obj | 0x00542EAF / 116 | `??_L@YGXPAXIIP6EX0@Z1@Z` |
| 0x00542F0F | 20 | ehvecctr.obj | 0x00542EAF / 116 | `cleanup within preceding archive contribution` |
| 0x00542F23 | 108 | ehvecdtr.obj | 0x00542F23 / 136 | `??_M@YGXPAXIIP6EX0@Z@Z` |
| 0x00542F9B | 16 | ehvecdtr.obj | 0x00542F23 / 136 | `cleanup within preceding archive contribution` |
| 0x00542FAB | 115 | ehvecdtr.obj | 0x00542FAB / 144 | `?__ArrayUnwind@@YGXPAXIIP6EX0@Z@Z` |
| 0x005435E0 | 10 | exe_wwinmain.obj | 0x005435E0 / 10 | `_wWinMainCRTStartup` |
| 0x00543A2D | 12 | ucrt_detection.obj | 0x00543A2D / 12 | `___scrt_is_ucrt_dll_in_use` |
| 0x00543C2A | 11 | utility_desktop.obj | 0x00543C2A / 11 | `__crt_debugger_hook` |
| 0x0055139C | 11 | localtime.obj | 0x0055139C / 11 | `__localtime64_s` |
| 0x00551F19 | 76 | setlocale.obj | 0x00551F19 / 91 | `??$?RV<lambda_f5952838e36297a1e2e9d6c748429792>@@AAV<lambda_2116bde18c9e5f34230805ea4a4660ed>@@V<lambda_3c7107de1cc98bf330a3031f42c322a3>@@@?$__crt_seh_guarded_call@PAD@@QAEPAD$$QAV<lambda_f5952838e36297a1e2e9d6c748429792>@@AAV<lambda_2116bde18c9e5f34230805ea4a4660ed>@@$$QAV<lambda_3c7107de1cc98bf330a3031f42c322a3>@@@Z` |
| 0x00551F68 | 12 | setlocale.obj | 0x00551F19 / 91 | `cleanup within preceding archive contribution` |
| 0x00552530 | 11 | realloc.obj | 0x00552530 / 11 | `_realloc` |
| 0x0055313D | 11 | argv_parsing.obj | 0x0055313D / 11 | `__configure_narrow_argv` |
| 0x00555A94 | 65 | wsetlocale.obj | 0x00555A94 / 77 | `??$?RV<lambda_4fdada1b837b2abbf20876fac97688ad>@@AAV<lambda_b57350f2640456a0859d250846f69caf>@@V<lambda_eed5e4f92b5b7d55fa22c48c484aaa54>@@@?$__crt_seh_guarded_call@X@@QAEX$$QAV<lambda_4fdada1b837b2abbf20876fac97688ad>@@AAV<lambda_b57350f2640456a0859d250846f69caf>@@$$QAV<lambda_eed5e4f92b5b7d55fa22c48c484aaa54>@@@Z` |
| 0x00555AD5 | 12 | wsetlocale.obj | 0x00555A94 / 77 | `cleanup within preceding archive contribution` |
| 0x00555AE1 | 54 | wsetlocale.obj | 0x00555AE1 / 69 | `??$?RV<lambda_ac03c5d59bd18b09cb88b28331f6bfed>@@AAV<lambda_2a444430fde8c29194d880d93eed5e8f>@@AAV<lambda_02db5278e8aef8b5e4976579d73f5304>@@@?$__crt_seh_guarded_call@X@@QAEX$$QAV<lambda_ac03c5d59bd18b09cb88b28331f6bfed>@@AAV<lambda_2a444430fde8c29194d880d93eed5e8f>@@AAV<lambda_02db5278e8aef8b5e4976579d73f5304>@@@Z` |
| 0x00555B17 | 15 | wsetlocale.obj | 0x00555AE1 / 69 | `cleanup within preceding archive contribution` |
| 0x00555B26 | 98 | wsetlocale.obj | 0x00555B26 / 110 | `??$?RV<lambda_e5124f882df8998aaf41531e079ba474>@@AAV<lambda_3e16ef9562a7dcce91392c22ab16ea36>@@V<lambda_e25ca0880e6ef98be67edffd8c599615>@@@?$__crt_seh_guarded_call@X@@QAEX$$QAV<lambda_e5124f882df8998aaf41531e079ba474>@@AAV<lambda_3e16ef9562a7dcce91392c22ab16ea36>@@$$QAV<lambda_e25ca0880e6ef98be67edffd8c599615>@@@Z` |
| 0x00555B88 | 12 | wsetlocale.obj | 0x00555B26 / 110 | `cleanup within preceding archive contribution` |
| 0x00555E4F | 11 | wsetlocale.obj | 0x00555E4F / 11 | `___acrt_set_locale_changed` |
| 0x0055BE38 | 6 | timeset.obj | 0x0055BE38 / 6 | `___daylight` |
| 0x0055BE3E | 6 | timeset.obj | 0x0055BE3E / 6 | `___dstbias` |
| 0x0055BE44 | 6 | timeset.obj | 0x0055BE44 / 6 | `___timezone` |
| 0x0055BE4A | 6 | timeset.obj | 0x0055BE4A / 6 | `___tzname` |
| 0x0055BE50 | 6 | timeset.obj | 0x0055BE50 / 6 | `___wide_tzname` |
| 0x0055C118 | 11 | gmtime.obj | 0x0055C118 / 11 | `__gmtime64_s` |
| 0x0055CA2B | 84 | tzset.obj | 0x0055CA2B / 93 | `___tzset` |
| 0x0055CA7F | 9 | tzset.obj | 0x0055CA2B / 93 | `cleanup within preceding archive contribution` |
| 0x0055CA88 | 72 | tzset.obj | 0x0055CA88 / 84 | `__isindst` |
| 0x0055CAD3 | 9 | tzset.obj | 0x0055CA88 / 84 | `cleanup within preceding archive contribution` |
| 0x0055E7AE | 11 | argv_wildcards.obj | 0x0055E7AE / 11 | `___acrt_expand_narrow_argv_wildcards` |
| 0x0055F596 | 11 | setenv.obj | 0x0055F596 / 11 | `___dcrt_set_variable_in_wide_environment_nolock` |
| 0x005642DB | 83 | getenv.obj | 0x005642DB / 95 | `??$common_getenv_s@_W@@YAHQAIQA_WIQB_W@Z` |
| 0x00564331 | 9 | getenv.obj | 0x005642DB / 95 | `cleanup within preceding archive contribution` |
| 0x005643E8 | 11 | getenv.obj | 0x005643E8 / 11 | `__wgetenv_s` |

Private evidence: .analysis/gptweb-origin-next/crt_final_review.py,
crt-final-reviewed.json and archive-short.json. The unresolved overlapping
floating-to-integer inventory and other unproven CRT entries remain pending.
