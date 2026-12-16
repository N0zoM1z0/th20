# StoneYellowReimu2Inf option and phase protocol

The Yellow Reimu second-variant factory at `0x00536D50` carries the original
`weaponyellow2.cpp:81 StoneYellowReimu2Inf` diagnostic. Its allocation at
`0x00535B40` requests 0x5C bytes. The 63-byte constructor at `0x00535C10`
calls Weapon directly, constructs Timers at +0x38/+0x48 and zeroes the signed
counter at +0x58. The thirty-slot vtable at `0x00576438` assigns slot 21 to
the complete 726-byte phase update at `0x00536280`. Original closure RTTI
names that method `OnStoneAttack`.

## Recovered gameplay bodies

The phase update returns one when its remaining Timer is at most zero.
Otherwise it publishes the progress ratio, visits the live available-option
count and copies each option's **previous** position at +0x10. Missing global
animation handles receive effect 8 at the current Player position with scale
(32, 1), then move to the copied option position. The counter decrements once
per visited option. At zero it adds the filtered Bullet cancellation count,
doubles the result and performs Laser radial cancellation at radius 8.
The callback fires shot script `stone_id * 20 + 15` at the supplied Bullet
position and returns a full integer one. The common tail decrements the
phase Timer and returns zero.

The separate 513-byte option updater at `0x00536610` uses the same animation
protocol. At counter zero it adds the result of Bullet cancellation with
radius 2 and limit 99,999. It then retires animation and damage handles for
all remaining option slots up to four. The complete 39-byte
DamageHandle::retire wrapper at `0x004C1F00` resolves the handle, checks it,
resolves it again and retires the DamageRegion. Both lookups are preserved.

The animation array at `0x005C6984` has four entries. Its end helper returns
base +0x10 in the separate complete cleanup at `0x00536080`. The word at
`0x005C6994` is an independent handle, reset separately; the four damage
handles begin at `0x005C6998`. The source declares these external arrays;
their storage and process initialization receive no new ownership credit.

## Writable callback ABI and independent bindings

Original RTTI names the phase closure and its instantiated producer:

```text
.?AV<lambda_1>@?8??OnStoneAttack@StoneYellowReimu2Inf@@UAEHXZ@
.?AV?$_Func_impl_no_alloc@V<lambda_1>@?8??OnStoneAttack@StoneYellowReimu2Inf@@UAEHXZ@HAAVFVector@@@std@@
```

`HAAVFVector` establishes an integer result and a writable vector reference.
The prior `std::function<int(const Vector3&)>` declaration in Bullet.hpp was
therefore corrected to `std::function<int(Vector3&)>`. The center parameter
of BulletController::cancel_near_if remains a const reference. Its existing
388-byte body retains all bytes and relocation roles under the corrected
callback type. Canonical symbol spellings change with that type identity.

Private natural interface controls independently reproduce the complete
38/19/17-byte Player option/shot/previous-position accessors and the 53/64-byte
AnimationHandle/pool scale forwarding pair. These establish the member
declarations used by the two larger bodies; they add no source or exact
credit for those still-undefined public helpers.

The phase closure's type descriptor uniquely selects its original RTTI
locator and six-slot callable table, separating it from the other two
YellowReimu2 closures. A named, one-pointer private capture with explicit
out-of-line SDK forwarding instantiations matches the complete original
102-byte std::function constructor, 90-byte reset and 53-byte implementation
constructor. The 13-byte cleanup contribution, 29-byte handler and 44-byte
self-referential EH metadata independently identify the constructor at
`0x00535900`. No relocation field in either gameplay parent selects its own
destination.

The maintained anonymous producer now matches under the Phase-only
`config/msvc-out-of-line-utility.hpp` compatibility input. The pinned
14.44.35207 `type_traits` marks forward and move with `_MSVC_INTRINSIC`;
the native code retains their ordinary out-of-line calls. Forced inclusion
of the small configuration header disables that optimization annotation
before the stock template definitions are parsed. The C++ bodies and the
installed SDK are unchanged. This recipe is scoped to the observed Phase
translation unit; it does not establish the original game's global SDK or
compiler settings.

The default recipe emitted a 93-byte constructor, 75-byte reset and 32-byte
call dispatcher. A command-line override of `__has_cpp_attribute` left the
intrinsic annotation active and changed no runtime bytes. Redeclaring the
primary forward templates with noinline after their definitions also changed
nothing. Explicitly removing the annotation restored the complete 102-byte
constructor, 90-byte reset, 53-byte implementation constructors and 41-byte
dispatcher. All six complete virtual contributions match. Move's emitted
109 bytes are the native 104-byte code body plus five compiler-owned INT3
bytes, all compared; those bytes must not be discarded as a mismatch.

Three canonical producer/EH units compare 139 code bytes and five owned
INT3 bytes. The complete 44-byte metadata record, including both cleanup and
self references, also matches. The two omitted compiler entries are now
inventoried separately. They and the library constructor add no authored
credit. Fresh Phase compilation preserves the two accepted 726/75-byte game
bodies, and all five units pass canonical replay. This input has exactly one
captured provider; the completed shared-header scope is reused.

## Compiler findings and validation scope

Locked MSVC 19.44.35211 x86 C++20 with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc` reproduces the complete 726/75/513/39-byte gameplay
bodies in private comparison. External float variables initially added 64
bytes of cross-call argument staging to the phase update. Literal 32, 1, 8
and 2 arguments recover the native direct stack stores. The phase Timer tail
belongs after the if/else: this retains the otherwise unreachable jump at
`0x005362BB`, which Ghidra omits from its inferred body.

The four code ranges contain 220/27/161/16 instruction heads. Their complete
control flow, all relocation fields and the single owned unreachable jump
are checked. No following inter-function INT3 gap is part of these emitted
code contributions. Public fresh comparison passes all five selected units
in four providers: the four new gameplay bodies and the corrected existing
388-byte consumer. The remaining affected replay passes 1,342/1,342 units in
450 fresh providers. The complete affected scope is therefore 1,347 units in
454 providers; four new authored units add 1,353 exact code bytes.

Player.hpp, PlayerStorage.hpp, AnimationHandle.hpp and Bullet.hpp select
1,343 existing units in 451 providers from captured include closures. The
four new units add three providers. The corrected 388-byte consumer and
three new providers were built first and reused while the remaining 450 old
providers replayed. All 451 existing providers retain their complete runtime
bytes and relocation roles after the reviewed callback symbol correction.
The target and 480 unaffected canonical files retain their hashes.

All six recorded nonexact frontiers were freshly rebuilt. Dialogue, Draw,
Infinite, Line, Particle and VM retain their complete 622/6,300/1,606/1,808/
2,888/39,764-byte candidates, 30/235/63/73/124/719 relocations and complete
runtime contributions. They remain nonexact.

Evidence is `.analysis/gpt61-yellow-reimu/`: attested factory, owner,
interface, native, array and shot queries; `private-proof.log`; the private
interface/callback controls; `new-replay.log`, `remaining-replay.log`,
`frontier-recheck.log`, `products-check.log`; and the captured affected
scope. Forwarding evidence is `forwarding-canonical-proof.log`,
`forwarding-replay.log` and `forwarding-products-check.log`, with the bounded
attribute/forwarding controls. Canonical outputs are `Phase.obj`, `Options.obj` and
`DamageRetire.obj` under `build/gpt61-yellow-reimu/`.

## Main and passive frame updates

The complete main update at `0x00535D00` and passive update at `0x00535E20`
now match 279/332 bytes, 87/104 instructions and 18 relocation fields each.
Their behavior agrees with the separately established
[Marisa2 frame protocol](STONE_YELLOW_MARISA2_RECONSTRUCTION.md#main-and-passive-frame-updates).
`YellowStoneSecondFrame.hpp` maintains one C++ body for each method while
preserving the direct concrete owners and their distinct local closures.
The main callback folds to the accepted 75-byte body; the passive callback
folds to the separately accepted 84-byte body that sets Weapon+0x35. Neither
callback receives duplicate physical credit.

Original CalcMain/CalcSub closure descriptors at `0x005B3E20`/`0x005B3DD8`
select implementation descriptors `0x005B6308`/`0x005B6378` and callable
tables `0x00576520`/`0x0057653C`. Complete callee-first matching independently
identifies the two 102-byte constructors at `0x00535850`/`0x005359B0`, their
six virtual contributions, implementation constructors, reset bodies and
complete shared EH graph. Parent fields supply none of those bindings.

Fresh canonical replay passes five affected units in two providers: the
three prior Marisa2 frame/callback units and these two new Reimu2 methods.
The entire existing Marisa2 runtime retains its bytes and relocation roles;
the complete new Reimu2 runtime agrees with its successful private proof.
The target and 1,392 unaffected canonical files retain their hashes. This
adds 611 authored bytes with no shared ABI-header change. Phase, Options and
nonexact frontier inputs are unchanged and reuse their prior evidence.

Evidence is the `reimu-frame-*` queries, proofs, affected capture, protected
hashes, replay and products check in `.analysis/gpt61-yellow-marisa/`, plus
`refactored-marisa-frame-proof.log`. The new canonical pair is
`build/gpt61-yellow-reimu/Frame.obj` and its receipt.
