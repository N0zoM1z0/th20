# Remaining CRT/STL archive contributions

The locked x86 target has 44 further complete library bodies matching the installed
MSVC 14.44 and UCRT 10.0.26100 archive contributions. The comparison uses full
function/section partitions, all ordinary bytes, PE HIGHLOW census and local
section destinations. Import relocations were checked against the original IAT
and repeated symbol references retain consistent destinations. Unresolved global
bindings are not promoted to canonical exact acceptance.

| Address | Body bytes | Archive member | Library identity | Relocations |
| --- | ---: | --- | --- | ---: |
| 0x005406CC | 19 | atomic_wait.obj | `_Acquire_wait_functions` | 2 |
| 0x00540753 | 147 | atomic_wait.obj | `?_Init_wait_functions@?A0x92702888@@YA?AW4__std_atomic_api_level@@W42@@Z` | 13 |
| 0x00540842 | 96 | atomic_wait.obj | `___std_atomic_notify_all_indirect@4` | 4 |
| 0x00540A7C | 17 | mutex.obj | `__Mtx_lock` | 1 |
| 0x00540FDF | 37 | syserror.obj | `?_Syserror_map@std@@YAPBDH@Z` | 3 |
| 0x00541004 | 34 | syserror.obj | `?_Winerror_map@std@@YAHH@Z` | 2 |
| 0x00541550 | 18 | memory_resource.obj | `pmr_default_resource_get` | 2 |
| 0x00541562 | 25 | memory_resource.obj | `pmr_default_resource_set` | 2 |
| 0x0054187D | 69 | xtime.obj | `__Query_perf_frequency` | 3 |
| 0x005427DD | 50 | utility.obj | `___scrt_acquire_startup_lock` | 2 |
| 0x0054280F | 57 | utility.obj | `___scrt_initialize_crt` | 5 |
| 0x005428CF | 151 | utility.obj | `___scrt_is_nonwritable_in_current_image` | 8 |
| 0x00542966 | 29 | utility.obj | `___scrt_release_startup_lock` | 2 |
| 0x00542983 | 40 | utility.obj | `___scrt_uninitialize_crt` | 3 |
| 0x005429AB | 46 | utility.obj | `__onexit` | 4 |
| 0x0054303B | 14 | delete_array_size.obj | `??_V@YAXPAXI@Z` | 1 |
| 0x005436AF | 18 | delete_scalar_size_align.obj | `aligned_sized_delete_wrapper` | 1 |
| 0x00543A39 | 277 | utility_desktop.obj | `___scrt_fastfail` | 8 |
| 0x00543D88 | 44 | initsect.obj | `__RTC_Initialize` | 3 |
| 0x00544AE9 | 654 | wcsstr.obj | `_wcsstr` | 2 |
| 0x005519FE | 1124 | initctype.obj | `___acrt_locale_initialize_ctype` | 30 |
| 0x00552E3F | 317 | argv_parsing.obj | `??$common_configure_argv@D@@YAHW4_crt_argv_mode@@@Z` | 21 |
| 0x005531CE | 85 | environment_initialization.obj | `??$common_initialize_environment_nolock@_W@@YAHXZ` | 8 |
| 0x0055345A | 129 | environment_initialization.obj | `??$initialize_environment_by_cloning_nolock@_W@@YAHXZ` | 7 |
| 0x005534DB | 27 | environment_initialization.obj | `uninitialize_environment_narrow` | 2 |
| 0x005534F6 | 27 | environment_initialization.obj | `uninitialize_environment_wide` | 2 |
| 0x005559A6 | 88 | argv_winmain.obj | `__get_narrow_winmain_command_line` | 4 |
| 0x00555C78 | 254 | wsetlocale.obj | `??R<lambda_b57350f2640456a0859d250846f69caf>@@QBE@XZ` | 15 |
| 0x0055602E | 98 | wsetlocale.obj | `__configthreadlocale` | 4 |
| 0x00559818 | 21 | printf_count_output.obj | `__get_printf_count_output` | 2 |
| 0x0055B8F0 | 20 | sqrt_impl.obj | `__CIsqrt` | 1 |
| 0x0055B904 | 157 | sqrt_impl.obj | `__sqrt_common` | 11 |
| 0x0055BE56 | 44 | timeset.obj | `timezone_state_get_55be56` | 3 |
| 0x0055BE82 | 44 | timeset.obj | `timezone_state_get_55be82` | 3 |
| 0x0055BEAE | 44 | timeset.obj | `timezone_state_get_55beae` | 3 |
| 0x0055BF14 | 331 | gmtime.obj | `??$common_gmtime_s@_J@@YAHQAUtm@@QB_J@Z` | 12 |
| 0x0055C4C9 | 119 | tzset.obj | `?get_tz_environment_variable@@YAPA_WAAY0BAA@_W@Z` | 6 |
| 0x0055C974 | 117 | tzset.obj | `?tzset_nolock@@YAXXZ` | 9 |
| 0x0055F524 | 26 | setenv.obj | `??$ensure_current_environment_is_not_initial_environment_nolock@_W@@YAXXZ` | 4 |
| 0x0055F53E | 88 | setenv.obj | `??$find_in_environment_nolock@_W@@YAHQB_WI@Z` | 2 |
| 0x00561CC8 | 496 | getqloc_downlevel.obj | `___acrt_get_qualified_locale_downlevel` | 24 |
| 0x00564257 | 132 | getenv.obj | `??$common_getenv_nolock@_W@@YAPA_WQB_W@Z` | 2 |
| 0x005654B0 | 1084 | qsort.obj | `_qsort` | 5 |
| 0x005659E0 | 397 | wcsnicol.obj | `__wcsnicoll` | 14 |

The reviewed scope totals 7,111 primary bytes and 265 relocation fields. Every interval decodes completely and is disjoint from neighboring candidate intervals. The atomic-wait acquisition, environment teardown and RTC variants have their native caller witnesses in the attested xref export. The three time-zone accessors have identical nonrelocated bodies; their family is certain but individual names are left descriptive. The sized-array delete adapter is identified by its existing typed array-destructor callers and its array-delete destination.

Private evidence: .analysis/gptweb-origin-sweep/{scan.py,archive.json,crt-reviewed.json,crt-xrefs.txt}. The six short archive hits below the runtime-library region were not used: common accessor shapes can also be emitted by game code. No production source or match-unit input changes.
