# Curve Laser path equations and linked nodes

The Curve dispatcher calls the path-node append routine at 0x004D5A90
and the motion evaluator at 0x004D6390. Both complete authored bodies
now match. Their custom allocator instantiation at 0x004C7F90 also
matches; its template origin is still under review.

| Native address | Function | Complete bytes | Relocations |
| --- | --- | ---: | ---: |
| 0x004C7F90 | DiagnosticAllocator::allocate_object<LaserCurvePathState> | 57 | 2 |
| 0x004D5A90 | LaserCurveInf::append_path_node | 126 | 3 |
| 0x004D6390 | LaserCurvePathState::evaluate | 1091 | 34 |

## Object layout

The allocation label is `D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.h:468 CurveEquationInf`.
The allocator passes 0x3C to operator new and calls the same constructor
at 0x004C82C0 that initializes the embedded head at LaserCurveInf+0x1330.
The first two words are next and previous pointers. The append routine
walks the next links, allocates a node, updates the old end time and new
start time, and connects the two nodes. It writes the allocation result
to the tail even on failure, matching the original null behavior.

The final word formerly attributed to the path state belongs to the
enclosing LaserCurveInf at +0x136C. Its meaning remains unknown; it
is not initialized by the path constructor. The complete object remains
0x1370 bytes. `LaserType2Parameters::path` uses `CurveNode`, an alias of
`LaserCurvePathState`. The initializer copies each complete 0x3C-byte record
from the borrowed input chain into the owned runtime chain. The shared record
type does not make those two chains share allocation ownership.
The runtime node's offsets are next/previous at +0x00/+0x04, interval
start/end at +0x08/+0x0C, mode at +0x10, vectors at +0x14/+0x20, angle at
+0x2C and mode-dependent scalars at +0x30/+0x34/+0x38.

## Compiler behavior in the 1091-byte evaluator

Mode 0 evaluates linear motion with the original two vector multiplications.
Mode 1 distinguishes scalar acceleration from a polar vector acceleration
using the native threshold; mode 2 accumulates whole steps with changing
speed and normalized direction, then evaluates the fractional final step.
All modes return the original position, speed and direction outputs.

With external float references for both the time-plus-one and final divisor
expressions in mode 1, the first natural source produced a 1123-byte
body, 319 instructions and a 0xF4 stack frame. Switching /fp:strict to
/fp:precise did not change that result. Using ordinary 1.0f and 2.0f
literals at those two expression sites eliminates the extra spills and
restores the original 0xEC frame, 315 instructions and 1091 bytes.
The other float references are retained where their emitted expression
shape matches. This experiment distinguishes literal-expression lowering
from a change in floating-point mode, without introducing artificial locals,
assembly, padding or a modified compiler.

All 39 relocation fields were independently resolved through existing
canonical helper/constant bindings, the 60-byte allocation and constructor
protocol, and the unique literal content of the diagnostic source label.
Every DIR32 position agrees with the PE HIGHLOW set.

## Verification

The four core sources replayed 7/7 units in four cold objects. The remaining
26 sources in the actual Laser header dependency closure replayed 59/59
units. The prior Line dispatcher, its two EH units, and the existing Curve
path constructor remain exact. This is a 66-unit scoped replay, not a
whole-repository replay. The two new authored functions add 1217 bytes;
the 57-byte allocator is a separate exact comparison unit without authored
coverage credit.

Private compiler controls and independent verification are preserved under
`.analysis/laser-big-session/`. The 3817-byte Curve command interpreter
can now use these real node operations instead of unresolved helpers.
The full parent has since passed its own strict replay; see
[the Curve interpreter proof](LASER_CURVE_COMMAND_DISPATCH_RECONSTRUCTION.md).
