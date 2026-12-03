# MSVC string lifetime, character traits and allocation support

Fifty-six original bodies complete further string lifetime paths. The narrow and wide tidy routines release heap storage only in large mode, then restore the inline capacity and zero terminator. The copy, move and assignment helpers pass the original pointer and count through the matching character traits. Their runtime paths handle overlap or fill with the correct byte or word width; the separate constant-evaluation paths preserve explicit character loops.

The original standard allocators scale the character count and select the aligned path at 4,096 bytes. The PMR path instead uses the original memory resource. Two pinned archive bodies corroborate the placement allocation operator and `_Xlength_error`; the latter's catchable-type table identifies the concrete C++ exception. The separate array overflow helper throws `bad_array_new_length`.

The reviewed bodies total 3,703 bytes, with 421 further alignment bytes checked. The original exception scopes include the PMR conversion's compressed-pair cleanup. Per-entry call bindings and full PE boundary checks are in `.analysis/origin-boundary/stl-string-lifetime/`. Mixed default hooks and the equality wrapper at `0x0046EBF0` remain pending. No native build inputs changed.
