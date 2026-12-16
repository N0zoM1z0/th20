# Effect owner lifetime and request initialization

The maintained EffectInfo construction, destruction and request reset reproduce
the complete native contributions from one source, `src/EffectLifetime.cpp`.
Shared aggregate member defaults also preserve both existing default-constructor
instances.

| Entry | Address | Body | Full contribution | Origin |
| --- | --- | ---: | ---: | --- |
| EffectInfo construction | `0x0049CE80` | 211 | 216 | Authored |
| EffectInfo destruction | `0x0049D2F0` | 190 | 195 | Authored |
| Request reset | `0x0049D400` | 158 | 158 | Authored |
| Scalar deletion | `0x0049D3C0` | 49 | 49 | Compiler |
| Request-array construction | `0x0049CD70` | 78 | 83 | Compiler |
| Handle-array construction | `0x0049CDD0` | 78 | 83 | Compiler |
| Request-array fill | `0x0049DED0` | 34 | 34 | Library |
| Request fill_n | `0x0049CCE0` | 130 | 130 | Library |

## One default-value definition

The reset method retires file 8 and file 7 animations while preserving flag-1
entries, then calls `requests.fill({})` on the genuine 1,024-entry array.
Native code initializes a 72-byte temporary inline: type -1, null original
parameters and animation, zero delay, three default Vector3 values, zero scalar
lanes and color, and enabled byte 1. This is aggregate initialization rather
than a call to the separately emitted default constructors.

EffectParameters and EffectRequest now express those values as default member
initializers. Their implicit default constructors still match the complete
106/65-byte native bodies, emitted by real EffectInfo array construction.
Their canonical provider moves from EffectParameters.cpp to EffectLifetime.cpp;
there is no second default-value implementation.

The previous explicit constructors generated a 72-byte reset. Aggregate defaults
with a manually named receiver reference produced 157 bytes; direct
`requests.fill({})` naturally generates the native receiver temporary and
158 bytes. The value constructor of PackedColor is nonthrowing. With that
declaration, implicit request-array construction reproduces the native noexcept
handler and complete 78-byte body; the throwing declaration produced 36 bytes.
The EffectInfo constructor is likewise nonthrowing. Partial `files{nullptr}`
initialization preserves the native first-pointer store and remaining two-word
zero initialization. No storage, field widths or offsets change.

## Owner and compiler contributions

Construction initializes the actual TaskInfo, Worker, 1,024 handles and 1,024
requests, then emits the existing diagnostic hook. Destruction closes and joins
the worker before resetting requests, unregisters both callback nodes, releases
file slots 8, 7 and 21, then lets the compiler destroy Worker and TaskInfo.
The generated scalar deletion retains the native `0x13044` sized-delete value.

The proof reconciles all four five-byte compiler-owned padding tails. Four
complete 29-byte EH handlers and their shared 36-byte FuncInfo agree with the
existing physical folds. Original EffectInf RTTI independently locates the
vtable before either lifetime body's vptr relocation is admitted. All three
vtable fields and the compiler's weak vector-deleting alias agree.

The 130-byte fill_n and 34-byte array fill match fully, including the real
unsigned count and 72-byte copy stride. The existing pointer Seek wrapper at
`0x004185E0` remains an external reviewed interface: the locked SDK emits a
15-byte specialization whereas the target's 24-byte implementation calls the
identity forwarding helper before assigning the pointer. The role is shared
with independently reviewed float/color fill consumers. This auxiliary body
receives no exact unit or coverage; its compiler/STL lowering remains open.

## Verification scope

The two shared headers select 111 existing units in 20 captured providers.
Eight new units and relocation of the two existing constructor providers select
119 units in 21 providers. Builds run serially at reduced scheduling priority.
All 119 fresh complete canonical comparisons pass, along with the independent
owner, vtable, helper and EH proof. Fifteen existing providers, including Game
destruction, retain their entire COFF contents except timestamps. The other
five reflect constructor ownership/emission changes and pass their selected
complete comparisons. The target and 1,236 unaffected canonical products retain
their hashes.

Two retained nonexact consumers also receive fresh bounded builds. Particle
Update retains all 2,888 candidate bytes and 124 relocation records; the
Animation VM retains all 39,764 candidate bytes and 719 relocation records.
Fresh WeaponStone phase/progress candidates remain 580/581 and 466/467 bytes,
respectively. Aggregate defaults do not resolve their missing NOP. Rectangle
candidates do not consume these headers, so their prior evidence is reused.

Complete native listings, controls, independent proof `accept_effect.py`,
include selections and replay evidence are retained under
`.analysis/gpt61-game-dependent-retirement/`. The canonical Effect object and
receipt are `build/gpt61-game-dependent-retirement/Effect.obj` and its adjacent
receipt. Reuse unaffected consumer evidence; do not replay the whole graph.
