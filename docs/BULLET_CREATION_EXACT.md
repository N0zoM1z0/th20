# Bullet creation and compiler preclear

`create_bullet_controller(index)` at `0x00486630` reproduces its complete
92-byte contribution. It allocates the actual `0x286DA8`-byte BulletController,
rejects allocation failure, invokes the complete initializer and preserves
its failure path: conditional virtual TaskInfo destruction/release, local
pointer reset and null return. The original diagnostic allocation label is
`bullet.cpp:666 BulletInf`.

The allocation specialization at `0x0047B5F0` matches all 73 bytes. Its source
is the existing shared `DiagnosticAllocator::allocate_object<T>` body;
`src/BulletCreation.cpp` supplies the real creation protocol. The allocation's
authored/compiler origin remains under review, so only the 92-byte creation
function adds authored credit.

## Class category and natural initialization

The native RTTI descriptor string is `.?AVBulletInf@@` at `0x005B47E0`.
It independently supports `class` rather than `struct` for this owner. With
locked MSVC 19.44.35211 x86 C++20 and
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`, the private struct
context emits a 60-byte allocation and omits the native preclear call. Changing
the definition to `class`, with explicit public inheritance and member access,
and correcting the Context forward declaration naturally emits all 73 bytes.
No explicit clearing or compiler-helper declaration is added. Member storage,
visibility, construction and destruction remain the existing real owner.

This corroborates the earlier [Card observation](CARD_CREATION_EXACT.md).
The class category changes four canonical pointer-return/parameter bindings
from `UBulletController` to `VBulletController`. Whole runtime comparison checks
all other emitted code and data; only the corresponding class-category byte
in existing Bullet type descriptors may change. The descriptive maintained
name remains BulletController; complete linked RTTI reproduction is separate
work from this code comparison.

## Independent comparison

The whole 73-byte allocation is uniquely located using the existing constructor,
operator new and independently compared 31-byte preclear before its address is
used in the creation function. The complete 27-byte TaskInfo destruction helper
and 97-byte release body also match their existing physical owners. The full
diagnostic literal is located by its complete emitted payload. Both new units
retain every relocation and instruction, including the unreachable two-byte
jump at `0x00486663` that Ghidra omits from its function body.

The existing 35/22-byte recursive lock-guard contributions also compare.
Two relocation-free SDK leaves independently locate at `0x0040C050` (44-byte
ownership-level check) and the existing `0x0040BDA0` return-this fold (14 bytes).
The 44-byte check now has one canonical library unit; it adds no authored
credit. The 14-byte return-this fold retains its existing physical owner.
Eight shared cleanup/locking contributions also retain all bytes and external
roles of the canonical Card provider. Mutex lock/unlock runtime externals
remain outside the new allocation/creation comparison.

## Validation and evidence

The class definition and Context forward declaration select 690 existing
units in 176 providers from captured include closures. With the two new units,
affected-only replay passes 692/692 complete units in 177 fresh providers.
The additional 44-byte SDK unit compares using that same fresh creation
object, bringing the scoped total to 693 complete units without another build.
All 176 existing providers retain their complete runtime bytes and relocation
roles except the verified class-category byte in the constructor and lifetime
providers' Bullet descriptors. The target and 998 unaffected canonical files
retain their hashes.

Seven affected nonexact frontier providers receive separate fresh builds and
retain their complete candidate bytes, relocations and runtime sections.
Draw's source/include closure is unchanged and retains its prior evidence.
No whole-graph replay was needed. `config/claims.csv` remains header-only.

Evidence is in `.analysis/gpt61-bullet-creation/`: the attested `native.asm`
and `ghidra-query.log`, complete private `struct-context/` and `class-context/`,
`private-proof.log`, `canonical-proof.log`, `replay.log`, `extra-replay.log`,
`products-check.log`, `runtime-differences.json`, `frontier-recheck.log`,
`support-and-draw.asm`, `class-key.diff`, captured selections and relocation
aliases. `prove.py --canonical` checks both full functions, the SDK leaf,
support contributions, control flow and the independently bound literal. Canonical products are
`build/gpt61-bullet-creation/Creation.obj` and its receipt.

The [initializer and callbacks](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) remain the same semantic owners.
The remaining enable-slot distinction is still open: native Bullet reaches
the shared 53-byte callback body, while base TaskInfo has a 20-byte virtual
forwarder. Resolve that through one shared implementation.
