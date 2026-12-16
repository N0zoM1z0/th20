# Game loading: Progress selection and integrity failure

Progress configuration selection checks metadata integrity, then reads one of
two separate two-player, four-component tables. Session mode 4 selects metadata
`+0x148`; other modes select `+0x128`. The native component and player indices
are unchecked. `ProgressMetadata` now represents these as `choices[2][4]` and
`extra_choices[2][4]`, preserving all sixteen initial values and every offset.

The integrity check requests window exit status **-2** when the calculated byte
differs from the stored checksum. It leaves metadata intact and returns zero
on both paths; configuration selection still returns the chosen value. These
are not a boolean validation result or a metadata repair operation.

`configuration_choice`, `verify_integrity` and the existing checksum calculator
each take recursive lock slot 20. The nested locks and the wrapper's result
forwarding remain explicit in `src/ProgressSelection.cpp`.

| Native address | Operation | Complete bytes |
| --- | --- | ---: |
| `0x004BD460` | Select a current profile | 64 |
| `0x00463FB0` | Forward metadata verification | 26 |
| `0x00464100` | Read a selected configuration component | 208 |
| `0x00463FE0` | Check the metadata integrity byte | 159 |
| `0x00464530` | Request integrity-failure exit | 21 |

Profile selection returns `&current.profiles[kind][index]` only for families
0..1 and slots 0..8; all other signed inputs return null. It does not select
the fallback profile. The 19-byte metadata accessor at `0x004640E0` is also
verified under the actual ProgressSaveManager owner and shares an already
credited physical contribution.

## Compiler and native evidence

The target is the locked Japanese TH20 v1.00a Steamless executable, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Attested Ghidra exports are `.analysis/gpt61-game-load-profile/{profile,
metadata,check,quit}.c` and `profile.asm`.

The locked MSVC 19.44.35211 profile is `/std:c++20 /Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc`. All five complete contributions total
478 bytes. Both guarded methods share the complete native 52-byte cleanup/
handler graph at `0x00568080` and 44-byte metadata at `0x005A9B0C`, already
owned by the Graphics launch protocol. Instruction heads, branch destinations,
complete COFF extents, PE HIGHLOW fields and independent relocation roles
agree.

An initial combined three-dimensional configuration array emitted an extra
constant dimension calculation in each branch, producing 228 rather than
208 bytes. Two real member tables produce the observed independent base
offsets directly. An initial void verification wrapper discarded the child's
zero result and emitted a 27th-byte NOP. Returning the actual verification
result reproduces all 26 native bytes and preserves EAX forwarding.

The three changed headers select 147 old units in 43 providers. Including the
five new functions, **152/152 affected-only canonical comparisons pass from
44 fresh providers**. All 43 old providers retain their complete COFF contents
after accounting for timestamps and compiler string-literal label numbers.
This includes the 612-byte metadata constructor and the complete snapshot
constructor, so splitting the configuration tables preserves initialization.

Only general Draw includes a changed header among the recent frontier
candidates. Its fresh complete 6,300-byte candidate and 235 relocation roles
are unchanged. Other recent frontier inputs are unchanged. The target and
1,210 unaffected canonical products retain their hashes.

Evidence under `.analysis/gpt61-game-load-profile/` includes
`profile-replay.log`, `canonical-proof.log`, `products-check.log` and
`draw-recheck.log`. Reproduce the five bodies with the source-filtered replay
for `src/ProgressSelection.cpp`; header edits require the captured consumer
closure as well.

[Stage-row selection](FRONT_STAGE_LOADING_EXACT.md) and
[primary-profile selection](PROGRESS_PRIMARY_PROFILE_EXACT.md) are now complete.
The metadata accessor has one canonical implementation in `ProgressSelection.cpp`;
dialogue voice marking uses it directly. Remaining loading work includes the
message-path builder, resource factories and complete success/failure transitions.
Native `0x004BAD40` remains pending.
