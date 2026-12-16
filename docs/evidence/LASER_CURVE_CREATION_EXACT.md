# Curve allocation and concrete virtual defaults

The type-two Curve allocation at `0x004C8080` reproduces all 92 native bytes.
Its defaulted constructor still reproduces all 159 bytes at `0x004C8410`.
Completing the seven observed Base defaults makes `LaserCurveInf` concrete,
and all 34 entries in its dispatch array agree with independent method
bindings. Controller creation retains its complete 492-byte code/table
contribution and four original diagnostic literals.

## Two initialization stages before construction

The native allocator requests `0x1370` bytes from scalar operator new and
retains its null branch. On success it calls the shared 31-byte compiler
`__autoclassinit2` at `0x0040C080`, clears the same complete allocation with
memset, then calls the Curve constructor. The maintained allocator template
continues to have one body: `new T(std::forward<Args>(args)...)`.

A user-provided Curve constructor produces a 73-byte allocator, omitting the
second clear. Declaring the constructor `= default` at its first declaration
and keeping its existing scalar/pointer initial values on the real members
preserves the constructor's 159 bytes while giving empty-pack value
initialization its native 92-byte allocation boundary. No explicit clear is
added to the template or constructor.

`src/LaserCurveConstructor.cpp` explicitly instantiates this shared allocator,
which also emits the defaulted constructor in its existing canonical object.
The compiler profile remains pinned MSVC 19.44.35211 x86 `/Od /Ob0 /GS /Gy
/Zl /arch:SSE2 /fp:precise /sdl /EHsc`. The new allocation unit has four
independently resolved call fields, 28 instruction heads and no owned tail
outside its 92 bytes. The generated 31-byte helper completely matches the
existing independently accepted helper, including its memset relocation.

## Concrete default slots

The original Base and Curve arrays point slots +0x50, +0x64, +0x68, +0x6C,
+0x70, +0x74 and +0x80 to the shared 13-byte null-result head at `0x00412540`.
That body returns zero in EAX with RET 0; these slots take no stack arguments.
The declarations retain their real Base implementation, making Curve
concrete. The +0x80 default is now the pointer-returning `clone()` interface
identified by [Line's native override](LASER_BASE_DISPATCH_EXACT.md); the other
six defaults retain integer results. Each complete
generated alias agrees with the existing physical contribution. The Curve
frame consumer independently adds the results of +0x50/+0x64/+0x68/+0x6C/
+0x70 to its transition count.

The dispatch-array proof also checks the existing Curve/Line command-one
438-byte fold, the Base one-argument no-op, and the vector-deleting weak
external's scalar default. Every one of the 34 method fields is a verified PE
HIGHLOW field. These aliases and compiler support add no authored byte credit.

## Controller binding and origin review

Controller's kind-two branch now calls
`allocate_object<LaserCurveInf>` directly. Its former descriptive
`allocate_laser_beam` declaration named this same physical boundary despite
the original diagnostic naming `LaserCurveInf`. All four family paths now use the shared template;
[Line/Infinite creation](LASER_LINEAR_CREATION_EXACT.md) supplies the remaining
joint allocation/constructor proofs. The changed call keeps its native target
`0x004C8080`; all 21 Controller code/table relocations, ordinary bytes,
owned table/padding and full diagnostic literal contributions remain equal.

The custom allocator template specialization receives authored classification
from this game-specific owner/creation protocol. The defaulted constructor
is now classified as compiler-generated, preserving its exact unit while
removing its former 159-byte authored credit. Its member defaults remain
maintained source. This correction separates the native class identity and
byte match from authorship; historical receipts are unchanged.

## Evidence and affected scope

Private listings, the 73/92-byte controls, full code/dispatch-array/literal
proof and captured source selection are in `.analysis/gpt61-curve-creation/`.
The canonical allocation and constructor object is the existing
`build/gpt61-player-state-canonical/LaserCurveConstructor.obj`; the Controller
object remains `build/core195-canonical/LaserFactory.obj`.

The changed Base/Curve declarations and three providers affect 129 existing
units in 58 sources. Adding the allocation unit selects 130 units in those
same providers. The constructor object is freshly built and reused; only the
other 57 providers require cold builds. All 130 units passed complete canonical
replay with 58 fresh objects, and fourteen supporting code/data/dispatch
proofs passed. Builds and checks ran serially at reduced scheduling priority.
