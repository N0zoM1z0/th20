# Animation file loader library origins

Fourteen native library bodies are tied to the [original AnimationFile loader](ANIMATION_FILE_LOAD1022_STRICT_EXACT.md). The loader constructs a filesystem path from a narrow string, obtains its filename and stem, and assigns the results to PMR strings. The native callers distinguish the allocator-taking `path::string<char>` overload from the modern no-argument form. The separate `sprintf_s<260>` wrapper forwards the real 260-byte path buffer to `_vsprintf_s`.

The [first nine library comparisons](ANIMATION_FILE_PATH_PMR_NINE_STRICT_EXACT.md) and [five nested comparisons](ANIMATION_LOADER_NESTED_FIVE_STL_415_STRICT_EXACT.md) emit the complete bodies from the actual CRT and STL headers. Original call sites bind each contribution back to the loader through the filesystem and PMR methods. The 104-byte assignment also retains its original security-cookie relocation. Independent PE decode fills in an unentered jump Ghidra omitted from the extension scanner; no code or data reference enters it.

The admitted extents cover 1,101 native bytes. Private `.analysis/origin-boundary/animation-file-stl/` retains the current complete comparisons, attested listings and 20 typed original edges. The loader's separate game authorship and the existing exact units are unchanged.
