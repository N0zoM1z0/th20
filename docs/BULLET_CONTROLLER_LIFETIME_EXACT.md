# Bullet controller lifetime and shared metadata cleanup

`BulletController::~BulletController` at `0x0047C340` is complete exact:
258 code bytes and five owned INT3 bytes. Its compiler-generated deleting
wrapper at `0x0047C790` matches all 49 bytes. The same source now supplies the
complete SDK shared-pointer cleanup chain and corrects an earlier vector
cleanup misattribution. New authored credit is 258 bytes.

## Native teardown order

The destructor traverses every one of the 2,001 Bullet slots using the real
array's unchecked pointer range and resets each shared metadata owner. It
then clears the Bullet pointer in `session.context(view_index)`, emits the
original shutdown diagnostic, removes both scheduler nodes and retires
animation file slot 7. The compiler performs natural pool and TaskInfo
base destruction afterwards. The Context lookup is live and indexed; it
does not use the controller's cached `context` field.

`src/BulletControllerLifetime.cpp` owns the implementation. No shared header
or object layout changes. The profile is locked MSVC 19.44.35211, x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
The deleting wrapper always invokes destruction, tests flag bit zero and
conditionally calls sized delete with `0x286DA8`, returning the receiver.
It receives compiler credit only.

Both the destructor's complete 29-byte shared noexcept handler at
`0x005682E0` and the pool handler at `0x00567600` match existing canonical
heads. Their complete relocation-free 36-byte flags-5 record has one PE home
at `0x005A91B8`. These folds add no duplicate coverage. The destructor's
whole 263-byte COFF contribution includes its five alignment bytes; the
following linker alignment is outside that contribution.

## Correct shared-pointer ownership

The 20-byte wrapper at `0x0047C300` destroys
`std::shared_ptr<EtamaArgInf>`. Its actual callee at `0x00484570` checks the
control pointer at `+4` and invokes strong release at `0x00484590`.
That function atomically decrements the strong count at `+4`, invokes virtual
object destruction at zero and releases the weak count through `0x004845C0`.
Weak release decrements `+8` and invokes virtual control-block deletion at zero.

The prior `shot_command_vector_dtor_library` unit assigned this wrapper to
`std::pmr::vector<BulletCommand>::~vector`. Its forwarding code matched
20 bytes, but the assigned `_Tidy` role was wrong: the real instantiated
vector cleanup is 158 bytes and has different storage semantics from the
32-byte control-pointer release. The corrected canonical unit is
`shot_shared_ptr_destructor_library`, with its actual typed decrement callee.
Its 20 physical bytes were already counted; ownership correction adds none.

The unused vector destructor instantiation is removed from
`ShotMetadataVectorInstantiation.cpp`. Its six remaining canonical vector
operations retain all bytes and relocations. Complete object comparison
shows exactly two removed functions, the unused 20-byte vector destructor
and its 158-byte `_Tidy`; every retained runtime section and role is unchanged.
The earlier [vector-copy record](BULLET_COMMAND_PMR_VECTOR_121_20_LIBRARY_EXACT.md)
remains useful for the genuine 121-byte copy operation and historical trials.

Two explicit out-of-line pointer `std::move` instantiations preserve the
native forwarding boundary inside `std::swap`. Without them, current MSVC
emits a nonmatching 34-byte swap. The native 85-byte version includes three
real forwarding calls and a compiler security cookie. Both metadata and
control-pointer swap specializations match that same physical head at
`0x0040B5D0`; only one canonical unit owns it.

The eleven units in the new provider compare 691 bytes, including the migrated
20-byte wrapper. Every emitted SDK dependency also receives full replay,
including default/reset/swap, both reference-count decrements, pointer-base
operations, real pool destruction, forwarding leaves and noexcept code/data.
Existing scalar and zero-construction folds retain their current owners.
Original whole-program template/COMDAT selection remains separate work.

## Scoped evidence

The affected source replay passes 17/17 units from two fresh providers: the
new lifetime source and the six remaining vector operations. Ten existing
shared-destructor consumer units also pass complete comparison using their
unchanged objects and valid receipts, including Bullet, Enemy-state and
Line/Curve command paths. No old consumer source or header is changed.

The target and 1,344 unaffected canonical files retain their hashes. All eight
nonexact frontiers have unchanged source/include closures and valid receipts;
their previous complete candidate comparisons are reused without cold builds.
`config/claims.csv` remains header-only.

Evidence in `.analysis/gpt61-bullet-lifetime/` includes the attested
`destructor.asm`, `deleting.asm`, `shared-*.asm` and `eh-range.asm`,
`canonical-proof.log`, `replay.log`, `consumer-recheck.log`,
`products-check.log` and `vector-runtime-differences.json`. The private
`prove.py --canonical` recipe checks every emitted function, all new control
flow and the shared EH records. Original vector source/object/receipt copies
and the retired unit block retain the evidence for the corrected attribution;
historical receipts are unchanged.

[Initialization and both callbacks](BULLET_INITIALIZATION_EXACT.md) are now
exact. The controller's enable override remains open. Its enable slot reaches the 53-byte callback body at `0x004216A0`, while
base TaskInfo enable uses the distinct 20-byte wrapper at `0x00421680`.
The existing class/RTTI spelling is still neutral; this batch accepts the
listed code and EH contributions, not a linked whole-game image.
