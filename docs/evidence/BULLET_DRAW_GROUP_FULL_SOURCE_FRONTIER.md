# Bullet single-group drawing: argument staging frontier

## Resolution (2026-12-14)

The 273-byte draw loop is exact in ordinary COFF (unit
`bullet_controller_draw_group`, profile `/fp:strict`). The staging difference
came from the operands of the quarter-turn: `native_pi / native_two` reads two
extern globals, which MSVC must evaluate before the Angle conversion call, so
both `add_angles` arguments go to temporaries. Written as
`add_angles(current->angle, 3.14159265f / 2.0f)`, the constants bind by value
to 0x0056E0F0 and 0x0056C8D0, `/fp:strict` keeps the runtime `divss`, and the
quotient is pushed directly before the conversion call as in the native. The
C++14 helper and LTCG link below are no longer needed for this function.

## Current pinned-compiler result

The maintained draw-group still emits 283 bytes against the complete 273-byte
native function at `0x0047DB70`. A fresh baseline reproduces the two extra
SSE offset spills and the 24-byte frame; native uses a 20-byte frame. All eight
external relocation roles are independently known. Simplifying the named
`offset` into the call argument increases the candidate to 293 bytes: current
MSVC stores both argument values before filling the outgoing argument stack.
The native sequence pushes pi/two directly, calls the Angle conversion and
pushes its x87 result before `add_angles`.

These are complete current-header probes with locked MSVC 19.44.35211 x86:

| Source/profile change | Complete bytes | Result |
| --- | ---: | --- |
| Public source with named offset | 283 | Nonexact baseline |
| Direct pi/two argument | 293 | Adds staging for both arguments |
| Direct arguments with scalar braces | 293 | Same staging |
| Direct argument plus `/permissive` | 293 | Same staging |
| Direct argument with private in-class Angle getter definition | 293 | Same staging |

The common profile is C++20 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc`. The inline trial changes definition visibility only; its body is
the existing `return value`, with no invented exception specification. These
results reject those specific source forms under this profile. They do not
justify changing the public getter ABI or moving a shared definition.

Evidence is `.analysis/gpt61-bullet-draw-group/{probe.py,probe.log,native.asm}`,
the five objects and receipts in `build/gpt61-bullet-draw-group/`, and retained
source files. `baseline-context/` contains all 21 repository headers at the
baseline receipt's hashes and the three source forms; `inline-context/`
preserves the separate getter hypothesis. Permissive uses DirectArgument.cpp
with its recorded extra flag. The native listing was exported through the
attested Ghidra workflow during Bullet creation.

Public native source and the canonical graph are unchanged by these probes;
replay scope is zero and no exact credit is added. The target retains its
locked hash and canonical objects retain their last build-receipt hashes;
see `products-check.log`. All probe jobs are terminal.

## Earlier investigations

The sections below describe historical checkpoints. Their core371–375 raw
probe files are no longer present; the fresh inputs above are retained for
reproduction. Avoid repeating the new argument forms as speculative fixes.

## CORE/RECON-375 — native byte bitfield and full affected-only regression

Current maintained `src/BulletDrawGroup.cpp` is still **NONEXACT**,
but now uses the actual one-byte `AnimationFlags` upper-three-bit view:
`Animation+0x4A2` bits 5 through 7 are a genuine C++ 3-bit byte
field, retaining the original raw `field_0a` alias for other consumers.
The locked MSVC i386 source emits original
`mov al,byte ptr [edx+0x4A2]; shr al,5; and al,7`,
not the earlier nonnative 32-bit signed `sar eax,5`.

The whole maintained function now emits **283B / 84 instructions** and
all **82/82 original mnemonic kinds in order**, with the expected eight
external COFF reference locations/types in the candidate. The original
whole function remains **273B / 82 instructions**: two unwanted float
offset `movss` spills add **10 bytes** around the native pi/2 rotation
argument. Therefore there is **no newly accepted exact original draw
range**. Private complete-score evidence is in
`.analysis/core375-bullet-draw-typed-abi-score.txt`.
Original floating-point evaluation/profiles were independently tested
in `.analysis/core371-*` through `.analysis/core374-*`; none of those
bounded candidates passed strict native comparison. No NOPs, manual
asm, fake returns, inert variables or shortened comparison ranges.

From the **previous canonical compiler receipts**, the affected actual
`Animation.hpp` include closure is **56 source providers with 263 old
strict units**. All **263/263** original exact units were cold rebuilt
in **56 objects**, across twelve serial reduced-priority batches
**66+34+15+6+29+10+43+23+8+12+13+4**, including the complete 2,018B
Bullet collision and 1,518B Player option rebuild roots. The draw
function itself remains nonexact, was compiled in full as an isolated
probe, and received **zero exact credit**. There was no unfiltered
all-repository cold replay.

Five MSVC-private `$SG` identities in RenderMesh and Ascii
constructors renumbered after the shared-header change. Each retained
its independently original PE string destination, original reference
offset/type, receipt and complete nonrelocation bytes, then passed
the unchanged strict comparator. The already present, dirty
`bullet_cancel` private `$SG` renumbering was likewise retained and
strictly checked against original `0x0056FD14`, not hidden or discarded.
Full private evidence:
`.analysis/core375-animation-receipt-closure.json`,
`.analysis/core375-replay-groups.json`,
`.analysis/core375-replay-batch0.log` through `batch11.log` and
`.analysis/core375-reconciled-private-symbols.json`.

The former CORE/RECON-304 **279B / 79-of-82** candidate measurements
below are **historical**. The production source now uses the native
byte bitfield and produces the **283B / 84-instruction** nonexact
candidate above. Original six-group drawing parent `draw_groups` at
`0x0047DC90` remains separately exact (81B).


The entire original game-authored `BulletController::draw_group(int)` at
`0x0047DB70..0x0047DC80` is **273 native bytes / 82 original x86
instructions**. Its direct caller is the separately exact original
**81-byte six-group draw orchestrator** `0x0047DC90`. The current
maintained full-function source is `src/BulletDrawGroup.cpp`, using the
real Bullet, Animation and AnimationPoolOwner interfaces. This **is a
nonexact whole-function reconstruction**: it is not listed as a canonical
`matching` unit or counted as exact bytes.

## Independent complete-original behavior and references

The Japanese v1.00a Steamless original target is unmodified (whole-file
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`).
Fresh target-attested function/call graph evidence and an independent
full-span Capstone decode confirm the four-stage loop:

1. Iterate the original `draw_heads[group]` intrusive forward chain,
   initially at `BulletController+0x14`, using `Bullet::draw_next`
   (`Bullet+0x60`) until null.
2. Copy the actual Bullet position (`+0x64`, three floats) to its embedded
   Animation position (`Animation+0x5BC`, `vector_5bc`). If the high three
   bits, 5..7, of the actual Animation flag byte at `+0x4A2` are nonzero,
   update sprite rotation from native `add_angles(float(Angle),pi/2)`.
   The production header exposes the observed raw byte `field_0a`; the
   C++ source tests those high bits directly rather than fabricating a
   second overlapping bitfield representation.
3. If Bullet flag bit 6 is set, call native `Animation::set_scale_58` with
   the same Bullet scalar from `+0x48` twice. Both flag and floating
   argument order are observable in the complete native body.
4. Submit the original embedded Animation pointer to the current native
   Renderer; continue to the next Bullet and return integer one after
   the chain ends.

All **eight original native relocation fields**, independently extracted
from the unmodified original instructions, are:

| Original field | Kind | Original destination |
| --- | --- | --- |
| `+0x67` | DIR32 | `0x0056E0F0` native pi |
| `+0x6F` | DIR32 | `0x0056C8D0` native two |
| `+0x83` | REL32 | `0x004292E0` float Angle accessor |
| `+0x8C` | REL32 | `0x00438600` normalized angle addition |
| `+0xA5` | REL32 | `0x00450590` Animation rotation setter |
| `+0xE1` | REL32 | `0x004864F0` Animation scale setter |
| `+0xEF` | DIR32 | `0x005C0028` Renderer pool pointer |
| `+0xF4` | REL32 | `0x00443880` Renderer draw call |

This source consumes all eight observed ABI dependencies, without
rebuilding their separate exact children or claiming the Renderer global
and lifetime are implemented.

## Locked-MSVC whole-function experiment and remaining exactness debt

Fresh native headers in the maintained repository were used, **not**
unverified private substitutions: `Bullet.hpp`, `Animation.hpp` and
`AnimationRuntimeOwner.hpp`. Exactly one isolated, reduced-priority
locked MSVC 19.44 x86 compilation of the maintained source produced
`build/core304-probes/BulletDrawGroup-maintained.obj` and receipt. Its
entire emitted contribution is **279 bytes / 82 instructions**, while
mnemonic sequence alignment to the whole original is **79/82**; the
candidate has eight ordinary COFF relocation sites. The maintained
header exposes only the raw 8-bit flag, producing a `sar` pattern rather
than the original `mov/shr/and` bitfield accessor. There are also two
extra real float offset spill/reload instructions before
`add_angles`, and original result-temp ownership has a distinct stack
layout. Earlier private *bitfield-view* probes reached **82/82 aligned
original mnemonic kinds** but produced **283 bytes**, not 273. Those
private layouts were deliberately not introduced into a shared header
just to manipulate codegen.

These differences are real and **no 273-byte exactness, full Renderer
linkage, or original compiler-local C++ variable identity is claimed**.
The result is a completely maintained semantic implementation that
replaces only this previously unimplemented caller target. No accepted
exact source, canonical object or shared header was edited by CORE/RECON-304,
so the previously accepted strict-unit replay scope is **zero**. A local
whole-body compilation, original-target validation and source-ledger
consistency check are appropriate; a full cold replay is not.


## CORE/EXACT-376 — independently strict drawing callee closures

The complete native `normalize_angle` 187B, `add_angles` 29B,
`Animation::set_rotation` 33B, `Animation::set_rotation_z` 47B,
`Animation::set_scale_58` 60B and *one* original folded 16B float
converter at `0x004292E0` are now independently **strict exact**,
with 10 native E8/HIGHLOW references and 36/36 scoped units in three
cold objects. The folded `Angle`/`ClockScalar` getter physical address
was deliberately credited only once. The **entire 273-byte
BulletController::draw_group** is still **NONEXACT**: native high-bit
flags and all eight call targets are now typed, but two extra SSE
floating-point spills remain in its maintained 283-byte version.
The known exact 81-byte six-group orchestration parent is also
a separate native interval and should not be double counted.
See [the independently audited six original callees](ANGLE_ANIMATION_DRAW_ABI_EXACT_RECONSTRUCTION.md).

## Mixed-language linked resolution

The maintained draw loop now matches all 273 native bytes and the original
20-byte frame in the focused mixed-language LTCG link. A natural C++14
rotation helper computes the half-pi addition into the caller's float result.
The reference output avoids a redundant return-value copy. C++20's enhanced
SDL stack protection adds a cookie when the output address is taken; the
isolated draw provider uses /sdl- while retaining /GS. The native routine has
no cookie. The other focused providers retain their prior profiles.

The direct-return helper yielded the right frame and 273-byte length but
swapped the outgoing push and reload, so it was not accepted. All five call
roles and three HIGHLOW fields pass independent replay, including the actual
linked AnimationPoolOwner::draw body. Shifted draw and pi symbols fail.
Ordinary COFF canonical acceptance remains separate. Evidence:
`.analysis/gptweb-bullet-draw/`.
