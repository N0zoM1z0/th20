# Out-of-line MSVC format implementation origins

The remaining large narrow-format functions are explained by the existing
out-of-line utility profile. Compiling the real PlayerInitialize.cpp with
the pinned SDK and /FI../config/msvc-out-of-line-utility.hpp reproduces
their whole contributions, without a source or SDK installation change.
The ordinary profile emitted different stack layouts, temporary moves and
shorter visitors; normalized similarity alone was not used for admission.

108 previously pending SDK bodies are reviewed, totaling 20,991 primary
bytes and 21,502 compared bytes. The three floating formatters at 0x004EA270,
0x004EACF0 and 0x004EB690 have 2,353, 2,367 and 2,367 primary bytes.
Their complete contributions include the original two switch tables each,
with nine presentation targets, a 39-byte presentation selector map, and
four chars_format targets. The two 887-byte argument visitors and two
574-byte width/precision visitors each own a 14-entry table. All targets
reach original decoded instruction starts. Associated handler and unwind
contributions are checked against the same object.

The previously reviewed format handler and dynamic-specification parents
are compared again using this profile. Their actual native calls identify
the argument/default visitors and precision/width checkers. The diagnostic
strings distinguish the latter two. This roots the exact provider-symbol
relations through the formatter calls, numeric writers, alignment, range
copy and fill operations, locale dependencies, and conversion wrappers.
Other admitted fingerprints have a native library caller and are unique
across the complete original inventory. Shared overload names describe
the selected provider instance, not a claim that the original linker
retained one unique spelling.

Private evidence: .analysis/gptweb-origin-next/{format_review.py,
format-root-controls.json,forward-hits.json,format-reviewed.json,
format-review.log,format-forward.log}. The object and receipt are
build/gptweb-origin-next/PlayerInitialize-forward.obj and its receipt.
The production PlayerInitialize profile is unchanged. No new canonical
unit, authored exact credit or full cold replay is required.
