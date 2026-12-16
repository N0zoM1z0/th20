# WeaponStone progress-mesh update

`WeaponStoneInfo::update_progress_mesh` at 0x00533970 now matches its complete
1,780-byte native extent through 0x00534063. A fresh locked MSVC build and
canonical replay pass all 107 independently bound relocations, including
67 HIGHLOW fields. The accepted source is `src/WeaponStoneProgressMesh.cpp`;
the unit is `weapon_stone_update_progress_mesh`.

The 20-byte callback at 0x00532720 calls the 32-byte callback-object method at
0x00532A90, which resolves WeaponStoneInfo and invokes this updater. Their
existing exact credit is separate. This method operates on the RenderMesh
pointer at owner +0x40 and Timer at +0x44.

## Behavior that closed the old gap

The mesh field is read again for release, initialization, positions, vertices,
loop dimensions and strip publication. Caching it across calls changed both
the source protocol and generated code. A conditional lvalue expression
selects the Player position for modes other than 7 and the Weapon virtual
phase position for mode 7, then copies the chosen Vector3. The owner field
reads, temporary pointer and copy now follow the native order.

The viewport cull skips the vertex while preserving its existing alpha. Only
the radius rejection clears alpha. The old reconstruction cleared both.
The viewport's four short-circuit `>` comparisons also preserve the native
unordered branches; replacing them with positive `<=` tests changes NaN
behavior. The radius body uses `distance <= mesh_radius`, so unordered radial
distance is rejected. Left bounds negate the width-plus-margin before division.

The used `const float mesh_radius = 120.0f` supplies the real geometry and
normalization operations. At `/Od`, MSVC emits its stack initialization but
substitutes its value at every use. This naturally reproduces the native
store at EBP-0x84 even though that slot is never subsequently loaded. No dummy
local or padding is needed. Division normalizes the distance in place, alpha
is read before the Timer conversion, and each displaced-bound assignment
repeats the WindowState getter rather than reusing a cached comparison bound.

The native body constructs two Angles and assigns one from `frame*pi/10`
before iterating. Its resulting value is never read, but the calculation has
floating-point status effects. A bounded MSVC/SSE2 runtime probe using the
maintained Angle implementation measured MXCSR status `0` when omitted and
`32` after evaluation at frame 3; the resulting phase was `0.942477822`.
Frame 1 produced `0` in both cases because those particular operations are
exact. The preserved calculation therefore carries real native arithmetic
behavior even for a zero-column mesh, whose initializer returns before
vertex work. This corrects the earlier interpretation that the whole
operation was inert; it does not establish why the original author kept it.

For accepted vertices, the method sets white color, fades alpha beyond
normalized radius 0.8 and after frame 60, then applies two separate sine calls
with phase `2*pi*distance - frame*pi/120`. It clamps displaced XY, clears both
Z values, publishes strips and increments the Timer. At frame 80 or later it
releases the mesh, clears the owner field and returns without a tick.

## Complete comparison and independent bindings

The complete target contains 444 instructions. Ghidra's attested range lists
443 reachable heads; the remaining instruction is the owned five-byte jump
at 0x00533C92 to 0x0053401A. The source's viewport skip naturally emits this
unreachable jump as well as the reachable one. Both are compared. The twelve
CC alignment bytes after the terminal RET precede the separate function at
0x00534070; they are not part of this contribution. All 22 direct callees
retain their established identities.

Function and global bindings reuse existing canonical roles. The radius,
0.8 threshold, 0.2 span and 0.5 amplitude are corroborated by complete existing
Front, Enemy and easing units. The 60.0f constant is unique in target `.rdata`.
The -32.0f constant is unique among four-byte-aligned `.rdata` positions;
other byte-pattern hits are unaligned. No binding is recovered by solving the
mesh field under comparison.

The public baseline emitted 1,675 bytes. After the behavior corrections, an
empty clipping branch emitted 1,775; adding both an explicit skip and an
unnecessary `else` emitted 1,785. A direct skip followed by the radius test
emits the complete 1,780-byte native body. Their private sources and generation
recipe remain under
`.analysis/gpt61-weapon-stone-mesh/`; superseded objects and receipts are
disposable outputs. The accepted object/receipt pair is retained.

The canonical object and receipt are `build/gpt61-weapon-stone-mesh/Mesh.obj`
and `Mesh.receipt.json`. Evidence in `.analysis/gpt61-weapon-stone-mesh/`
includes `native.asm`, `complete-native.asm`, `ghidra-native.log`,
`phase-flags-frame3.log`, `private-proof.log`, `canonical-proof.log`,
`replay.log` and `products-check.log`. The small runtime probe isolates the
actual Angle arithmetic; it is not a game runtime test.

Only this source and its new provider changed. One fresh unit/provider was
replayed; no shared header changed. The target and 1,366 old canonical files
retain their hashes, and all six unchanged frontier include closures retain
valid receipts. Claims remains header-only. The separate 467/581-byte effect
initializers and 1,018-byte frame caller already have their own complete exact
units; see [effect initialization](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md)
and [frame update](WEAPON_STONE_FRAME_EXACT.md).
