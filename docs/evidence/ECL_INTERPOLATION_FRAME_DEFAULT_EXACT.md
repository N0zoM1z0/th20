# ECL script interpolation frame default

The original 44-byte EclScriptInterpolation constructor at 0x0053B4A0
constructs the FloatInterpolation base, initializes the frame_base word at
offset +0x2C to zero, and constructs EclScriptPosition at +0x30. The native
value-initialization caller at 0x0053A870 separately zeroes the 56-byte
object and invokes this constructor. The explicit frame default is thus
not merely the caller's value-initialization zero fill.

The maintained EclRuntime.hpp now initializes the existing frame_base
member with an in-class default of zero. Its type, offset and enclosing
object size are unchanged. The original spelling (member initializer or
constructor initializer list) cannot be distinguished by this code.
No assembly, dummy operation, padding or replacement layout is used.

The existing production EclRuntimeTick.cpp provider, using its locked
MSVC x86 strict-floating-point profile, emits the complete constructor:

| Native address | Size | Independent relocation role |
|---|---:|---|
| 0x0053B4A0 | 44 | Constructor of the real EclScriptInterpolation |
| +0x0B | REL32 | FloatInterpolation constructor at 0x004479E0 |
| +0x20 | REL32 | EclScriptPosition constructor at 0x00414030 |

Both targets are established independently of the new constructor comparison.
The canonical unit is ecl_script_interpolation_ctor. The existing
ecl_runtime_tick boss remains exact for all 11,110 coverage bytes and
its full 11,504-byte comparison range.

The affected provider set was computed from both existing compiler
receipt header lists and recursive source includes. These methods agreed
on 92 objects; the complete scoped replay passed 425/425 units, including
the new constructor. No unrelated object was cold-replayed.

Private evidence: .analysis/gptweb-origin30/{ecl-affected.json,
ecl-constructor.json,ecl-header-replay.log,replay_ecl_header.py}.
This is local canonical replay evidence, not a whole-executable link or
runtime validation.
