# Remaining member wrapper origins

Three actual C++ member bodies gain canonical coverage. The 37-byte
ShortLine3Segment constructor is passed by the original 32-element
array constructor (stride 0x168) and constructs both actual 30-element
arrays. The 20-byte EnemyQueuedRecord destructor destroys the real
shared_ptr member at offset zero, as independently identified by the
native destroy_at/scalar-deleting chain. The 23-byte erased TextJobTask
destructor invokes its payload destructor at +4. The original JPrintf,
Card and Ending std::function _Delete_this slots converge through
three sized scalar-delete wrappers to this same physical entry. These
are compiler or SDK operations, not game-authored algorithms.

Two previously unnamed 23/20-byte wrappers at 0x0040B760 and 0x0040B960
are rooted in the original CRT registration of the 72-byte static
object at 0x005B6680. They call only the already established Worker
constructor/destructor at offset zero. Their observed mechanical
member operations are compiler origin; the enclosing source type
and the rest of that object's storage remain unknown. No invented
72-byte owner or extra constructor is added.

The actual EclScriptInterpolation constructor at 0x0053B4A0 (44 bytes)
constructs its FloatInterpolation base, stores zero to the frame_base
word at +0x2C and constructs EclScriptPosition at +0x30. The original
value-init closure at 0x0053A870 first zeroes all 56 bytes, then invokes
this separate constructor. This extra game-state default is author-
selected initialization, not merely the implicit zero fill. A private
probe with the actual class and frame_base = 0 emits the complete
native body, including both independently bound constructor calls.
The original spelling (in-class default or initializer list) remains
inferred. At this review checkpoint the maintained class emitted 34 bytes,
so the header change and exact credit were deferred. The production change
has since been adopted and the complete affected replay passed; see
[ECL interpolation frame default](ECL_INTERPOLATION_FRAME_DEFAULT_EXACT.md).
No private source is recorded as a maintained canonical provider.

Three new support units (80 bytes) pass selected strict replay in their
three existing providers. The three other decisions are origin-only.
Private evidence: .analysis/gptweb-origin48/{member_review.py,members-exact.json,
member-replay.log,member-origin-only.json,ecl/InterpolationValue.cpp,ecl/EclRuntime.hpp}.
