# Line and Infinite typed creation

Line and Infinite now use the maintained DiagnosticAllocator template directly.
Their complete 92-byte native allocations match jointly with the existing
88/87-byte constructors and shared 31-byte compiler preclear. Controller
creation and Line cloning keep their complete code, relocation and diagnostic
literal comparisons. All four concrete Laser families now use typed creation.

| Family | Allocation | Bytes | Constructor | Bytes | Allocation heads / relocations |
| --- | --- | ---: | --- | ---: | --- |
| Line | `0x004C8190` | 92 | `0x004C88E0` | 88 | 28 / 4 |
| Infinite | `0x004C8130` | 92 | `0x004C8880` | 87 | 28 / 4 |

## Initialization and maintained source

The shared template remains `new T(std::forward<Args>(args)...)`. Empty-pack
value initialization allocates the real `0x18F8` Line or `0x1338` Infinite
extent, retains the null branch, calls compiler preclear `0x0040C080`, clears
the whole allocation and invokes the concrete constructor. No explicit clear
or family-specific allocation body is added.

Both constructors are defaulted at their first declaration. Line's existing
Base, Type0 and three Animation subobjects naturally emit all 88 original
bytes. Infinite's existing Base, Type1 and two Animation subobjects plus the
real `field_76c = 0` member default emit all 87 bytes. Their canonical objects
now explicitly instantiate the shared allocator, which also emits the defaulted
constructors. The compiler-generated preclear aliases each match all 31 bytes
and their independently bound memset call.

Controller kinds zero and one call `allocate_object<LaserLineInf>` and
`allocate_object<LaserInfiniteInf>`. Line's pointer-returning clone also calls
the typed Line specialization before its original unconditional whole-object
copy. All three call fields retain their independently established native
addresses. The earlier descriptive allocator declarations have no remaining
maintained callers.

## Independent evidence and origin correction

The pre-edit exact Controller call fields establish the native allocation
addresses independently of the new roots. Existing constructor units bind
their Base, parameter, Animation and vtable fields. The accepted preclear unit
binds the shared helper and memset, independently of the new allocator fields.
Each complete allocation agrees with the attested 28-head native listing;
all branches and PE HIGHLOW fields are checked.

Controller retains all 492 code/table bytes, 21 relocation fields and four
full diagnostic literals. Line clone retains all 56 bytes, four relocation
fields and its complete independent diagnostic literal. The source-generated
local table positions remain independently checked.

The custom typed allocators receive authored classification for their real
DiagnosticAllocator creation protocol. The two defaulted constructors retain
their exact units with compiler origin, removing their former 175 authored
bytes. The two new allocation roots add 184 authored bytes, for a net nine
bytes after the origin correction.

## Validation scope

Changed Line/Infinite headers and the explicit Controller/clone edits select
64 existing units in 31 sources from captured include closures. Adding the
two allocation units selects 66 canonical comparisons in those same 31
providers. All 66 comparisons pass with fresh objects; eight supporting
construction, consumer, lifetime, dispatch and EH proofs also pass. Each
provider uses its unchanged locked profile. The
constructor/allocation providers retain MSVC 19.44.35211 x86 C++20 `/Od /Ob0
/GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. Heavy jobs run serially at
reduced scheduling priority.

The two known nonexact rectangle providers are separately rebuilt against the
new declarations. Their complete 1,808/1,606-byte candidate bodies and all
relocation records remain unchanged; both stay NONEXACT. Private controls, original consumer bindings, complete
code/literal proofs, captured scope and replay logs are retained in
`.analysis/gpt61-linear-creation/`. Canonical constructor/allocation objects
remain `build/gpt61-player-state-canonical/Laser{Line,Infinite}Constructor.obj`;
Controller and clone keep their existing canonical paths and fresh receipts.
