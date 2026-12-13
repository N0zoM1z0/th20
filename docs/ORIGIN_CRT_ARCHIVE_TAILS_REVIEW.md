# Remaining CRT archive contributions with owned tails

28 native library bodies match complete installed MSVC/UCRT archive contributions,
covering 9,957 primary bytes and 10,181 compared bytes.
The comparison includes original alignment, five switch contributions and their
bounded selector maps. Original indexed branches establish 8, 10, 10, 3 and 5
pointer slots; the two compressed selector maps contain 10 and 11 bytes.
All table entries reach decoded instructions in the respective native body.
Associated EH/SEH sections retain their ordinary bytes and relocation census.
The three throw wrappers are distinguished by the original catchable type
descriptors: bad_function_call, invalid_argument and runtime_error.
The two direct-notify and output-state variants have a confirmed library
family but their particular overloads are left descriptive.

| Address | Primary / complete bytes | Archive member | SDK symbol |
| --- | ---: | --- | --- |
| 0x005407E6 | 87 / 92 | atomic_wait.obj | `___std_atomic_notify_all_direct@4` |
| 0x005408A2 | 112 / 117 | atomic_wait.obj | `___std_atomic_wait_direct@16` |
| 0x00540917 | 243 / 248 | atomic_wait.obj | `___std_atomic_wait_indirect@24` |
| 0x00540BDB | 191 / 196 | xnotify.obj | `__Cnd_do_broadcast_at_thread_exit` |
| 0x00540CEF | 52 / 53 | thread0.obj | `?_Throw_Cpp_error@std@@YAXH@Z` |
| 0x00540E98 | 28 / 29 | xthrow.obj | `?_Xbad_function_call@std@@YAXXZ` |
| 0x00540EB5 | 31 / 32 | xthrow.obj | `?_Xinvalid_argument@std@@YAXPBD@Z` |
| 0x00540F15 | 31 / 32 | xthrow.obj | `?_Xruntime_error@std@@YAXPBD@Z` |
| 0x00542848 | 134 / 135 | utility.obj | `___scrt_initialize_onexit_tables` |
| 0x00543461 | 382 / 383 | exe_wwinmain.obj | `?__scrt_common_main_seh@@YAHXZ` |
| 0x0054964D | 710 / 744 | output.obj | `?process@?$output_processor@DV?$string_output_adapter@D@__crt_stdio_output@@V?$format_validation_base@DV?$string_output_adapter@D@__crt_stdio_output@@@2@@__crt_stdio_output@@QAEHXZ` |
| 0x00549A8E | 1082 / 1087 | output.obj | `?state_case_type@?$output_processor@DV?$string_output_adapter@D@__crt_stdio_output@@V?$format_validation_base@DV?$string_output_adapter@D@__crt_stdio_output@@@2@@__crt_stdio_output@@AAE_NXZ` |
| 0x0054B605 | 285 / 328 | atof.obj | `??$parse_floating_point_write_result@M@__crt_strtox@@YA?AW4SLD_STATUS@@W4floating_point_parse_result@0@ABUfloating_point_string@0@QAM@Z` |
| 0x0054B74D | 249 / 292 | atof.obj | `??$parse_floating_point_write_result@N@__crt_strtox@@YA?AW4SLD_STATUS@@W4floating_point_parse_result@0@ABUfloating_point_string@0@QAN@Z` |
| 0x0054EF86 | 55 / 78 | input.obj | `?length@?$format_string_parser@_W@__crt_stdio_input@@QBEIXZ` |
| 0x0054F9FB | 49 / 83 | input.obj | `?to_integer_length@__crt_stdio_input@@YAIW4length_modifier@1@@Z` |
| 0x0055110B | 656 / 657 | localtime.obj | `??$common_localtime_s@_J@@YAHQAUtm@@QB_J@Z` |
| 0x00551F74 | 350 / 351 | setlocale.obj | `??R<lambda_2116bde18c9e5f34230805ea4a4660ed>@@QBEPADXZ` |
| 0x00553516 | 76 / 81 | environment_initialization.obj | `___dcrt_uninitialize_environments_nolock` |
| 0x00556559 | 412 / 413 | wsetlocale.obj | `__wsetlocale_get_all` |
| 0x005566F6 | 751 / 752 | wsetlocale.obj | `__wsetlocale_nolock` |
| 0x005569E6 | 944 / 945 | wsetlocale.obj | `__wsetlocale_set_cat` |
| 0x0055C162 | 539 / 540 | tzset.obj | `?_isindst_nolock@@YAHQAUtm@@@Z` |
| 0x0055C37E | 330 / 331 | tzset.obj | `?cvtdate@@YAXW4transition_type@?A0x7639d0b4@@W4date_type@2@HHHHHHHHH@Z` |
| 0x0055C587 | 658 / 659 | tzset.obj | `?tzset_from_environment_nolock@@YAXPA_W@Z` |
| 0x0055C81A | 345 / 346 | tzset.obj | `?tzset_from_system_nolock@@YAXXZ` |
| 0x0055F1DC | 649 / 650 | setenv.obj | `??$common_set_variable_in_environment_nolock@_W@@YAHQA_WH@Z` |
| 0x0056134A | 526 / 527 | get_qualified_locale.obj | `___acrt_get_qualified_locale` |

Private evidence: .analysis/gptweb-origin-next/archive_audit.py and archive-reviewed.json; discovery in .analysis/gptweb-origin-sweep/archive-extended.json. This review does not bind new canonical exact relocations or change native source.
