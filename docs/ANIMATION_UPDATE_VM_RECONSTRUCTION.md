# Animation::update — 39,470-byte VM Boss source reconstruction

## 2026-12-04 opcode 2/3 function-owned control-flow recovery

The active source remains the single large `Animation::update` body at
`0x0042B5D0` (39,470 raw bytes). This pass focused only on the shared opcode
2/3 scan path. It did not move to another function.

The first comparison mistake was treating the byte interval between adjacent
switch entries as wholly owned by the function. Ghidra's attested function
membership reports no containing function for `0x0042DE06` or `0x0042DF6F`,
although a raw linear sweep decodes each location as a short jump. The owned
case-2 ranges are therefore `[0x0042DDB3,0x0042DE06)`,
`[0x0042DE0B,0x0042DF6F)`, and `[0x0042DF71,0x0042E02E)`. The two excluded
holes are 5 and 2 bytes; they were not copied into C++ as padding or assembly.
The next owned blocks at `0x0042DE0B`, `0x0042DF71`, `0x0042DF76`, and
`0x0042DF8E` remain part of the native function.

The case-2 source now expresses the native branch polarity and fallthrough:
when `scan_instruction->opcode != 5`, a null `local_f0` checks opcode 3,
performs the Timer decrement and jumps to the shared epilogue, or returns to
the dispatch loop; a non-null `local_f0` restores the saved instruction and
continues into the `set_from_current` block. The `else` spelling was tested
and rejected because it emits an extra two-byte jump in the owned stream.
The final form, plus `base.flags.bits_02.bit_10 = 1`, makes MSVC emit the
original byte-register `mov/or/store` rather than an integer-promoted
`movzx/or/store` sequence.

The pinned `/Od /Ob0 /fp:precise` build now matches the native-owned opcode-2
stream at **628 bytes / 127 instruction heads** after normalizing only EBP
local displacements and external call relocation targets. Opcode 3 matches
at **27 bytes / 5 instruction heads**. The focused probe checks the complete
normalized instruction streams, branch destinations, and instruction sizes;
it also retains the existing checks for all 505 E8 targets and their order.
The probe is `scripts/repo-python scripts/probe-animation-update39470.py`.

Current whole-function candidate metrics are **40,184B contribution**
(**39,544B code + 640B switch table**), **8,558 code instructions**, frame
`0x808`, 505 E8 calls, and 214 DIR32 relocations (161 local-label and 53
external). All **505/505** call-target positions remain in native order;
physical E8 offsets match **14/505** with **38,248B** aggregate offset
distance. The native frame is `0x804`, so the candidate is now four bytes
larger. The raw code-length delta is +74B and the candidate has one fewer
instruction head than native; the original function has non-owned holes and 55
HIGHLOW fields that still need separate ownership analysis. The parent remains
**NONEXACT**.

The compiler-debugging method follows the stronger cross-game examples in
th075, th09, and th10: pin the compiler profile, change one semantic source
shape at a time, inspect the full owned instruction stream, and retain failed
experiments as evidence under `.analysis/`. At this earlier checkpoint the
remaining four-byte frame and 74-byte code deltas were still open; subsequent
same-function progress is recorded below. Do not add dummy locals, padding,
or assembly to force the frame size.

## 2026-12-05 opcode 0x4F selector/lifetime interaction and exact frame recovery

A controlled two-factor MSVC experiment isolated the remaining 16-byte frame
delta. In opcode 0x4F, moving the `local_630` interpolation-owner address
before operand conversion alone leaves the frame at `0x818`; changing the
integer and three float selectors to helper-first alone leaves it at `0x814`.
Combining those two source-shape changes produces the native **`0x804`** frame.
This is a non-linear stack-colouring/lifetime interaction, not a shared-owner
rewrite: the existing duration, tangent-start, tangent-end, and mode owner
locals remain separate. `local_630` is only the early end/timer owner.

With the frame aligned, three `set_end(const Vector3&)` sites now bind their
reference arguments to natural constructor prvalues: 0x4F, 0x52, and 0x5C.
The 0x4F selector paths are helper-first and preserve the native branch
profile. These are ordinary C++ expressions; no dummy objects, padding, or
assembly are involved.

The focused candidate now measures **40,144B contribution** (**39,504B code
+ 640B dispatch table**), **8,548 instruction heads**, **505 E8 calls**, and
frame **0x804**, exactly matching the native frame. All 505 call targets stay
in native order and all 72 native call-boundary NOPs remain present. The
candidate has **14/505** physical call offsets matching and aggregate absolute
call-offset distance **15,832B**. Code is **+34B** versus native and the
candidate has 11 fewer instruction heads, so the Boss is still NONEXACT.

The focused blocks now read:

| Opcode | Native | Candidate | Additional evidence |
|---|---:|---:|---|
| 0x4F | 707B / 153 heads / 13 calls | 625B / 139 / 13 | Branch profile 4 JE, 1 JNE, 6 JMP; all 5 call NOPs |
| 0x52 | 668B / 141 heads / 12 calls | 662B / 140 / 12 | All 2 call NOPs |
| 0x5C | 1,348B / 281 heads / 21 calls | 1,343B / 280 / 21 | Branch profile 10 JE, 1 JNE, 12 JMP; all 5 call NOPs |

The shorter 0x4F body comes from the earlier owner-address lifetime and the
selector/temporary source shape; it is not a replacement of the interpolation
operations. The 0x52/0x5C reductions come from using the constructor result as
the `const Vector3&` argument instead of retaining a named `Vector3` local.
The 0x69 and 0x53 source blocks were held at the committed baseline during
this isolation and are not part of the frame result.

## 2026-12-05 opcode 0x63/0x64 const-reference temporaries and child-spawn locals

The native `Interpolation<T>::set_end` takes `const T&`. The previous source
materialized named `float` lvalues (`local_2a0` and `local_2a8`) before calling
it, while the native code binds the setter reference to a temporary produced
by the conditional operand expression. Passing that conditional expression
directly now lets C++ materialize the reference-bound temporary naturally.
The 0x63 integer selector was also reversed to helper-first with a JE-to-raw
edge, matching the native branch layout.

This one source-shape correction moves the two `Color3` pairs onto their
native CodeView homes: case 0x50 uses current/target at `-0x6C/-0x68`, and
case 0x55 uses `-0x74/-0x70`. Before the change, both pairs were eight bytes
lower because the named interpolation-result locals occupied the shallow
slots. The 0x63 and 0x64 blocks are now **460B / 99 heads / 9 calls** each,
versus native **461B / 99 / 9**; all six call-boundary NOPs remain present.
The remaining one-byte delta is in the compiler's register/encoding choices,
not a missing instruction head or call.

The child-spawn source now also preserves the observed pointer lifetimes.
Case 0x77 has distinct parent and resolved-child pointers; the parent crosses
`spawn_child`, and the resolved child performs the two ordered coordinate
writes. Its block is **421B / 89 heads / 6 calls**, with call offsets
`[6,111,179,187,245,354]`, matching the native block extent and call sites.
Case 0x7C saves a separate parent pointer before operand conversion and uses
the resolved child for its vector writes. It is likewise **421B / 89 heads /
6 calls**, with the same six native call offsets. The prior direct-`this`
version was 415B / 87 heads; restoring the parent store/reload adds the two
missing native instruction heads.

CodeView now places the 0x7C handle at `-0x7C`, matching native. The 0x77 and
0x78 handle homes remain swapped relative to native (`-0x80/-0x78` in the
candidate versus `-0x78/-0x80` in native); the remaining local-slot coloring
is still under investigation. The two 0x7C `movss` register/index forms also
remain different even though block size, head count, and call offsets match.

The focused Boss probe passes: **40,236B contribution** (**39,596B code +
640B switch table**), **8,564 code instructions**, **505 E8 calls**, **214
DIR32 relocations**, and frame **0x818** versus native **0x804**. All 505 call
targets remain in native order and all 72 native call-boundary NOPs are
present. Only **14/505** physical call offsets match; aggregate absolute
call-offset distance is **51,205B**. The code-length delta is now **+126B**.
The parent remains **NONEXACT**; these block-level recoveries do not imply
whole-function exactness.

## 2026-12-05 opcode 0x77/0x78 handle return-slot ordering

The remaining three child-spawn handle homes are not yet in native order.
The candidate CodeView records for the three `local_handle` objects, in source
order 0x77/0x7C/0x78, are `-0x80/-0x7C/-0x78`; the native call sites use
`-0x78/-0x7C/-0x80`. The middle 0x7C slot is correct, while the outer two
homes are exchanged. This is a stack-slot assignment issue, not a missing
handle call: all three spawn/resolve call sequences are still present.

Shortening the lexical lifetime of the 0x77 handle to just spawn/resolve,
shortening the 0x78 handle in the same way, and moving the 0x77 coordinate
scalars outside the handle scope did not change the 421B/89-head 0x77 block
or the 444B/97-head 0x78 block. Calling `.resolve()` directly on the 0x78
spawn prvalue instead materializes a separate hidden return temporary at
`-0x7D0` and grows the block to **446B / 97 heads**; that variant is rejected.
These results rule out the simplest lexical-scope and direct-prvalue fixes for
the 0x77/0x78 slot permutation. Continue with CodeView scope/lifetime and C2
stack-slot assignment evidence; do not introduce unions, volatile objects,
dummy storage, or forced register/stack hints.

## 2026-12-05 dispatch-index lifetime and instruction scope

The `local_e0` dispatch index had a much longer C++ scope than its actual
purpose. It was declared beside the VM script locals, then used only for the
opcode-plus-one bounds check and dispatch-table lookup. Because the shared
`LAB_0042de0b` jump target lives later in the same enclosing switch, CodeView
showed the local spanning the whole switch. The source now evaluates the
signed `instruction->opcode + 1` expression directly at both uses. This keeps
opcode `-1` at sentinel index zero while removing the cross-switch stack slot.

The `AnmInstruction* instruction` declaration also moved from function scope
into the timer/VM dispatch block, before the `base.field_438` early branch.
That block contains both the early `goto LAB_0042de0b` and the regular script
fetch, so the jump remains within the pointer's lexical lifetime. CodeView
moves `instruction` from `-0x104` to `-0xFC` and `initial_clock_value` from
`-0x128` to `-0x11C`; the `slowdown` home moves from `-0x7B8` to `-0x5BC`.
These are observed local-home changes, not claims that the locals now match
the native addresses exactly.

The focused Boss probe now reports **40,228B contribution** (**39,588B code
+ 640B switch table**), **8,564 code instructions**, frame **0x814**, 505 E8
calls, and 214 DIR32 relocations. Compared with the preceding 40,236B / 0x818
candidate, the direct dispatch expression removes **8 code bytes** and the
four-byte local's frame pressure; the remaining frame is 16 bytes above the
native `0x804`. All **505/505** call-target sequence positions still match,
and all 72 native call-boundary NOP ordinals remain present. Physical E8
positions remain **14/505**, with aggregate absolute offset distance reduced
from **51,205B** to **46,966B** at this checkpoint, before the later 0x53/0x69
operand-branch ordering corrections. The code-length delta is **+118B**.

Opcode `0x71` remains 348B / 77 heads / 4 calls, with its four native call
offsets intact. The 0x77/0x7C/0x78 handle homes remain `-0x80/-0x7C/-0x78`
versus native `-0x78/-0x7C/-0x80`; this change does not claim to solve that
separate stack-slot permutation. The parent remains **NONEXACT**. Only the
focused Boss probe was run; no whole-project cold replay was used.


### Rejected stack-slot controls

Several natural declaration-only controls did not move the remaining frame or
pointer homes under the same pinned `/Od /Ob0 /Zi` x86 profile:

- Changing `slowdown` from `const float` to `float`, `auto`, `const auto`, or a
declare-then-assign form kept the frame at `0x814` and the CodeView home at
`-0x5BC`.
- Reordering the `0x72`/`0x77` parent and file-pointer declarations without
reordering their assignments kept their homes at `-0x7B4/-0x7B0` and
`-0x7BC/-0x7B8`, respectively.
- Hoisting those pointer declarations to the dispatch scope, or making the
pointer variables `const`, preserved the same homes and the 146B/34-head/3-call
`0x72` and 421B/89-head/6-call `0x77` blocks. The three handle homes also
remained `-0x80/-0x7C/-0x78`.

Moving the `0x77` parent assignment ahead of `previous_file_437470()` was also
rejected: it moved the first call from native offset `+0x06` to `+0x3C`.
These controls narrow the remaining slot mismatch to more than simple pointer
constness, declaration order, or scope hoisting.


## 2026-12-05 helper-first interpolation operand branches

Two further source-order corrections preserve natural C++ while reproducing
native MSVC branch polarity. In opcode `0x53`, the duration conditional now
passes the helper-first integer expression directly to `set_duration`, and the
Angle end conditional is passed directly to `set_end`. The focused probe
confirms both native `JE` branches; the block is **512B / 114 heads / 13 calls**
versus native **513B / 114 / 13**, with local E8 offset distance **19B**.

In opcode `0x69`, the first integer operand selector is now helper-first:
`operand_flags & 1` true calls `integer_value`, while the false branch reads the
raw operand. This matches native branch polarity. Its first helper call moves
from candidate `+0x53` to `+0x39`, one byte before native `+0x3A`. The first
11 call sites are now within 0–2 bytes of native; the final two remain 11 bytes
early. The case remains **619B / 134 heads / 13 calls** versus native
**630B / 136 / 13**, with local E8 offset distance **34B**. All four native
call-boundary NOP ordinals remain present; the constructor call has no extra
NOP.

The combined focused Boss probe still reports **40,228B contribution**
(**39,588B code + 640B table**), **8,564 instructions**, frame **0x814**, 505
E8 calls, and 214 DIR32 relocations. All **505/505** call-target positions and
all **72/72** native call-boundary NOP ordinals match. Physical E8 offsets are
**14/505** and aggregate absolute offset distance is now **46,725B** (down from
46,966B at the dispatch-index checkpoint). Code-length delta remains **+118B**.
The parent remains **NONEXACT**; no whole-project cold replay was run.

A separate pre-prvalue LTCG control compiled the Boss plus the actual
`AnimationHandle::resolve` and `AnimationFile::spawn_child` definitions with
`/GL /Od /Ob0`, then linked that three-object closure through `/LTCG`. The
link used `/FORCE:UNRESOLVED` for the remaining unrelated dependencies, so
this is a focused compiler experiment, not a candidate game image. LTCG kept
the direct `spawn_child` and `resolve` calls, but that earlier source variant
remained at frame `0x808` with 0x77/0x7C return homes `-0x88` and `-0x84`. Thus
merely making those two helper bodies visible to LTCG did not recover the
native homes; the later prvalue/pointer-lifetime changes above are independent
source-shape improvements. This does not rule out other whole-program inputs
or a compiler-profile difference.

An explicit `std::destroy_at(&local_handle)` control was also rejected. It
emits additional destruction work and expands the focused 0x7C block rather
than recovering the native temporary layout. No volatile or artificial
lifetime-ending operation is part of the maintained source.

## 2026-12-04 opcode 0x64 interpolation temporary types

The next per-opcode frontier was case 0x64 (native 0x0042FDA4), whose
interpolation path was 6 bytes and five instruction heads shorter than the
original. Ghidra's local-use evidence shows that the two zero tangent values
are address-taken floating-point temporaries passed to the interpolation
setters. The source had represented their storage as uint32_t and
reinterpreted it as float; this made MSVC use integer immediate stores.
They are now direct `0.0f` arguments to the reference-taking setters, which
materializes the two real float temporaries without named scalar copies. The
compiler consequently emits both native `xorps xmm0,xmm0` / `movss
[ebp-...],xmm0` pairs.

The integer and float operand branches put the flagged conversion path first
and let the raw operand path fall through, matching the native JE-to-raw
shape. Six nonvolatile receiver locals model the native duration,
tangent-start, tangent-end, mode, start, and end setter calls. Five void setter
calls now each have their own real C++ block scope. MSVC consequently emits
the five native post-call NOPs naturally; `reset_timer` contributes the sixth.
The current block is **435B/97 heads/9 calls** versus native **461B/99/9**.
Both native-form SSE zero stores and all six call-boundary NOPs remain; the
shorter direct-reference lifetimes remove two heads and 26 bytes.

The focused probe pins these receiver lifetimes, float-zero SSE forms, and case-100 extent
alongside the opcode-2/3 owned instruction streams. At this checkpoint, after
the case-0x33 comparison repair and case-0x54 pointer-lifetime recovery but
before the later child-handle parent-pointer reuse, whole-function metrics
were 40,144B contribution (39,504B code + 640B switch table), 8,541 code
instructions, frame 0x7FC, 505 E8 calls, and 214 DIR32 relocations. All
505/505 call-target positions remained in native order; physical E8 offsets
were 26/505 with 16,400B aggregate offset distance. The raw code-length delta
was +34B and the frame was 8 bytes below native 0x804. The parent remained
NONEXACT.

## 2026-12-04 opcode 0x33 comparison/skip control flow

The condition branch in opcode 0x33 was previously optimized out because its
`break` flowed into the true/shared branch. The first repair restored the
`COMISS` / `JB` and all 17 calls, but an explicit true/false pair generated two
extra instruction heads. The source now expresses the false edge as the
complemented predicate `if (!(local_550 <= local_54c)) goto LAB_00434dad;`;
the true edge falls through to `LAB_00434d6a`. This preserves the unordered
(NaN) case as false while letting MSVC emit the opposite-direction `JAE`
conditional edge and eliminate the redundant unconditional jump. The owned
block is now **862B / 200 heads / 17 calls**, versus **859B / 200 / 17** in
native. The head count matches exactly; three bytes and the conditional-branch
direction remain different. Restoring the discarded child-spawn parent-pointer
lifetimes changes the global stack allocation and returns this block to the
862-byte variant.

## 2026-12-04 opcode 0x54 owner-pointer lifetime

The native case-0x54 path stores the address of `base.vector_50` in a local
pointer before reading the remaining operands, then reloads that pointer for
the helper call. The candidate had passed the member reference directly,
allowing MSVC to recompute the address at the call site and omit the pointer
spill/reload. A real `Vector2* local_6b0 = &base.vector_50` local now restores
the native storage lifetime; the helper receives `*local_6b0`. The focused
block moves from **389B / 86 heads** to **401B / 88 heads**, with all five
calls retained, against **402B / 89 heads** in the native block. One byte and
one instruction head remain different. The same native pointer-lifetime pattern
has now also been recovered in opcodes `0x66` and `0x6B`; all three vector-owner
cases are within one byte and one instruction head of their native extents.

## 2026-12-04 opcode 0x66/0x6B owner-pointer lifetimes

The native decompilation independently identifies `local_6c0 = this + 0x68`
and `local_6b8 = this + 0x58` before the byte and integer operand reads. The
candidate had passed `base.vector_68` and `base.vector_58` directly, omitting
the two pointer locals. Both branches now materialize natural `Vector2*`
locals and pass their dereferenced owners to the existing typed helpers.
Each case now compiles to **401B / 88 heads / 5 calls**, versus **402B / 89
heads / 5 calls** in native. Together with case `0x54`, the three owner
pointer lifetimes are recovered without synthetic storage or padding.

At the checkpoint immediately after the 0x54 owner-pointer recovery, before
the later 0x24/0x53/0x69/0x63/0x64 work, the focused whole-function result
was **40,228B contribution** (39,588B code + 640B switch table), 8,555 heads,
frame `0x814`, 505/505 call-target order, and 14/505 physical call sites with
51,987B aggregate offset distance. This is a historical checkpoint, not the
current candidate metric.

## 2026-12-04 opcode 0x24 float-argument pointer lifetimes

Opcode `0x24` obtains two writable operand pointers from
`Animation::float_argument`. The native code stores the operand-1 result in
`local_748`, then the operand-0 result in `local_74c`, and passes those named
pointers to `polar_components`. The source now preserves that order instead
of embedding both helper calls in the argument list. The block remains
**327B/75 heads/5 calls**, matching native extent and call count, and its
normalized instruction alignment improves to **73/75 heads**. Whole-function
metrics are unchanged; this is a source-lifetime and evaluation-order recovery.

## 2026-12-04 opcode 0x53 duration receiver-pointer lifetime

Opcode `0x53` (decimal case 83) now materializes its `interpolation_1b4`
duration owner pointer before the flagged integer-operand selector, matching
the native `this + 0x1B4` store at the start of the block. The typed setter
uses that saved pointer rather than recomputing the member address after
operand conversion. The block is **512B/114 heads/13 calls** versus native
**513B/114/13**. This one-byte local difference also changes global stack-slot
allocation: the whole function shrinks by four bytes and the call-site offset
distance improves by 266 bytes, although opcode `0x33` loses one instruction
head in the same compile.

## 2026-12-04 opcode 0x69 interpolation_8c receiver-pointer lifetimes

Opcode `0x69` materializes the seven `interpolation_8c` owner pointers for
duration, tangent-start, tangent-end, mode, both conditional start setters,
and the end setter. The conditional start receivers are now naturally typed
as `Motion*` at the interpolation's offset-zero `start` subobject, avoiding
the previous duplicate receiver spill/reload. The end owner is saved after
`polar()` and immediately before `set_end`. The block is now **620B/135
heads/13 calls** versus native **630B/136/13**. Its normalized instruction
alignment is 64/136; the whole-function code and frame improve despite this
local normalized-alignment tradeoff. No synthetic NOPs or padding are added.

## 2026-12-04 opcode 0x52 interpolation setter scopes

The native block has two call-followed-by-NOP boundaries: the `Motion::set_position`
receiver at the interpolation start, and the `set_end` call after construction
of the local end `Vector3`. The four operand selectors now express the flagged conversion case first,
so MSVC emits the native helper-fallthrough / JE-to-raw layout for duration
and all three float components. The mode and start setters use separate
receiver locals in native statement order; the end receiver is materialized
after the start call. The local end `Vector3` construction and `set_end` call
share a second scope, so the constructor does not acquire an extra NOP while
the setter naturally gets the native one.

Both native call-boundary NOPs are now reproduced without assembly or padding.
The block is **668B/141 heads/12 calls**, exactly matching native
**668B/141/12**. Local extent, head count, call count, branch polarity, and the
two NOP positions are exact.

## 2026-12-04 opcode 0x63 interpolation receiver-pointer lifetimes

Opcode `0x63` (decimal case 99) has the same receiver-lifetime pattern as
`0x64`: the native code materializes six separate pointers to
`base.interpolation_320` around the duration, tangent-start, tangent-end,
mode, start, and end setter calls. The source now models all six owners as
natural `auto*` locals in the native statement order. The tangent setters receive direct `0.0f` arguments, so MSVC emits the
native `xorps xmm0,xmm0` / `movss [ebp-...],xmm0` temporaries rather than
integer immediate stores. The converted end operand is passed directly to
`set_end`, avoiding a redundant second float local.

Five void setter calls now each have their own real C++ block scope. This
reproduces the five native post-call NOPs through MSVC's ordinary scope-boundary
code generation; `reset_timer` supplies the sixth. The candidate has the same
six call-followed-by-NOP sites as native and measures **435B/97 heads/9 calls**
versus native **461B/99/9**. The six receiver-pointer stores and both SSE zero
stores are retained. Direct scalar lifetimes remove 26 bytes and two heads;
no NOPs or padding are inserted manually.

## 2026-12-04 opcode 0x64 receiver-pointer lifetimes

The native case 0x64 saves a separate receiver pointer for duration,
tangent-start, tangent-end, mode, start, and end. The candidate had used only
the duration pointer and computed the other receivers at their setter call
sites, moving those address calculations after the float stores/conversion.
The source now materializes six ordinary, nonvolatile pointer locals at the
corresponding statement boundaries and invokes each setter through its own
receiver. Five void setter calls are enclosed in genuine C++ block scopes, so
MSVC emits the five native call-boundary NOPs without assembly or padding. The
candidate case is **435B/97 heads/9 calls** versus **461B/99/9** in native;
all six native call-followed-by-NOP sites, both native-form `XORPS` / `MOVSS`
zero stores and all nine calls are retained. The converted end scalar is
passed directly to `set_end`, eliminating its redundant copy; 26 bytes and two
heads are saved, but the parent is not exact.

## 2026-12-04 opcode 0x5C flagged-operand branch polarity

The native block has ten operand selectors whose conversion helper is the
fallthrough path and whose raw-operand path is reached by `JE`. Nine selectors
express the flagged helper case first. The first tangent-start component uses
a conditional expression assigned directly to `local_90.x`; a minimal MSVC
reproducer showed that an `if/else` immediately after two `Vector3` default
constructors emits a spurious NOP, while the conditional expression removes it
and retains the native helper-fallthrough / JE-to-raw layout. The end `Vector3`
construction and setter share a real C++ scope, which naturally emits the
missing post-setter NOP. The candidate and native block both have
**1348B / 281 heads / 21 calls**, with the complete branch profile matching
at **10 JE / 1 JNE / 12 JMP**. All five native call-followed-by-NOP call
ordinals now match, and there is no extra constructor-call NOP. Normalized
instruction alignment improves to 122/281; operand-register and local-slot
differences remain open. The focused probe pins the conditional expression,
other nine selector polarities, branch profile, block extent, instruction
count, call count, and exact call-boundary NOP ordinals.

## 2026-12-04 opcode 0x54/0x6B/0x66 interpolation call scopes

The three Vector2 scale opcodes now express the flagged conversion helper
before the raw-operand fallthrough for both float components and duration.
Each keeps its native owner-pointer local (`vector_50`, `vector_58`, or
`vector_68`) and encloses the final interpolation helper call in a genuine
C++ block scope. MSVC naturally emits the native post-call NOP at call ordinal
4 in each block. All three local blocks now match native at **402B / 89 heads /
5 calls**, including branch profiles and final call-boundary NOP positions.

The focused whole-function candidate grows by four bytes and three instruction
heads relative to the preceding 0x5C checkpoint (one byte/head for each real
call scope plus one byte in the shared comparison layout); the frame remains
`0x814`. This is a measured global layout tradeoff, not padding. The following
0x69 polar-operand recovery removes one instruction head and one candidate-only
call-NOP without changing the contribution size or frame.

## 2026-12-04 opcode 0x50 Color3 argument evaluation order

The two extra call-boundary NOPs in opcode `0x50` followed the current-color
and target-color `Color3` constructors. The source now passes the three
conditional integer conversions directly as the `Color3 target_color`
constructor arguments. Under the pinned MSVC x86 compiler, the right-to-left
argument evaluation invokes operand 4, operand 3, then operand 2, matching the
native helper-call order and native helper-fallthrough / JE-to-raw branches.
The byte-valued operand selector `local_670` is materialized after the target
`Color3` constructor and before duration conversion, matching the native store
lifetime.

The entire `0x50` block now matches native at **452B / 108 heads / 7 calls**;
all seven call sites are at native block-relative offsets, and the only
call-followed-by-NOP is the native final interpolation call. Both constructor
call-NOPs are gone. Normalized instruction alignment remains 35/108, so this
is local extent/call-layout parity, not instruction-stream exactness. The
whole-function contribution drops by four bytes, instruction heads by three,
and aggregate call-offset distance improves by 854B, with the frame unchanged
at `0x814`.

## 2026-12-04 opcode 0x55 secondary Color3 argument evaluation order

Opcode `0x55` has the same Color3/operand protocol as `0x50`, but targets the
secondary RGB channel. Its three conditional integer conversions now feed the
`Color3 target_color` constructor directly, with MSVC x86 evaluating operand 4,
then operand 3, then operand 2. The byte selector `local_678` is stored after
the target-color construction, and duration conversion follows that store.
This preserves the native call sequence and helper-fallthrough / JE-to-raw
branch polarity.

The `0x55` block now matches native at **452B / 108 heads / 7 calls**. Both
constructor-call NOPs are gone; the only call-followed-by-NOP is the final
native interpolation call. The whole-function code size and frame remain
unchanged at **39,600B / 0x814**, while instruction heads fall from 8,568 to
**8,567** and aggregate call-offset distance improves from 54,190B to
**53,356B**.

## 2026-12-04 opcode 0x9E geometry-allocation result store

Opcode `0x9E` reads the same integer operand twice: first to size the geometry
allocation, then to populate `base.variables.field_00`. The first conversion
remains a helper-first conditional and completes before `allocate_geometry`.
After the allocation, the second conversion now assigns directly to
`base.variables.field_00` through a conditional expression instead of
materializing `local_2b4` and copying it afterward. MSVC emits the native
helper-fallthrough / JE-to-raw branch without the extra NOP after the allocation
call.

The block is **209B / 46 heads / 3 calls** versus native **211B / 47 / 3**.
The whole-function contribution and frame remain **40,240B / 0x814**; code
heads fall from 8,567 to 8,566 and aggregate call-offset distance improves
from 53,356B to 53,070B. The following 0x9F direct member assignment reduces
the contribution to **40,236B**, code to **39,596B**, heads to **8,564**, and
the aggregate call-offset distance to **52,808B**. All **72/72** native
call-boundary NOPs remain present; the following 0x25 recovery removes the
last candidate-only call-NOP.

## 2026-12-04 opcode 0x9F fixed-size geometry result store

Opcode `0x9F` allocates a fixed-size geometry block, then converts one float
operand and stores it in `base.variables.field_10`. The converted value is now
assigned directly to that member through a conditional expression rather than
being staged in `local_2b8`. This keeps the `allocate_geometry(0x54)` call
before the conversion, gives the native helper-fallthrough / JE-to-raw branch
layout, and removes the candidate-only NOP after allocation.

The block now matches native at **141B / 28 heads / 2 calls**. Whole-function
contribution drops by four bytes and two instruction heads, the frame remains
`0x814`, and aggregate call-offset distance improves from 53,070B to
**52,808B**. All **72/72** native call-boundary NOP ordinals are present; the
following 0x25 change removes the final candidate-only call-NOP.

## 2026-12-04 opcode 0x25 polar radius operand lifetimes

Opcode `0x25` constructs its output `Vector3` before converting the inner and
outer radius operands. The source now assigns each conditional conversion
directly to its final scalar (`local_4f0` and `sampled_outer_radius`) rather
than routing through `local_4e8` / `local_4ec` temporaries. This retains the
native operand-helper call order and lets MSVC emit the first conversion
without an extra NOP after the `Vector3` constructor.

The block now matches native at **463B / 94 heads / 8 calls**, including all
call offsets. The final candidate-only call-NOP is gone: the whole-function
census has all **72/72** native call-followed-by-NOP ordinals and **zero extra
call-NOPs**. The full 505-call target order remains exact. The Boss remains
NONEXACT because code length, relocation ownership and physical call-site
positions still differ.

## 2026-12-04 opcode 0x69 ordered polar-operand expressions

The extra candidate call-boundary NOP after the `Vector3 local_b4` default
constructor came from the first `if/else` selector immediately following that
constructor. A single conditional expression removed the NOP but changed the
branch layout and enlarged the whole-function frame. The successful shape
passes both conditional operand expressions directly to `polar()`:

- operand 3's `float_value` conditional is the final argument and MSVC evaluates
  it first on x86;
- operand 2's `float_value` conditional is evaluated second;
- the `polar()` call, end-owner store, and reset retain their native call order.

This reproduces the native helper-call order and branch polarity while removing
the constructor's extra call-NOP. Case `0x69` is now **619B / 134 heads / 13
calls** versus native **630B / 136 / 13**; its four native call-boundary NOP
ordinals are all present and the constructor call has no following NOP. The
whole-function contribution and frame remain **40,244B / 0x814**, while code
heads fall from 8,572 to **8,571** and aggregate call-offset distance improves
from 55,445B to 55,044B after 0x69, then 54,190B after 0x50 and
53,356B after 0x55, then **53,070B** after 0x9E. The global call/NOP census
still contains all **72/72** native sites, with two candidate-only call-NOPs
remaining.
Normalized case alignment is 68/136; the block is improved but not exact.

## 2026-12-04 opcode 0x4F/0x52 named Vector3 end objects

The native case 0x4F and 0x52 tails construct a Vector3 temporary and then
re-address that stack object for the interpolation setter. The candidate keeps
named `Vector3 local_end` objects and materializes their receiver pointers
before the operand conversions. Case 0x4F now encloses the local end-Vector3 construction and its setter in
one real scope. MSVC naturally emits the native end-setter NOP; the block is
**707B/153 heads/13 calls**, exactly matching native. All five native
call-followed-by-NOP sites in this block are present. Case 0x52 uses native
helper-fallthrough / JE-to-raw polarity for all four operand selectors and
keeps separate mode/start/end receiver lifetimes. Its two genuine setter
scopes reproduce both native call-boundary NOPs, and the block is
**668B/141 heads/12 calls**, exactly matching native.


## 2026-12-04 opcode 0x72-0x78/0x7A/0x7C child/effect parent-pointer lifetimes

The native decompilation stores a parent `Animation*` separately from the
previous-file pointer in all five discarded child-spawn cases `0x72` through
`0x76`. The source materializes the corresponding `local_780`, `local_5a0`,
`local_598`, `local_5a8`, and `local_5bc` pointers immediately after the
previous-file lookup and passes those values to the typed spawn helpers. Each
of the five blocks matches native extent, instruction-head count, and call
count: **146B/34 heads/3 calls** apiece. Opcode `0x7A` also saves the parent
pointer separately from the `EffectInfo*` before operand conversion; its
`spawn_effect` block matches native at **150B/36 heads/3 calls**.

The `0x77` writeback path keeps one `Animation* local_568` alive as the parent
receiver for `spawn_child`, then reuses that same local for the resolved child
pointer before the ordered x/y writebacks. The float helper branches use
volatile operand lvalues: under the pinned MSVC `/Od` build this reserves the
float argument slot before the operand load, matching native helper-first call
setup. Its block is **427B/89 heads/6 calls** versus native **421B/89/6**;
the four conditional branches use native `JE` polarity, while the six call
offsets are `[6, 111, 182, 193, 251, 360]` versus native
`[6, 111, 179, 187, 245, 354]`.

The neighboring `0x7C` path now passes `this` directly as the spawn parent
instead of storing a separate `local_58c`. It uses the same helper-first float
selectors and measures **415B/87 heads/6 calls** versus native **421B/89/6**.
Together the two writeback blocks occupy **842B** like native, with two fewer
instruction heads. Opcode `0x78` remains exact at **444B/97/8**.

## 2026-12-04 opcode 0x63/0x64 direct setter scalar lifetimes

Both interpolation paths now pass their converted end scalar directly to the
reference-taking `set_end` method rather than copying it through a second
float local. Their tangent setters receive direct `0.0f` arguments, which
retains the native two `XORPS` / `MOVSS` zero temporaries. Six receiver-pointer
lifetimes and all six call-followed-by-NOP sites per block remain intact.
Cases `0x63` and `0x64` now each measure **435B/97 heads/9 calls** versus
native **461B/99/9**. These are natural C++ lifetime changes, not padding or
hand-authored instructions; each saves 26 bytes and two heads while preserving
the complete call/NOP boundary profile.

This paired-spawn and interpolation-lifetime pass reduces the whole-function
contribution by **40B** to **40,184B**, code to **39,544B**, and instruction
heads by four to **8,558**. The frame shrinks by eight bytes to `0x808`, leaving
four bytes above native `0x804`; aggregate call-offset distance improves by
**7,820B** to **38,248B**. The function remains NONEXACT.

## 2026-11-28 math-adapter identity correction

Independent complete CRT sections establish that opcodes `0x20`, `0x21` and
`0x22` call tangent, acos and atan. Earlier sqrt/asin/acos labels were wrong;
the maintained names, source bodies and canonical bindings are now corrected.
See [the complete origin review](CRT_X87_CONTROL_TANGENT_ORIGIN_REVIEW.md).
The VM compiled before/after with the same locked profile: all 39,764 bytes of
its complete contribution and all four runtime sections agree after exactly
three external-name substitutions. The 505-call original target multiset is
retained. The VM remains NONEXACT. The focused candidate below is unchanged;
later narrative sections preserve earlier source checkpoints.

## 2026-12-04 opcode 0x47 branch/call-order recovery

Opcode `0x47` was isolated and compared instruction-by-instruction against
its native block at `0x0042C24F..0x0042C5E7`. The four operand selectors now
put the flagged `integer_value` path first and let the raw operand path fall
through, reproducing the native `JE`-to-raw layout. The first two angle tests
are expressed as logical complements (`!(rotation <= -pi/4)` and
`!(pi/4 <= rotation)`) so MSVC emits the original branch destinations and
keeps the sixteen calls in their original sequence. The script callback is
invoked directly through the typed `AnimationScriptCallback` field rather
than through an extra copied local pointer. This removes eight code bytes and
two instruction heads, but also shrinks the frame by four bytes (from `0x7F8`
to `0x7F4`); the resulting frame is 16 bytes below native `0x804` and remains
an explicit open difference. The flag-byte update is explicitly narrowed to
its one-byte owner type.

Under the existing pinned `/Od /Ob0 /fp:precise` MSVC profile, this one-case
source change reduces the complete COFF contribution from **39,764B to
39,748B**, code from **39,124B to 39,108B**, and instruction heads from **8,458
to 8,456**. It uses a `0x7F4` frame (16B below native `0x804`), 505 E8 calls, 214 DIR32 relocations,
and all 505 original call destinations as a multiset. The ordered call-target
sequence now matches at **269/505** positions (up from 263/505), and opcode
`0x47`'s sixteen calls match the native sequence **16/16**. Physical E8 sites
are **14/505**, with **52,445B** aggregate offset distance; this is an ordering
and code-size improvement, not an exactness claim. The current source remains
NONEXACT: the 39,470B native code body, 55 HIGHLOW sites, absolute-data roles,
and the remaining ordinary instruction bytes have not been reconciled.

The focused probe now pins the new contribution extent, code extent,
instruction count, 269-position call-order frontier, physical E8-site count,
aggregate offset distance, and the complete opcode-0x47 call subsequence.

## 2026-12-04 opcode 2/3 shared Timer-label placement

The next call-order frontier was traced to the shared opcode-2/3 path. Native
code places the `Timer::operator--` edge (`0x0042DF46`) after the scan's
`instruction->opcode == 3` test and before the `Timer::set_from_current` block
at `0x0042DF8E`. The previous C++ kept the decrement label at function end and
placed the `set_from_current` block earlier in its case body, so MSVC emitted
the same calls in a different physical order. Both labels now live inside the
case-3 scan region in native order: the opcode-5 paths branch forward to the
`set_from_current` block, while the opcode-3 path branches to the decrement
edge and then the shared epilogue.

The focused candidate now has **39,744B contribution** (**39,104B code +
640B switch table**), **8,460 code instructions**, frame `0x7F4`, 505 E8 calls,
and the same 214 DIR32 relocations. The complete call-target sequence matches
at **476/505 positions**, up from 269/505; the full opcode-2/3 call subsequence
(indices 130–154) now matches **25/25**, including the Timer decrement,
Timer-current copy, integer Timer assignment, and interpolation setters. The
opcode-0x47 sixteen-call subsequence remains 16/16. Physical E8 sites remain
14/505 and aggregate offset distance improves to **45,234B**. This is genuine
C++ label/control-flow layout recovery, not assembly or padding. The remaining
call-order differences begin after this shared Timer/scan region; the parent
remains NONEXACT.

## 2026-12-04 opcode 0x69 Vector3 lifetime order

Opcode `0x69` constructs a temporary `Vector3` as the output of its polar
conversion. Its declaration previously sat with the case's scalar locals, so
MSVC emitted the real 46-byte `Vector3::Vector3` call before integer operand
conversion and all interpolation setup. Native code constructs this object
only after setting duration, both tangents, interpolation mode and the start
position. Moving the typed object declaration to that semantic point restores
the native constructor call position without changing the data flow or adding
any synthetic instruction.

The complete opcode-`0x69` call subsequence (indices 155–170) now matches
**16/16**. The global call-target sequence advances from 476/505 to
**483/505**. The contribution remains **39,744B** (39,104B code + 640B switch
table), with 8,460 code instructions, frame `0x7F4`, 505 E8 calls and 214
DIR32 relocations. Physical E8 sites remain 14/505; aggregate offset distance
is 45,482B, 248B higher than the preceding checkpoint, so this is explicitly a
call-order/lifetime improvement rather than a physical-site convergence win.
The opcode-0x47 and opcode-2/3 subsequences remain 16/16 and 25/25. The parent
remains NONEXACT.

## 2026-12-04 opcode 0x50 Color3 argument lifetimes

Opcode `0x50` calls the native primary-RGB interpolation helper with a current
color and a target color. The old expression constructed both `Color3`
arguments only after reading all four integer operands. Native code instead
constructs the current color first, reads operands 4/3/2, constructs the target
color, and only then converts operand 0. Two named, naturally scoped `Color3`
objects now express that exact evaluation order. This also gives MSVC the same
constructor/call order as the original without relying on unspecified function
argument evaluation order for temporary objects.

The seven-call opcode-`0x50` sequence (indices 189–195) now matches **7/7**.
The whole call-target order rises from 483/505 to **485/505**. The candidate
measures **39,736B** (39,096B code + 640B switch table), 8,461 code instruction
heads, frame `0x7F0`, 505 E8 calls and 214 DIR32 relocations. Physical E8 sites
improve to **15/505** and aggregate offset distance to **44,253B**. The frame
is now 20 bytes below native `0x804`; this remains an open compiler-lifetime
difference, not a reason to add unused storage. Opcode 0x47, opcode 2/3 and
opcode 0x69 remain 16/16, 25/25 and 16/16 in native call order. The VM parent
remains NONEXACT.

## 2026-12-04 opcode 0x55 Color3 argument lifetimes

Opcode `0x55` uses the same RGB interpolation protocol as opcode `0x50`, but
updates the secondary color. Its two `Color3` arguments now have explicit
natural lifetimes: the current secondary color is constructed before integer
operand conversion, the target color after operands 4/3/2, and operand 0 is
converted after that constructor. The call then passes the two named values to
the exact typed `interpolate_rgb_438cc0` owner. This restores the native seven-
call subsequence at indices 199–205, **7/7**.

The whole call-target sequence advances from 485/505 to **487/505**. The
candidate is now **39,724B** (39,084B code + 640B switch table), 8,460 code
instruction heads, frame `0x7EC`, 505 E8 calls and 214 DIR32 relocations.
Physical E8 sites are 14/505 and aggregate offset distance is 43,995B. The
frame is 28 bytes below native `0x804`; it remains an open natural-lifetime
and stack-layout issue. Opcodes 0x47, 2/3, 0x69 and 0x50 remain 16/16, 25/25,
16/16 and 7/7 in native call order. The parent remains NONEXACT.

## 2026-12-04 opcode 0x54 Vector2 temporary lifetime

Opcode `0x54` converts two scale operands and passes them as a temporary
`Vector2` to `interpolate_scale_range`. Native code constructs the `Vector2`
after the two `float_value` calls but before converting operand 0 through
`integer_value`. The original inline temporary was evaluated after the other
call argument by MSVC's argument lowering. A named `Vector2 target_scale` now
starts at the exact native lifetime point, and the interpolation call consumes
that object directly.

The three-call subsequence at indices 236–238 now matches **3/3**, raising the
whole call-target order from 487/505 to **489/505**. The candidate is **39,736B**
(39,096B code + 640B switch table), 8,461 code instructions, frame `0x7EC`,
505 E8 calls and 214 DIR32 relocations. Physical call-site matches improve to
15/505 and aggregate E8 offset distance to **43,189B**. The opcode-0x47,
2/3, 0x69, 0x50 and 0x55 native call subsequences remain exact in order. The
remaining paired swaps at opcodes `0x6B` and `0x66` have the same shape and are
being investigated independently. The parent remains NONEXACT.

## 2026-12-04 opcode 0x6B Vector2 temporary lifetime

Opcode `0x6B` updates the secondary scale with the same two-component value
protocol as opcode `0x54`. The `Vector2 target_scale` object now begins after
the two floating operands are read and before the integer duration operand is
converted. Passing the named value to `interpolate_secondary_scale_438db0`
reproduces the native constructor-before-integer-conversion order.

The opcode-`0x6B` subsequence at indices 241–243 now matches **3/3**, taking
the full call-target sequence from 489/505 to **491/505**. The candidate is
**39,740B** (39,100B code + 640B switch table), 8,461 code instructions,
frame `0x7EC`, 505 E8 calls and 214 DIR32 relocations. Physical E8 matches are
14/505 and aggregate offset distance is 43,103B. Opcodes 0x54 and 0x6B now
both reproduce their native Vector2 lifetime order. Opcode `0x66` has the same
remaining two-call swap and is the next isolated experiment. The parent remains
NONEXACT.

## 2026-12-04 opcode 0x66 Vector2 temporary lifetime

Opcode `0x66` updates the UV scale through `interpolate_uv_scale_438e30`.
Like opcodes `0x54` and `0x6B`, its native code constructs a `Vector2` after
the two floating operands and before converting the integer duration operand.
A named `Vector2 target_scale` now establishes that exact object lifetime and
is passed directly to the interpolation owner.

The opcode-`0x66` subsequence at indices 246–248 now matches **3/3**, bringing
the full call-target sequence to **493/505**. The candidate remains **39,740B**
(39,100B code + 640B switch table), 8,461 code instruction heads, 505 E8
calls and 214 DIR32 relocations. Its frame is now `0x7E8`, 28 bytes below the
native `0x804`; physical E8 matches are 15/505, with 43,375B aggregate offset
distance (272B worse than the previous checkpoint). This is a call-order
improvement, not a claim of better call-site convergence. Opcodes 0x54, 0x6B
and 0x66 now all match their native Vector2 constructor/operand/helper order.
The remaining twelve positional mismatches are confined to the final opcode
families around the end of the VM. The parent remains NONEXACT.

## 2026-12-04 opcode 0x28–0x33 shared comparison target placement

The final twelve call-order mismatches were not twelve leaf-call problems.
All six integer/float comparison pairs branch to one shared target at native
`0x00434D6A`. That block performs the integer Timer assignment and restores
`field_28` from operand 2. The C++ label had been nested in opcode `0x28`, so
MSVC physically emitted the shared `Timer::operator=` call before opcodes
`0x29`–`0x33`. The native compiler layout puts the shared target after the
entire comparison switch. The label now sits after the closing switch brace;
opcode `0x28` and all other comparison branches jump to it. This is a genuine
basic-block layout correction, with the same condition and state updates.

This single label move restores the **entire 505/505 call-target sequence**
to native order. The focused candidate is **39,780B contribution** (**39,140B
code + 640B switch table**), **8,469 code instruction heads**, frame `0x7E8`,
505 E8 calls and 214 DIR32 relocations. Physical E8 offsets are 15/505 and
the aggregate offset distance is **41,393B**. The code remains 330 bytes
shorter than the original 39,470B native body; this is not byte-exactness.
The previous opcode-0x47, opcode-2/3, opcode-0x69, Color3 and Vector2 lifetime
corrections remain pinned. The original 55 HIGHLOW fields, ordinary code bytes,
absolute-data roles and the native `0x804` frame are still open; the VM parent
remains NONEXACT.

## 2026-12-04 VM frame-ready fallthrough layout

The first physical call-site divergence occurs immediately after the native
frame gate. Native code emits `cmp esi,eax; jg <shared epilogue>` and lets the
ready-to-dispatch path fall directly into opcode decoding. The earlier C++
expressed this as two explicit gotos and MSVC emitted redundant short-branch
stubs. The dispatch switch now lives in the ready branch of a single `if`,
with the out-of-frame path in its `else`. Under the pinned compiler profile
this produces the native direct near-conditional branch and removes the local
branch thunks. The first fourteen E8 call sites remain byte-position exact;
the next call moves from +0x396 to +0x38C (native +0x379), reducing its offset
drift from 29B to 19B.

The contribution falls from **39,780B to 39,776B**, code from 39,140B to
39,136B and instruction heads from 8,469 to 8,468. The frame remains `0x7E8`;
all 505 call targets remain in exact native order. Physical E8 matches remain
15/505, while aggregate offset distance improves from 41,393B to **41,183B**.
This is a control-flow/layout correction, not an exactness claim.

## 2026-12-04 opcode 0x71 float-operand branch polarity

Native opcode `0x71` lays out each flagged floating-operand conversion as the
fall-through path and branches to the raw-value load when the flag is clear.
The candidate previously tested `flag == 0` first, so MSVC emitted the inverse
branch topology: three `float_value` calls sat at the far side of conditional
branches. Reversing the three equivalent tests to `flag != 0` first restores
the native call positions **within the case** at `+0x2E`, `+0x85`, `+0xDD`,
and `+0x136`. The `Vector3` construction remains after all three conversions;
no call, value, or opcode semantics were changed.

The focused compile remains **39,776B** (**39,136B code + 640B switch table**),
8,468 code instruction heads, frame `0x7E8`, and 505/505 call-target order.
The four opcode-`0x71` E8 sites now match the native case-relative offsets
4/4. The case itself starts 49 bytes earlier than native (`+0x245E` versus
`+0x248F`), so these are not yet globally aligned call sites; overall physical
matches remain 15/505 and aggregate offset distance moves from 41,183B to
**41,272B**. This is an intentional local code-shape correction while the
preceding switch blocks remain shorter. The parent is still NONEXACT and the
`0x804` native frame remains unresolved.

## 2026-12-04 opcode 4 Timer receiver evaluation order

Native opcode `4` materializes the receiver address for `Timer::add_unscaled`
before converting its integer operand. The previous C++ performed the member
call only after `integer_value`, so MSVC delayed the `this + 0x4C8` calculation
until after that conversion. A case-local `Timer& target_timer` now captures
the actual receiver before the operand branch, and the flagged conversion path
is expressed first. The resulting code emits the receiver calculation at case
entry, then `integer_value`, then `Timer::add_unscaled`, matching the native
relative call sites **`+0x3A` and `+0x77`**.

The focused contribution remains **39,776B** (**39,136B code + 640B switch
table**), 8,468 code instruction heads, frame `0x7E8`, and 505/505 native
call-target order. Opcode `4` now matches both native case-relative call sites
2/2; opcode `0x71` remains 4/4. Global physical E8 matches remain 15/505 and
the aggregate offset distance is **41,280B**, 8B above the previous checkpoint
because the case itself starts 43B earlier than native. This is an intentional
local control-flow/evaluation-order recovery, not a claim of whole-function
byte convergence. The parent remains NONEXACT.

## 2026-12-04 opcode 6 indexed integer-argument address formation

Opcode `6` converts operand 1 and writes it back through the VM's
`integer_argument` helper. The native call site uses the indexed address
expression `&first_operand[0]`, retaining the compiler's scaled-index lowering
(`imul` by four followed by `lea`) even though the index is zero. The candidate
had passed the base pointer directly, so MSVC folded the address into a shorter
`add reg,8` sequence. The source now spells out the address of element zero,
and the flagged conversion branch is ordered first. This restores both native
case-relative E8 positions: `integer_value` at `+0x28` and
`integer_argument` at `+0x73`.

The focused candidate is now **39,784B** (**39,144B code + 640B switch
table**), **8,470 code instruction heads**, frame `0x7E8`, 505 E8 calls, and
214 DIR32 relocations. All **505/505** call-target positions remain native-
ordered. Physical E8 matches remain 15/505, but aggregate offset distance
improves from 41,280B to **40,133B** (a 1,147B reduction). Opcode `4` retains
its 2/2 receiver/conversion call-site match, and opcode `0x71` retains 4/4.
The native frame `0x804` and the remaining ordinary-code and relocation
mismatches are still open; the parent remains NONEXACT.

## 2026-12-04 opcode 2/3 switch-entry and scan-loop reconstruction

The native compiler switch table maps dispatch value `3` to a 27-byte flag
clear block at `0x0042DD98`, followed by dispatch value `2`'s 635-byte scan
block at `0x0042DDB3`. The previous source had the entire scan body inside
`case 3` and made `case 2` a five-byte trampoline to that body. The switch
entries therefore targeted the wrong physical blocks even though the complete
505-call sequence was in order. The source now expresses the native shape:
`case 3` clears `AnimationFlagByte02::bit_10` and explicitly falls through to
`case 2`, which owns the scan. The focused probe measures the actual
switch-label relocation extents and independently compares the five case-3
instruction forms after normalizing only EBP-local displacements. The native
and candidate case-3 blocks are both **27B** and match instruction for
instruction; case 2 is **642B**, seven bytes above native.

The scan is now a top-tested `while` loop with the byte-advance update at the
bottom, matching the native condition/body/increment order. Direct access to
the typed `AnmInstruction::first_operand` removes two zero-index array
expressions that made `/Od` emit redundant `imul reg, 4, 0` instructions. The
new `AnimationFlagByte09::bit_0` union view gives the two flag operations the
native byte-register `mov`/`or` and `mov`/`and` forms instead of 32-bit
zero-extension. Finally, the opcode-2/3 `Timer::set_from_current` receiver is
expressed through `reinterpret_cast<Timer*>(this)`. `AnimationBase::timer` is
statically pinned at offset zero, so this is the same real C++ subobject and
ABI receiver; it avoids MSVC's unnecessary saved-receiver local and matches
the native argument-before-receiver setup. No inline assembly, padding, or
synthetic instructions are involved.

The focused candidate at this checkpoint measures **40,060B** (**39,420B code
+ 640B switch table**), **8,532 code instruction heads**, frame `0x7E8`, 505 E8
calls and 214 DIR32 relocations. The full 505/505 call-target order remains
exact. The physical E8-site count is **14/505**, with aggregate offset distance
**17,017B** after recovering indexed operand-address sequences in dispatch
cases 7, 8–27, 28–35, 36/37 and 39. The current frame is 28 bytes below native
`0x804`, the code body is 50 bytes shorter than native, and 55 HIGHLOW fields /
ordinary instruction bytes remain unresolved. The VM parent remains NONEXACT.

## 2026-12-04 opcode cases 8–27: native indexed operand-address lowering

The next large repeated code-size gap came from twenty arithmetic and
read-modify-write dispatch cases. Each original block used the address of an
indexed first operand when calling `integer_argument` or `float_argument`,
even when that index was zero. Passing the base pointer directly made MSVC
fold the expression to `add reg, 8`, deleting the native `mov 4; imul reg, 4,
index; lea` sequence. The source now expresses the real C++ address operation
as `&reinterpret_cast<T*>(&instruction->first_operand)[0]`. In the same
operand selectors, the flagged conversion path is written first and the raw
value path falls through, matching the native JE-to-raw layout.

The focused compiler probe independently compares dispatch cases 8 through
27 against their native switch-table entries. All twenty blocks now match the
native **byte extent**, **instruction-head count**, **relative E8 call sites**,
and **IMUL count**. The per-case extent deficits were 9B each (180B total); all
180 bytes are restored by naturally generated C++ instructions, with no
assembly or padding. The full VM candidate grows from **39,736B to 39,916B**
(39,276B code + 640B switch table), from 8,462 to **8,502 instruction heads**.
The frame is now `0x7E8`; all 505 call targets remain in native order. Physical
E8 matches remain 15/505, while aggregate offset distance improves from
44,012B to **26,584B**. The parent code is now 194B shorter than native, but
ordinary instruction bytes, the 55 native HIGHLOW fields and the 32B frame
difference remain unresolved. This is a major structural convergence step,
not an exactness claim.

## 2026-12-04 opcode cases 7, 28–35 and 39: indexed operand-address lowering

The same native indexed-address pattern extends beyond the first twenty
arithmetic cases. Dispatch case 7 (float assignment), cases 28–35 (random,
trigonometric and angle operations), and case 39 (integer decrement/loop) also
pass an indexed operand address to `float_argument` or `integer_argument`.
Their previous C++ passed the base pointer and lost the native `imul`/`lea`
sequence; their flagged value conversions also needed the native conversion-
first branch layout. The source now uses the indexed `[0]` address expression
and the native JE-to-raw branch order in all ten blocks.

The focused probe confirms that these ten blocks now match native byte extent,
instruction-head count, relative E8 positions and IMUL count. They restore a
further **90B** of original C++ code. The candidate grows from **39,916B to
40,004B** (39,364B code + 640B switch table), from 8,502 to **8,521** code
instruction heads. All 505 call targets remain in original order; physical E8
matches are 14/505 and aggregate offset distance improves from 26,584B to
**19,327B**. The body is now only **106B** shorter than native. The stack frame
remains `0x7E4` (32B below `0x804`); instruction bytes and 55 HIGHLOW fields
remain unresolved. The parent is still NONEXACT.

## 2026-12-04 opcode cases 0x24/0x25: indexed vector output and radius temporary

Dispatch case 36 (`polar_components`) and case 37 (random polar position) both
write through `float_argument` for operand indices 0 and 1. The source now
expresses both addresses as `&reinterpret_cast<float*>(&first_operand)[index]`,
restoring the native `imul`/`lea` addressing. Case 36 now matches its native
block exactly: **327B, 75 instruction heads, and all five relative E8 sites**.

Case 37 additionally had a 16-byte temporary-lifetime gap. The native code
copies the sampled outer radius into a separate float temporary before the
subtraction. A named `sampled_outer_radius` now models that lifetime, producing
the two native `movss` instructions. The case grows from 448B to 464B against
463B native; the remaining one-byte excess is a compiler-emitted `nop` directly
after the `Vector3` constructor. Experiments changing `Vector3` initialization
syntax (`{}`, `= {}`, and `= Vector3()`) and removing the constructor's
`noexcept` declaration all preserve that NOP under the pinned compiler. It is
not hand-authored or used as padding. All eight call targets remain in native
order; after the constructor call, their relative sites are exactly one byte
later than native because of that single compiler NOP.

The full candidate is now **40,060B** (**39,420B code + 640B switch table**),
**8,532 code heads**, frame `0x7E8`, 505 E8 calls, 214 DIR32 relocations, and
505/505 native call-target order. Physical E8 matches are 14/505 and aggregate
offset distance is **17,017B**. The code is now **50B shorter** than native.
The native `0x804` stack frame and 55 HIGHLOW relocations remain unresolved;
this is not an exactness claim.

## 2026-11-24 source checkpoint: typed variable-length instruction header

The 39,470B native boss is **SOURCE-PRESENT, NONEXACT** in
`src/AnimationUpdate39470.cpp`. `src/AnmInstruction.hpp` models the native
fixed header: signed opcode at `+0`, unsigned byte advance at `+2`, signed
frame at `+4`, and operand flags at `+6`. `first_operand` at `+8` anchors the
variable-width operand stream; the byte-advance field, not `sizeof`, advances
the script PC. The main VM cursor and case-3 scan cursor use this typed record.
The 160 explicit case labels plus the default sentinel cover all 161 native dispatch entries; the full 505-call target multiset remains present.

The current focused candidate is **40,060B COFF contribution**: **39,420B
code plus the 640B 160-entry compiler switch table**, 8,532 code instructions,
frame `0x7E8`, 505 E8 calls and 214 DIR32 relocations (161 switch-label plus
53 external data/constructor/cookie references). The code is 50 bytes shorter
than the original 39,470B body. All **505/505 call-target positions** match
the original native sequence; 14/505 physical E8 sites align with 17,017B
aggregate offset distance. Modeling the native controller gate through
the two-bit `AnimationModeBits::mode` and expressing its frozen-controller
exit directly restores the original byte-register sequence. Reversing the
frame comparison into a ready-to-dispatch branch, with the out-of-time path
falling through to the shared motion/interpolation epilogue, moves the first
call-site mismatch from E8 index 7 to index 14: **the first 14 consecutive
E8 positions now align**. Expressing opcode 0's flag clear through the
one-bit `AnimationFlagByte02::bit_10` view and indexing the native opcode map
through its real `0x00435284` sentinel base with the already-checked
`opcode + 1` cursor trims another four code bytes and two instruction heads.
The 636-byte table begins with the signed-opcode `-1` sentinel at index zero;
the range-checked `opcode + 1` cursor now indexes from the true `0x00435284`
base rather than forming a negative array index. It is source-defined as native
`.rdata` in `src/AnimationOpcodeDispatchTable.cpp`; its dedicated probe compares
all 636 COFF bytes and the external ABI symbol against the original PE.
SHA-256: `a030f37522ea5b860c9a06ab56c02978832b477fd4e7c6f94957fbadc7cab34d`.
The source models the native `0xA0` sentinel as the switch `default`, not a
redundant explicit case: the original 161st jump-table entry is exactly the
same `0x0042B8D3` default branch as the out-of-range route. This removes one
compiler switch entry and four bytes from each of the code/table contributions
without changing the 505-call target multiset. The candidate now has **19/505**
exact physical E8 offsets and aggregate E8-offset distance **53,958 bytes**;
all 505 original call targets and the three child-spawn/writeback subsequences
remain verified.
The opcode `0x72` child-spawn operand branch now tests the flagged integer
path first, matching the original `JE`-to-raw / fall-through-to-conversion
layout; this keeps the native integer-conversion call at the 17th E8 site only
16 bytes later than its original offset (previously 42 bytes), without changing
the complete 505-call target multiset or the Boss contribution size.
Opcode `0x77` now follows the same native lifetime and branch ordering: resolve
the previous file before reading the mode flag, take the `JE` zero-mode branch,
and let flagged integer conversion fall through. Its previous-file call moves
from +0x4A2 to +0x478 (native +0x468), and its integer conversion from +0x4EF
to +0x4D5 (native +0x4D1). The total E8-offset distance falls another 68 bytes
to **53,872 bytes**, with the 505-call multiset and contribution size unchanged.
Opcode `0x7C` now uses the same ordering: previous-file lookup first, `JE` to
mode-2, and `JE` to the raw operand path. Its previous-file E8 is at +0x613
(native +0x60D), and its integer conversion is at +0x670 (native +0x676),
reducing the whole-Boss offset distance another 56 bytes to **53,816 bytes**.
Opcode `0x74` now emits the original `JE`-to-raw / fall-through-to-integer
conversion branch rather than the inverse `JNE` layout. Its integer-conversion
call is at +0x7E1 versus native +0x7F1; this is a control-flow ordering match,
not a claim that its physical call offset is closer.
Opcode `0x73` now uses the native `JE`-to-raw / integer-conversion-fallthrough
layout as well. The focused compiler probe pins its `83 E1 01 74 26` branch
sequence; all 505 call targets remain exact, while aggregate E8 offset distance
increases by 26 bytes to **53,848**. This records control-flow fidelity without
claiming a call-site convergence win.
Opcode `0x75` now follows the same original branch order. The probe pins its
`83 E2 01 74 26` sequence, with the integer-conversion path falling through
and the raw-operand path taken by `JE`. All 505 native call targets still
match; this second control-flow correction moves aggregate E8 offset distance
another 26 bytes to **53,874**, not a physical-site improvement.
Opcode `0x78` now materializes the returned `AnimationHandle` as a named
local before calling `resolve()`. This restores the original C++ object
lifetime: native code passes a stack result slot to `spawn_child_and_update`,
then calls `AnimationHandle::resolve` with that same slot address. The prior
prvalue `.resolve()` expression let MSVC reuse EAX as the receiver instead.
The candidate now emits its own local-handle `LEA`/resolve pair and the original
spawn-update/resolve call subsequence. The whole contribution grows by 4B to
39,764B, the physical E8 matches rise from 16 to 19, and the aggregate offset
distance is now **53,958 bytes**. This is a semantic/lifetime recovery, not a
claim of improved aggregate call-site convergence; all 505 original targets
and the child-update-plus-vector-transform sequence remain verified.

The affected File/operand closure strictly replayed **21/21 units in 8 cold
objects**, including the 165/244/301/835B operand leaves, 338B script loader
and 619B child-update helper. The eight VM leaf bodies independently verify
**305/305 bytes** with zero ordinary-byte differences. The original body has
55 PE HIGHLOW fields. This is source and ABI progress, not exactness: no
39,470B exact unit or game-byte credit is claimed.

Target: Japanese TH20 v1.00a Steamless, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
The complete original function is `0x0042B5D0..0x00434FFD`, **39,470 bytes**.
Its immutable PE body SHA-256 is
`044f8246c167aaaf50c00a46a86baa1898e70af55ca5715bcc2450289ba83b87`.

## Recovered dispatcher structure

- 8,559/8,559 i386 instructions cover the full original body.
- 505 original E8 call sites reach 81 distinct callees.
- 55 physical PE HIGHLOW relocation fields are present in the function.
- 23 native callers include `AnimationFile::bind_animation`, both child
  spawn paths, renderer update paths, and multiple gameplay/effect owners.
- The switch contains **all 161 original case labels**, values spanning
  `0x00` through `0xA0` (with the original unimplemented holes preserved).
- The opcode handlers cover timers and control flow, integer/float operands,
  transforms, interpolations, colors, animation spawning, renderer effects,
  random values, and geometry state.

## Natural C++ implementation

`src/AnimationUpdate39470.cpp` defines the actual
`std::int32_t Animation::update()` member. It compiles with the locked MSVC
19.44 x86 C++20 profile and contains no handwritten assembly, naked
functions, NOP padding, dummy memory accesses, or fake code-size fillers.
The recovered call graph is progressively bound to maintained C++ owners:
`Animation`, `AnimationFile`, `AnimationHandle`, `Timer`, `ClockScalar`,
`Motion`, `Interpolation<T>`, `GameRandom`, `GameController`, and the existing
color/geometry helpers. The process-global clock, polygon random stream,
current GameController pointer, zero Vector3 and native float constants now
use their existing typed owners rather than decompiler `DAT_` names. The
opcode dispatch byte table and the remaining global Vector3 are explicitly
typed address-owned data views (`native_animation_opcode_dispatch_435284`
and `native_vector_5c5540`). The original +0x18 animation-file lookup now calls the already
reconstructed whole-exact `NativeAnimationLegacyFileView::previous_file_437470`
member instead of a numeric borrowed-call adapter; its sibling +0x1C getter
remains distinct. The eight exact color/fade/vector-configuration leaves are
now called through their typed owner views. Opcode temporaries also recover
real `Color3`, `Vector3`, `Vector2`, and `Angle` object lifetimes and their
existing native constructors rather than raw byte/word arrays and numeric
constructor adapters. Both four-corner paths now use real `Vector3[4]`
arrays; MSVC emits a 56-byte array-construction helper that is byte-identical
to the original native `0x0040BC20` helper. All eight screen-coordinate
normalizer calls bind directly to the exact typed `normalize_coordinates_438eb0`
leaf and the four output vectors use `AnimationBase::vectors_378`/`vector_398`.
All numeric `FUN_` call macros and the generic numeric call-view declarations
have now been removed from the Boss source. The 0x4397F0 CRT wrapper is
identified as `fmod` (not `atan2`) and is bound to its 48/48-byte exact
`ScalarMath::floating_remainder` owner.

The two original random-threshold sign-mask expressions are represented as
natural IEEE-754 unary negation (the original 16-byte XMM mask is the repeated
`0x80000000` sign bit). The original postfix Timer increment is kept distinct
from the separate prefix increment helper. The two child-spawn families now
use direct return-by-value `AnimationHandle` initialization, with no placement
operator-new shim.

## Exactness status — deliberately not claimed

The current candidate metrics are recorded in the **typed variable-length
instruction update** at the top of this report. The detailed compiler-history
paragraphs below preserve earlier source checkpoints (including the former
37,152B contribution) and are historical snapshots, not current metrics.
The latest focused probe pins the 53 external DIR32 references by symbol and
multiplicity; their sites and roles are not claimed to be exact.

The source now uses the original exact typed owners for the +0x18 file lookup,
all seven color/fade/vector-configuration operations, the eight screen-
coordinate normalizer calls, the Session-to-EffectInfo lookup plus
`EffectInfo::spawn_effect` at opcode 0x7A, the exact 59-byte
`Timer::add_unscaled` leaf used by opcode 4, and the existing exact
`NativeCardRendererFileView::current_file_437950` getter used by all three
negative-index sprite fallbacks. The latter is independently checked as
20/20 bytes with no relocations. Both Timer postfix-decrement sites now call
`timer_4c8--`; the Angle and two float interpolation-duration writes call their
real typed members, with the Angle specialization independently verified
22/22 bytes. Opcode 0x20 now calls the exact CRT tangent adapter
(35/35 bytes). A subsequent lexical-lifetime pass moved 65 one-opcode locals
into their case scopes, removed 12 unused decompiler temporaries, and reduced
the frame another four bytes to `0x858` without changing any opcode or call
site. The four scalar trig opcodes now call the natural cdecl
`scalar_math::{sine,cosine,arccosine,arctangent_single}` wrappers directly; all
four 35-byte CRT adapters replay exactly, including the corrected acos/atan
units and their original `_acos`/`_atan` relocations. Opcode 0x24 now calls
`polar_components`, an 88/88-byte exact cdecl helper that writes independent
x/y output pointers and preserves both original float-wrapper relocations.
The original helper's ECX value is unused, so the natural free-function
signature replaces the former numeric member-call view. This removes a
further four bytes and one instruction head from the preceding 40,812-byte
checkpoint. The preceding Timer/interpolation/math-adapter pass reduced
the stack frame from `0x874` to `0x85c`. Opcode temporaries use natural `Color3`,
`Vector3`, `Vector2`, and `Angle` objects. Both four-corner paths now use
`Vector3 corners[4]`; the MSVC-generated 56-byte array-construction helper is
byte-identical to original `0x0040BC20`, and the normalizer leaf replays exact
at 95/95 bytes. The VM's effect opcode now uses the existing exact Session
lookup and `EffectInfo::spawn_effect` member, preserving its hidden
`AnimationHandle` return and original receiver/argument ABI. The candidate
is 212 bytes larger than the previous 40,836-byte checkpoint as these
corner-array lifetimes and typed owners were restored; this is semantic
progress, not a size optimization.

The generic `NativeAnimationVmCallView` has now been removed completely.
A further 120 calls to Animation, AnimationFile, Motion, AnimationHandle,
Timer, ClockScalar, GameRandom, GameController, Vector3, and Float/Vector/Angle
interpolation/config owners were expanded into direct natural C++ member
expressions; the associated numeric `FUN_` wrappers were deleted.
A further 308 VM operand/value lookups were rewritten from numeric `FUN_`
macros to direct `Animation::integer_argument`, `float_argument`,
`integer_value`, and `float_value` member calls. The source now spells these
high-frequency operations as their real owner methods, with no change to the
measured Boss code or its 505-call target multiset.
Calls formerly routed through numeric method stubs now bind to maintained
`Animation`, `Timer`, `Interpolation`, `AnimationFile`, `Motion`, `GameRandom`,
`GameController`, `ClockScalar`, `EffectInfo`, `NativeCardRendererFileView`,
`Vector3`, `ScalarMath`, and `MotionMath` owners. The two original `0x4397F0`
call sites now use the exact typed `std::fmod` wrapper; the 14 previous-file
lookups and corner-projection dispatch also use direct typed C++ owners.

A second prologue/case lifetime pass replaced the two raw Timer pointer
increments with `timer_4d8++` and `timer_4c8++`, removed the copied entry
callback pointer, and scoped file lookup, random, scan and clock temporaries.
It removes another **112 bytes / 15 instruction heads** from the previous
40,808-byte checkpoint and reduces the frame from `0x858` to `0x84c`. A
subsequent typed-field pass replaces 65 additional raw offset expressions
with AnimationBase channel/vector/variable/flag members, converts the parent
16-word variable copy to `AnmVariables` assignment, and restores the
Vector3[4] transfer as typed vector copy/reset. That pass removes another
**116 bytes / 16 instruction heads** from 40,716B and reduces the frame to
`0x844`. The flag storage now has one-byte union aliases for the native
`+0x49A`, `+0x4A1`, and `+0x4A3` bytes while retaining the named bitfield views;
23 affected Animation consumers compile with the same packed layout. The Boss
has no remaining raw `this + offset` member expressions. A final interpolation
owner pass removes 48 temporary pointers and binds the five embedded
Vector/Angle/Float interpolation objects plus three Vector2 fields directly to
their `AnimationBase` members. The original shared Angle-mode/reset call
addresses and all 505 call destinations are retained. It removes another
**68 bytes / 8 instruction heads** from 40,600B and reduces the frame from
`0x844` to `0x830`. The next Boss-local cleanup removes three dead decompiler
scratch values (`this_local`, `local_ac`, and `local_750`) and spells six
unused spawn-result handles as discarded return values while preserving all
spawn calls. The dead stores account for another **48 bytes / 5 instruction
heads** from 40,532B and reduce the frame to `0x824`. A broad result-expression
pass then collapses 174 immediate float-return scratch assignments, 23
integer/float argument pointer temporaries, and the shared `iVar2` register
spill. The source now assigns helper results directly to their destination
values and writes through the typed argument accessors. This removes another
**3,172 bytes / 410 instruction heads** from 40,484B and reduces the frame to
`0x80C`; the full 505-call target multiset and all 161 opcode labels remain
unchanged. The same typed-return pass then inlines the three remaining
spawn-child handles that are immediately resolved and dereferenced. Their
`AnimationHandle` temporaries are now expressed as direct `spawn_child(...).resolve()`
and `spawn_child_and_update(...).resolve()` chains, with the same return
semantics and no changed E8 targets. This removes another **48 bytes / 6
instruction heads** from 37,312B and leaves a 37,264-byte contribution with
36,620 code bytes and a 644-byte switch table. The stack allocation is now
`0x800`, four bytes below the original `0x804`. A follow-up owner pass removes
five more one-use Animation receiver aliases from the discarded-child spawn
opcodes. The three resolved-child results are now typed as `Animation*` and
write their X/Y channels through `base.vector_484`, rather than integer pointer
arithmetic; the four component locals become direct conditional member
assignments, while the transformed Vector3 path retains its ordered inputs.
The five receiver-alias removals account for another **60 bytes / 10
instruction heads** from 37,264B and reduce the frame from `0x800` to `0x7EC`.
The follow-up restores the three previous-file calls to their original order
before the VM integer-value reads and replaces three remaining raw Vector3
stack temporaries with direct `AnimationBase::vector_2c` / `vector_484`
assignments. The `0x77`/`0x7C` child-writeback paths and the `0x78` child-update
plus transformed-Vector3 path now have independently pinned original E8
subsequences: two spawn/resolve/two-float-writeback sequences and one
spawn/resolve/transform sequence. This removes another **52 bytes** from
37,204B. The current contribution is **37,152B** (36,508B code plus the 644B
switch table), with 7,920 code instructions and a `0x7F8` frame (12B below
the original `0x804`). The full 505-call target multiset and all three
child-call subsequences remain intact. A subsequent global-owner pass removes
the remaining raw `DAT_` globals from the Boss: the process `ClockScalar`,
`GameRandom`, `GameController*`, zero `Vector3`, seven native float constants,
opcode dispatch table and remaining `Vector3` data all have typed C++ names.
The function now has **215 DIR32 relocations** (162 switch-label and 53
external data/constructor/cookie references), up from 210; the focused probe
pins all 53 external symbol roles and their multiplicities. This is source
ownership recovery, not an exact relocation-site claim.

This remains a complete compiling semantic source translation, not a strict
exact match. It has no exact match-unit and contributes zero new exact
functions. The current candidate contribution is 40,184B (39,544B code +
640B compiler switch table) with 8,558 decoded code instructions and a 0x808
stack frame. The original body is 39,470 bytes, 8,559 instructions and uses
sub esp, 0x804; the candidate is 74 code bytes longer, has one fewer
instruction head and is four stack bytes larger. Its full 505-call target
sequence is in native order, and 14 physical E8 sites now match with 38,248B
aggregate offset distance. The 214 DIR32 relocations (161
switch labels and 53 external data/constructor/cookie references) remain a
separate nonexact frontier. Call-target parity is not an exactness claim.

The next pass stays inside this function. The three Vector2 owner-pointer
lifetimes and their scoped final calls, five discarded child-spawn parent-
pointer lifetimes, one discarded effect-spawn parent-pointer lifetime, and
the 0x63/0x64 interpolation setter scopes are now explicit. Opcodes 0x72-0x76 each match native block extent/head/
call counts (146B/34/3); 0x7A matches at 150B/36/3. Opcode 0x78 matches 444B/97/8; 0x77 retains its parent/child pointer reuse
(427B/89/6 versus 421B/89/6), while 0x7C passes `this` directly (415B/87/6
versus 421B/89/6). The 0x63 and 0x64 blocks preserve all six native call-followed-by-NOP sites
with direct setter scalar lifetimes (435B/97/9 each versus 461B/99/9 native).

The whole-function call/NOP census now has **zero missing native call-boundary
NOPs** and **zero candidate-only call-NOPs**: all **72/72** native
call-followed-by-NOP ordinals are present. Continue with the remaining non-NOP
scope/lifetime frontiers, the 0x77/0x7C handle slots, and the four-byte oversized frame
through natural C++ object lifetimes and stack-slot reuse. Do not add dummy
locals, padding, or assembly to close the size gap.

## Focused verification

The current focused Boss probe compiles the full 161-opcode source and verifies
all 505 original E8 destinations and their complete order. It checks the
natural 56-byte Vector3[4] array-construction helper against 0x0040BC20, the
function-owned opcode-2/3 instruction streams (628B/127 heads and 27B/5 heads),
and opcode 0x24's ordered float_argument pointer lifetimes (327B/75 heads/5
calls, 73/75 normalized heads), opcode 0x53's duration receiver pointer
(512B/114 heads/13 calls versus 513B/114/13), opcode 0x69's seven
interpolation_8c owner pointers, Motion receivers and ordered conditional polar
arguments (619B/134/13 versus 630B/136/13, 68/136 normalized heads; no extra
constructor-call NOP), opcode 0x50's direct conditional Color3 constructor
arguments and post-construction byte selector store (452B/108/7 exact with
native call sites), opcode 0x55's equivalent secondary Color3 argument order
and byte-store lifetime (452B/108/7 exact), opcode 0x9E's direct field store
after the second integer conversion (209B/46/3 versus 211B/47/3), opcode
0x9F's direct float-to-field store (141B/28/2 exact), opcode 0x25's direct
conditional radius locals (463B/94/8 exact), opcode 0x77's reused parent/child pointer lifetime and helper-first volatile
float loads (427B/89/6 versus 421B/89/6), opcode 0x7C's direct `this` parent
argument (415B/87/6 versus 421B/89/6), opcode 0x63's six interpolation
receiver-pointer lifetimes, direct end scalar and two float-zero SSE temporaries
(435B/97/9 versus 461B/99/9 native), opcode 0x64's corresponding direct end
scalar and float-zero SSE temporaries (435B/97/9 versus 461B/99/9 native), opcode 0x33's NaN-safe complemented
comparison/skip block (862B/200 heads versus 859B/200), opcode 0x5C's ten
helper-fallthrough/JE-to-raw
selectors, direct first-component conditional assignment, scoped end-Vector3
setter, exact five call-boundary NOP ordinals and its 1348B/281-head/21-call
branch profile, the 0x54/0x6B/0x66
Vector2 owner-pointer lifetimes, helper-fallthrough operand selectors, and
scoped final calls (each 402B/89 heads/5 calls exact with its native post-call
NOP), the
0x4F/0x52 named Vector3
end objects (0x4F 707B/153/13 exact with five call-boundary NOPs; 0x52
668B/141/12 exact with two call-boundary NOPs and helper-fallthrough branches), and the
0x72-0x76 discarded child-spawn parent-pointer lifetimes (each 146B/34/3),
0x7A effect-spawn parent pointer (150B/36/3), plus 0x77/0x78/0x7C
child-handle/parent-pointer paths (0x77 427B/89/6 with parent/child pointer
reuse, 0x78 444B/97/8, and 0x7C 415B/87/6 with direct `this`). It also pins
the ordered
child-spawn / resolve / writeback subsequences (two child writebacks and one
child-update / Vector3-transform path). The changed Animation flag/owner
closure was independently compiled across 23 affected translation units and
strict-replayed as 112/112 units in 20 cold objects. The separate Timer/ScalarMath closure
strict-replayed as 29/29 units in 3 cold objects. These are targeted source
closures, not a full-project cold replay; the Boss itself remains explicitly
NONEXACT.

```bash
scripts/repo-python scripts/probe-animation-update39470.py
scripts/repo-python scripts/verify-animation-vm-leaves-native.py
scripts/repo-python scripts/validate-tracking.py --require-target
```

## 2026-12-05 opcode 0x48 conditional Vector3 arguments

Use the conditional operand expressions directly as the three constructor
arguments in both position assignment arms. The pinned MSVC x86 build
evaluates them in the native right-to-left order. Previously the six helper
calls were displaced within the block even though the two constructor call
positions and the block extent matched. Now all eight block-local E8 offsets
are `[70,157,245,334,415,502,590,679]` with 717B and 159 instruction heads.
The native stack homes and register allocation still differ. The focused
probe retains the 505-call target sequence and all 72 post-call NOP ordinals;
code size remains 39,588B, frame 0x814, aggregate call offset distance 46,788B
(previously 46,966B). This is not whole-function exactness.

### Dispatch bound signedness

The native `0x0042B8B3` compare is followed by unsigned `JA`. The opcode is
sign-extended before adding one. The previous inlined signed comparison
allowed values below -1 to index before the dispatch table. Restore the
unsigned comparison explicitly, without reintroducing the named index local.
This preserves the valid sentinel at -1 and rejects values outside the
636-entry table, including negative values below -1. The focused probe now
checks the actual native and candidate unsigned conditional branches.
The 39,588B code extent, frame 0x814, 505-call ordering and all 72 NOP
ordinals remain unchanged. No whole-function exactness is asserted.

## 2026-12-05 sprite callbacks and typed flag writes

Restore the callback-present path before the no-callback path in 0x34 and
0x35. Pass the conditional operands directly to the callback, and let the
RNG result participate directly in the unsigned remainder/add expression.
The pinned MSVC build evaluates both operands before the random draw and
materializes one callback-pointer home (rather than saving a named local and
then copying it again). Both callback paths retain caller cleanup and the
normal/ASCII fallback sprite selection. The two blocks now measure
385B/85 heads and 582B/129 heads, versus native 386B/85 and 583B/129. All
18 direct call offsets differ by exactly -1 and the native branch polarities
and indirect callbacks agree. Explicit named RNG/callback locals were tested
as a control; they caused redundant traffic.

Use the existing AnimationFlags bitfields for 0x34/0x35 and 0x3E, 0x39,
0x3A, 0x3F, 0x6E, 0x5F. These express the real packed fields, not integer
mask approximations. The indexed byte operand form is retained in 0x6E/0x5F
because the native blocks compute their array-index addresses; 0x6E's
normalized instruction forms match. No header layout changes are involved.

The complete focused probe now passes with frame **0x804**, equal to native,
39,464B code / 640B candidate switch table / 8,547 code heads, all 505 E8
targets in native order, all 72 native post-call NOP ordinals, and 14/505
physical E8 sites. Aggregate E8 distance fell from 46,725B to 6,184B.
The raw native extent is 39,470B (including previously identified holes);
this candidate remains NONEXACT. In particular, equal frame extent is not
evidence that individual stack homes match. The three end-Vector3
prvalue/shared-receiver trials from the interrupted working tree were
retained under .analysis as experiments, not substituted for the verified
named-object paths. No whole-project replay was run.

## 2026-12-05 typed paired-vertex geometry allocation

The native allocator call sites for 0x7D/0x7E/0x7F/0x86/0x87/0x9E multiply
the converted element count by the individual vertex stride (0x1C for
SpriteTexturedVertex, 0x18 for SpriteWorldTexturedVertex), then shift the
product left once. Use the already recovered vertex types and express two
vertices per element in C++, not the folded 0x38/0x30 byte constants.
Restore helper-first operand selection on the five simple allocation paths.
All six native block lengths, instruction counts and thirteen direct call
offsets now match locally (117B/27 heads for the five simple paths and
211B/47 heads for 0x9E). The pinned compiler emits IMUL/SHL naturally.
The existing 0x9E post-allocation write and the no-extra-NOP assertion remain.

Focused VM probe: 39,476B code, 640B candidate switch table, 8,553 code heads,
frame 0x804, 505/505 ordered call targets, 72/72 native call-boundary NOPs.
Physical E8 offset matches improve from 14 to 109 of 505, total absolute
call-offset error 6,184B -> 6,070B. Restoring native geometry instructions
increases code extent by twelve bytes; the extent alone is not exactness.
No full cold replay; function still NONEXACT.

## 2026-12-05 planar polar interpolation Z component

Opcode 0x69 calls the folded 2D/3D polar helper, whose maintained body
writes only the X and Y lanes. Native then explicitly clears the temporary
Vector3's Z lane before storing it as the interpolation end. Restore that
real source assignment, rather than treating the missing native
XORPS/MOVSS sequence as padding. The candidate now has the native
630B/136 heads/13 E8 calls, and the last two local call offsets match
exactly. Both the polar vector home at EBP-0xB0 and the cleared Z home
at EBP-0xA8 match the native instructions. Local E8 offset distance
improves 34B -> 12B.

The complete focused probe passes: 39,488B code, 640B switch table,
8,555 code heads, frame 0x804, 505/505 ordered call targets, all 72 native
call-boundary NOP ordinals. The additional real instructions shift later
physical call sites: 14/505 match, cumulative distance 8,255B. The earlier
109/505 physical matches relied in part on compensating local byte deficits,
so retain the semantic fix rather than optimize an accidental aggregate.
The function remains NONEXACT; no full-project cold replay was run.

### 2026-12-05: scale/color/vector selector branch order

Starting at 9dd661d9, compared the MSVC x86 opcode bodies against the
verified native dispatch table. Fourteen cases (4A, 6A, 65, 4B, 4C, 4D,
4E, 49, 57, 58, 59, 6C, 51, 56) all had raw-first source selectors
emitting JNE, whereas the original tests the identical operand masks
and uses JE to skip the helper. Recover helper-first C++ conditionals
without changing operand evaluation order, selected values or stores.

A standalone trial with the repository's /Od /Ob0 /fp:precise MSVC
profile established that all fourteen block extents and instruction
counts remain identical to native; all conditional branch offsets,
destinations and 34 block-relative direct-call offsets now match.
The focused probe independently pins those signatures and the full
505-target call sequence and 72 native post-call NOP ordinals.
The stack frame remains 0x804, code remains 39488 bytes / 8555 heads,
and the sum of absolute physical E8 displacements falls from 8255
to 7531 (14/505 physical sites still identical). These are local
compiler-codegen recoveries, not a whole-function exact result.

### 2026-12-05: native mirror flip bitfields

Use the existing two-bit mirror field rather than reconstructing it with
promoted integer masks. The three opcodes 3C, 3D and 70 now have the native
120/121/170-byte extents and 25/25/35 instruction heads. Every normalized
instruction form, including register selection, local branch destinations
and the four negative-one loads, agrees. The probe masks only local EBP
homes and the external constant/exit addresses for these comparisons.
The whole-function frame stays 0x804 and all 505 E8 targets and 72 native
post-call NOP ordinals remain present. The restored instructions bring
the code to 39508 bytes / 8565 heads; aggregate E8 distance rises to
15658 because later code previously benefited from compensating deficits.
This is verified block-level progress, not byte-exact function credit.

### 2026-12-05: directional sprite angle interval recovery

Opcode 47 uses three ordered short-circuit angle intervals followed by
a fallback sprite index. Native COMISS/JBE rejects unordered comparisons
in the first interval; the earlier complemented less-than-or-equal
conditions could admit NaN. The third interval compares against
negative three quarters of pi: native XORPS negates the half-pi term
before SUBSS subtracts the quarter-pi term. The former positive bound
was a semantic error. Keep six real getter-result float locals and
the mutually exclusive if/else-if intervals, rather than explicit
extra exits. The pinned compiler emits the native six COMISS branch
polarities, three sign-mask loads and one ADDSS/one SUBSS. The block
now measures 921B/183 heads (native 920B/183 heads); all fifteen
direct calls are uniformly one byte later than native. The initial
byte-bitfield OR is encoded with CL instead of AL, accounting for
the extra byte. The indirect callback and native call order survive.

Controlled alternatives: nested ordered intervals emitted 926B/185
heads; explicit failure gotos emitted 956B/197 heads; removing named
float homes grew the full frame to 0x810. The accepted form retains
0x804 and the real short-circuit getter evaluations. Whole-function
focused probe passes at 39504B/8563 heads, 505/505 ordered E8 targets,
72/72 native call-boundary NOP ordinals, 14 physical E8 matches,
12957B total E8 offset distance. This is a semantic and block-codegen
recovery, not full-function exactness.

### 2026-12-05: remaining shape, child/effect and comparison selectors

Starting from fc3075e4, independently identify flag-mask tests via
MOVZX of the instruction's operand flags, AND with the original mask,
and JE/JNE. The 50 matching source candidates were compiled together;
39 then matched the native full local extent/head count, conditional
branch offsets and destinations, and all 101 local E8 sites. Only this
confirmed subset was integrated. The 11 partial candidates remain
in .analysis for separate work (including the two signed comparisons
whose final condition uses the opposite operand orientation).
The focused probe independently checks the 39 local signatures and
retains all older invariants. Code and frame remain 39504B/8563 heads
and 0x804; cumulative physical call offset distance improves from
12957 to 10185. All 505 call targets and 72 post-call NOP ordinals
match. This is not a whole-function exact result.

### 2026-12-05: signed comparison operand orientation

The 30 and 32 comparison cases use left operand > right operand and
left operand >= right operand respectively. The former equivalent
reversed relational expressions produced JGE/JG instead of the native
JLE/JL false edges. Preserve the signed tests, evaluation order and
helper-first selectors. Both 183-byte/42-head blocks now match every
normalized register/instruction form and internal branch destination,
with 4/4 local E8 offsets. The full focused probe passes; aggregate
physical offset distance falls from 10185 to 10081, with unchanged
frame and code length. No whole-function exactness claim.

### 2026-12-05: child-update operand evaluation

Opcode 78 resolves its child before evaluating the two float operands,
in left-to-right braced Vector3 initializer order. Recover helper-first
conditional arms for the spawn index and both coordinates. The full
444B/97-head block now matches all three native conditional destinations
and eight E8 sites. Isolated trials splitting the parent and child
pointer variables (with both broad and limited lexical lifetimes)
preserved those sites but grew the whole frame from 0x804 to 0x808.
Keep the selector-only recovery until the broader stack allocator
frontier is solved. Named coordinate locals were also tested.
The focused probe passes with 39504B code, 8563 heads, frame 0x804,
505 ordered call targets, 72 native call-boundary NOPs, and aggregate
physical E8 distance 9996 (previously 10081). Not whole-function exact.

### 2026-12-05: position interpolation receiver lifetimes

In 4F the native duration receiver is materialized before integer
operand conversion (17-byte receiver sequence at block entry). Recover
that pointer and the distinct tangent-start, tangent-end, mode, two
position-start and end receiver locals, with helper-first conversion.
Retain the named Vector3 end object and the real setter scope. Direct
conditional duration argument and reference receiver controls gave the
same measured codegen as the selected explicit-pointer source.
The native 707B/153-head block now has a 708B/153-head candidate,
all five conditional branch polarities agree and thirteen direct call
sites are each within two bytes (local cumulative error 100 -> 13).
All five native post-call NOPs survive. Whole-function size remains
39504B (one-byte growth in 4F, one-byte contraction at the tail);
frame 0x804, 505 ordered E8 targets and 72 post-call NOP ordinals
are unchanged. Aggregate physical offset distance increases from
9996 to 10261 due to the intervening one-byte layout shift.
The focused probe passes. The parent remains NONEXACT.

### 2026-12-05: natural sparse script-opcode switch

The earlier source dispatched through a hand-maintained 636-byte remap
array followed by a dense switch over indices 0..159. That reproduced
the effect of the native table but not the compiler's input. Recover
all 161 actual signed script opcode values directly from the verified
native compressed map, including the shared -1 and 1 sentinel arm.
Switch directly on instruction->opcode. Use an ordinary default break
and a shared taken-comparison label within the last comparison arm.
Unknown or out-of-range opcodes advance the instruction as before.

With the locked MSVC /Od profile, this natural sparse switch produces
the identical 636-byte remap (SHA-256 a030f37522ea5b860c9a06ab56c02978832b477fd4e7c6f94957fbadc7cab34d),
a 161-slot relocation-bearing jump table, and both native dispatch
boundaries (+0x303 default, +0x308 first case). The compiler itself
emits signed opcode extension, index normalization, unsigned bound
check, byte lookup and indirect jump. Both table-base relocations are
internal, and no external remap array is referenced. The earlier
standalone data probe remains independent historical evidence; it is
not the VM's dispatch implementation anymore.

Controlled variants with an explicit default goto emitted duplicate
jumps; omitting the default produced a long direct bounds-failure edge.
The accepted ordinary default break and shared comparison label retain
the native ordered COMISS/JB and all 505 call targets and 72 call NOPs.
The three sprite-selection cases 47/34/35 now also match all their
local lengths, instruction counts and E8 positions, without any
special register-shaping operations. The focused probe checks actual
script case coverage, generated table bytes, local table relocations,
native dispatch forms and all earlier block invariants. Binary case
numbers in historical diagnostics still denote compressed dispatch indices.

Current COFF contribution: 40776B = 39496B executable code + 644B jump
table + 636B generated map; native raw body 39470B, 8560 versus 8559
heads, frame 0x804. Physical E8 matches 14 -> 41, total absolute E8
offset distance 10261 -> 5024. This is compiler-generated data recovery,
not a claim of byte-exact jump destinations or complete function replay.
Only the Boss-local compile/probe was run.

### 2026-12-05: real update epilogue and projected rectangle height

A future-frame instruction naturally falls through to the update
epilogue rather than routing through redundant explicit else/goto
blocks. Keep the shared comparison branch, instruction advance and
earlier interruption paths. The original epilogue starts immediately
after the backward instruction-advance jump; removing the artificial
exit chain recovers that layout.

At native 0x434E05 the viewport-relative position update forms the
address as 0x5C50FC + 3*0x16C. The independently recovered Graphics
owner at 0x5C4D40 contains viewports at +0x278; ViewportState has
stride 0x16C and final_vector at +0x144. Thus the actual source is
process_graphics.viewports[3].final_vector, not a standalone Vector3
global at 0x5C5540. The compiler emits the native scaled-index form
and the Graphics relocation with addend 0x3BC. Read the original
byte-09 bit 1 using its maintained bitfield.

Both the explicit corner projection script opcode 0x1A2 (dispatch
index 0x5A) and epilogue derive rectangle width from corner 1 minus
corner 0, and height from corner 2 minus corner 0. Native shifts the
8-byte Vector2 stride by one for the Y index. The former index 1
for height was incorrect. Restore index 2 in both real source paths.
The explicit projection block now measures 327B/75 heads like native.
All 17 local E8 offsets across the final comparison and epilogue
match native, with one compiler-emitted trailing alignment NOP after
RET. Focused probe passes: 39488B code including alignment, 8560 heads,
0x804 frame, identical generated opcode map, 505 ordered E8 calls,
72 original call-boundary NOPs, and physical offset distance 4733
(previously 5024). Whole-function byte-exactness is still open.

### 2026-12-05: Timer copy-assignment compiler control

Dispatch index 5 is actual script opcode 7. Native 0x42E02E..0x42E05C
(the 47-byte switch block) passes the source timer address first, then
computes the destination receiver +0x4C8, and calls 0x429280 at local
+0x13. The maintained set_from_current member-call spelling instead
computes and spills the destination first, emits 58B/12 heads with
the call at +0x1E, and requires an extra four-byte receiver home.

An isolated private header overlay (.analysis/timer-assignment-control)
adds the genuine declaration void Timer::operator=(const Timer& source)
and changes only this source expression to timer_4c8 = base.timer.
It emits the native 47B/10 heads and +0x13 call, with the complete
register/mnemonic/operand sequence matching after stack-address and
relocation normalization; the whole frame changes from 0x804 to 0x800.
This is evidence of MSVC assignment-expression evaluation order,
not justification to invent a receiver, padding, or numeric call.
The trial object references the genuine copy-assignment operator
symbol rather than the already-exact set_from_current symbol.
Do not substitute it into the maintained source without auditing
Timer copy-assignment semantics, canonical symbol ownership and all
affected exact header consumers. The production Timer header and
exact unit remain unchanged. This is a compiler experiment, not
accepted exact credit or an additional production source recovery.

### 2026-12-05: remaining motion-component selectors

Actual script opcodes 0x1A9/0x1AA (compressed indices 61/62) read a float
operand, store it to the adjacent motion components and set the motion
activation bit. Restore helper-first conditionals. Independent locked
MSVC compile shows both native JE destinations (+60 from +13) and both
helper calls (+47) now match; block extents 144B/28 heads versus native
145B/28 heads. No change to any other block's measured local signature.
Complete focused probe passes with 39488B code, 8560 heads, frame 0x804,
505 ordered call targets and all 72 native post-call NOPs; E8 offset
distance 4733 -> 4673. Still NONEXACT.

### 2026-12-05: typed script mode clear

Script opcode 0x12E (compressed index 36) consumes the low byte of a
four-byte instruction operand, not a two-byte array element. Use the
real uint32 operand slot and cast its low byte; clear the existing
AnimationModeBits field_4_5 directly. Native emits scaled index 4
and byte-register AND 0xCF, not the previous promoted integer mask.
The focused control using compound assignment to byte_08 still emitted
MOVZX; the bitfield form emits the original byte-width operation.
Block is 61B/12 heads versus native 62B/12, one register encoding byte
remains. Whole probe passes; code 39484B, frame 0x804, 505 ordered calls
and all 72 call NOPs. Offset distance 4673 -> 3721. No shared header
changes and no whole cold replay.

### 2026-12-05: list-initialized reference temporaries restore native stack homes

The six named Vector2/Vector3 objects were the principal cause of the
60-byte displacement error in the this and instruction homes. Native
constructs three end Vector3 objects at -0x7C8/-0x7D4/-0x7E0 and three
scale Vector2 objects at -0x790/-0x798/-0x7A0, and explicitly takes each
object's address again for its const-reference consumer. Named locals
instead occupied shallow homes. Direct parenthesized prvalues or
static_cast<const Vector3&> controls removed a required address
instruction per setter, whereas the natural braced argument to a
const-reference parameter preserves it. Three braced Vector3 setters
alone moved this from -0x100 to -0xDC. Direct braced Vector2 arguments
with real from-reference, mode byte and conditional duration arguments
then move this to -0xC4 and instruction to -0xC0, both native-exact.
The pinned compiler materializes the Vector2 before evaluating the
other call arguments in their observed native order. Keep the existing
float operand evaluation order and final full-expression scopes.

The /Zi records and ordinary non-debug binary both confirm these
homes. This also restores the previously permuted handle slots
(-0x78/-0x7C/-0x80), tangent vectors (-0x8C/-0x98), and the two
corner arrays (-0x64 and -0x34); the existing 48 and 71 position
temporaries now use -0x7EC/-0x7F8/-0x804. The maintained probe pins
the actual receiver and instruction stores, all six constructor/argument
temporary LEA displacements and the dependent position/handle slots.
All previous local extents, calls, and NOP checks pass unchanged.
The raw code remains 39484B/8560 heads with frame 0x804, 505 ordered
calls, 72 call NOPs, 41 physical E8 matches, and 3721B E8 distance.
The first six vector homes and main receiver homes are real recovery
even though aggregate length/call-offset statistics do not change.

Compiler controls: C++14/17 cannot compile the maintained Worker
header (std::jthread); /permissive and /Zc:nrvo- did not alter the
measured code. A read-only GDB C2 pipeline trace entered Stack
Allocation twice and recorded wrapper stages 1..6, but the remote
connection disconnected before a complete object was emitted.
Do not treat that interrupted debug build as accepted evidence.
The separate bitfield overlay is promising (39476B, 104 physical E8
matches, 1869B distance), but shared Animation.hpp and Timer.hpp
are captured by 999 and 1745 exact units respectively. Retain the
isolated experiments; no public header modifications or unverified
shared ABI changes were made. Whole-function exactness remains open.

### 2026-12-05: remaining packed-flag selector branches

Six script opcodes (0x1B5, 0x1A3, 0x138, 0x139, 0x13A, 0x13E)
now use helper-first operand selectors. The native seven JE branch
polarities and six local E8 offsets agree; the second 0x138 E8 remains
five bytes late because the byte flag write is still too wide.
The locked focused probe retains the native receiver, instruction,
vector and handle homes and all existing local invariants. Code remains
39484B/8560 heads, frame 0x804, 505 ordered E8 and 72 native call NOPs;
physical matches 41 -> 42 and offset distance 3721 -> 3539. The shared
flag type partition is still under investigation; this checkpoint does
not claim the stores or entire function are exact.

### 2026-12-05: natural nested child creation without volatile operands

The two child-writeback paths 0x1F9 and 0x1FE can be expressed as
ordinary nested previous_file_437470()->spawn_child calls with
conditional index and mode arguments, followed by a named returned
handle and the resolved child. The compiler materializes the
receiver/parent temporaries itself; hand-declared pointer spills are
not necessary. Direct coordinate assignments preserve the native
evaluation order. In particular, removing the earlier volatile
float lvalue casts does not change the emitted code after the
reference-temporary recovery.

Controls removing only volatile, replacing only 0x1F9, and replacing
both paths all emitted the identical complete 40764-byte contribution,
including the generated dispatch data. Relocation types, offsets,
local-label addends and all ordered call targets remain unchanged.
The maintained probe keeps the original handle homes, local branch
polarity and six E8 offsets of each 421-byte block, and prohibits
the obsolete volatile operand casts. No byte-exact progress is
claimed for the entire function from this readability/lifetime
recovery.

### 2026-12-05: direct interpolation duration and end arguments

Script opcodes 0x19A and 0x1A4 (compressed indices 52 and 5C) need the
interpolation receiver materialized before the integer operand
conversion. Express the conditional duration as the actual member-call
argument rather than computing a named duration value before the call.
For 0x197, 0x19A and 0x1A4 use direct list-initialized Vector3 end
arguments, retaining left-to-right coordinate evaluation and the
native full-expression scopes. No extra manually declared receiver
or scalar spill is required for these three end calls.

The isolated 52 and 5C duration controls confirm the original
receiver-before-selector form. The first 52 call moves from +40 to
+57 (native +58), and the ninth 5C call moves from +693 to +711
(native +709). The cumulative local E8 distances improve 21 -> 15
and 25 -> 23 respectively. Current local extents are 667/1349 bytes
versus native 668/1348, with the original instruction counts,
conditional branches and call NOPs preserved. The direct braced
end expressions also improve the normalized instruction-form
counts while retaining all six aggregate temporary homes.
The focused probe now pins both complete local E8 offset lists.
Full code length and frame remain 39484B and 0x804; aggregate
physical E8 distance is 3579B (up 40B because of the shifted
intervening block). This is a real receiver-order recovery, not
a total-offset optimization or whole-function exact claim.

A separate combined private experiment resolved the 0x1FA parent/
child temporary and Timer assignment interaction: direct child
creation restores initial_clock_value at -0xE0, the resolved child
at -0x110 and the native parent/file spill homes. Alone it expands
the frame to 0x808. The actual Timer copy-assignment declaration
and expression reduce the frame back to 0x804, produce the native
47-byte opcode 7 block and reduce aggregate E8 distance to 1982B.
That private experiment is not merged: it requires genuine shared
Timer ABI/copy-assignment auditing and affected exact-unit replay,
not a fake receiver view or substitution of a different native
symbol. Preserve the maintained Timer interface until that work
can be validated.

### 2026-12-05: native bit-24 assignment and actual scalar homes

The 0x13B script opcode (compressed index 43) assigns the existing
word-04 bit_24 from the first operand byte. The raw mask expression
loaded the destination first; the true field assignment emits the
native indexed byte load, mask, shift, word preservation and store.
All 13 instruction forms in the 62-byte block match with actual
registers and EBP displacements, ignoring only the shared exit
displacement. The focused whole-Boss probe passes unchanged at
39484 bytes / 8560 heads, 0x804 frame, 505 ordered E8 calls,
72 original post-call NOPs and 3579B total E8 distance.

A fresh /Zi diagnostic on 834fd37b finds 278 of 299 named local_*
records at the corresponding Ghidra-derived stack displacement
(name offset minus four). This is a named-home diagnostic, not a
complete match metric. The remaining parent/child and scratch
pointer differences require further compiler analysis. The
upper-three-bit and other raw-mask experiments were retained
privately; changing them at the same time shifts later register
allocation and comparison-tail encodings. No shared headers were
changed and no full cold replay was run.

### 2026-12-05: complete scan block and native compiler-emitted dead jumps

The earlier owned-instruction comparison excluded two unreachable native
jumps at 0x42DE06 and 0x42DF6F. Those instructions do belong to the
compiler contribution even though Ghidra excludes them from its
reachable function body. The native scan has a genuine outer if/else:
when no label is pending, it holds the timer and goes to the update
epilogue; otherwise it scans. When a requested label is absent and
there is no fallback, the inner if/else distinguishes opcode 3's
timer hold from continuing dispatch. Keeping these two else arms
and ordinary fallthrough to a found fallback naturally generates
both unreachable jumps. No explicit redundant break, dummy goto,
ASM or padding is required.

Controlled builds: inner fallback else alone gave 630 bytes;
outer else with a trailing break gave 638; both plus the break gave
640; a for-loop with both gave 642. The selected structured source
gives exactly the complete native 635 bytes and 129 instruction
heads, all six local call offsets and every conditional/unconditional
branch destination (normalize only shared exit labels, call targets
and EBP displacements). The native 27-byte case-3 fallthrough block
remains unchanged. The probe now compares the complete raw scan
interval instead of removing the original unreachable instructions.

Full focused compile: 39492B code / 8562 heads, frame 0x804,
all 505 ordered E8 targets, all 72 original call-boundary NOPs.
Physical call count 42, cumulative offset error 6166 (previously
3579). The increase reflects restoring the seven genuine native
instructions' bytes before later blocks with existing positive
layout drift, plus one byte of natural section alignment. It is not
a reason to drop real native control-flow instructions. The full
function is still NONEXACT; the remaining register/stack differences
and Timer/bitfield interfaces must be solved.

### 2026-12-05: high-three-bit flag and adjacent source-byte extraction

The 0x1A8 opcode sets the existing high-three-bit field in Animation
byte +0x4A2. The prior raw shift lacked the original explicit mask of
the three-bit input. The natural field assignment from byte operand 0
restores native stride 1, AND 7, SHL 5, AND 0x1F and the preserving OR.
Both complete blocks now contain 57 bytes / 13 heads. Every operand
form and actual EBP displacement matches after one consistent
EAX/ECX/EDX cyclic rename (byte-register encoding sizes differ).
The next opcode 0x133 now reads and shifts its source byte before
loading/masking the destination word as observed in the native code.
It remains 61B/13 heads against 62B/13, with the OR destination
register still unresolved. These changes need no shared header edit.
The combined test retains all 17 native local comparison/epilogue
call offsets, all previous stack-home checks, and the complete
635-byte script scan. Full code 39492B/8563 heads, frame 0x804,
505 ordered E8, 72 native post-call NOPs, 42 physical matches,
6127B E8 distance (was 6166). The raw body includes three bytes of
natural compiler alignment after RET before the generated table;
no padding was added to the source. Still NONEXACT.

### 2026-12-05: recover native word-stride low-byte operands

The script mode setters 0x12F, 0x198/0x199/0x19D/0x19E and
0x19C/0x1B3/0x1AE consume the low byte of a uint32 script operand.
The former halfword or byte-array index spellings happened to read
the same byte but encoded the wrong source stride. Use the real
operand word followed by an unsigned-byte conversion. Native
MOV 4 / SHL 0 (for operand 1) and the byte load are now emitted
in all seven interpolation sites, plus the native stride 4 in
0x12F. The focused normal build preserves all previous metrics.
In the independently compiled integrated native-type experiment
the complete 0x37, 0x50, 0x51, 0x55 and 0x56 instruction forms
match including real registers/stack slots; 0x54/0x6B/0x66
retain just two float argument reservation-order differences.
No shared header was changed in the maintained source.

### 2026-12-05: const script float operands recover native argument reservation

In the integrated native-type experiment all jump-table destinations
and all 505 physical E8 offsets agreed, yet many float argument sites
differed by PUSH ECX versus MOVSS scheduling. Isolate the read-only
operand access type at all 156 float_value calls. Native const-float
lvalue access, explicit float value conversion and const reference to
the real operand word all produce the original reservation schedule;
pointer arithmetic that folds the index loses real instructions and is
rejected. Use the natural const float* read, not volatile qualifiers
or dummy instructions. The maintained focused probe now independently
pins 209 PUSH ECX / MOVSS / MOVSS [ESP] sequences in both streams,
while preserving all call, stack, and table invariants.

In the private combined Timer/bitfield/child experiment, const inputs
plus the native word-width and arithmetic-expression controls reduce
the non-relocation byte differences to 53 across the original
39470-byte raw body. This measurement excludes candidate relocation
fields; it is not canonical replay. The remaining differences include
three angle-comparison load orders and a random-radius spill. The
private shared-type changes still require dependency closure replay.
No shared header or canonical exact claim was changed here.

### 2026-12-05: direct floating arithmetic result assignment

Script opcodes 0x71/0x73/0x75/0x77 assign the add/subtract/multiply/divide
result to the destination returned by float_argument. Express the result
as the real assignment RHS instead of a named local. MSVC computes
the RHS in XMM0, evaluates/pushes the destination arguments, and only
then spills XMM0 at the native +0xE4 instruction before the +0xEC
call. The previous named local spilled prematurely. The probe checks
all four native scratch addresses, actual arithmetic opcodes, local
lengths, heads and call sites. The integrated native-type and
const-operand experiment matches the full four 258B/55-head blocks.
The maintained probe passes with unchanged 39492B/8563 heads, frame
0x804, 505 ordered E8 and 72 post-call NOPs. No shared header change.

### 2026-12-05: final directional SSE and signed-radius expressions

The native ordered comparisons at 0x13F materialize three getter
assignment results as float values. Explicit float value conversion
recovers the SSE load order without changing the ordered NaN behavior
or the six short-circuit getter evaluations. In the final negative
sector compare, writing the actual angle > -pi/2 - pi/4 preserves
the left half-quotient negation followed by the quarter quotient and
SUBSS. This resolves the final eleven ordinary byte differences in
the isolated integrated native-type experiment.

The 0x83 radius expression directly multiplies the outer-minus-inner
radius by signed_unit(), then adds the inner radius. MSVC preserves
the difference across the real RNG call by loading the receiver
before the spill, as native does. The previous named scalar spilled
too early. Both RNG draws and the polar writeback remain in order.
The maintained probe pins these SSE instruction sequences. All normal
build metrics remain 39492B/8563 heads, 0x804 frame, 505 ordered calls,
72 post-call NOPs. In the combined private type experiment all
39470 native ordinary code bytes outside relocation fields agree,
with matching 2-byte alignment and all 161 jump-table targets.
The shared-type migration and canonical receipt remain open.

### 2026-12-05: separate zero tangent data object

The six native Vector3 tangent setter arguments are actual PE HIGHLOW
references to the read-only 12-byte zero Vector3 at 0x0056E058, not
the separately allocated 0x0056FC08 zero position used by Bullet.
The native PUSH sites 0x42E31C/0x42E33E/0x42E5E1/0x42E603/
0x42F307/0x42F329 alternate independently verified Vector3
interpolation tangent-start/end targets 0x439480/0x438B20.
Both zero objects contain twelve zero bytes but have different
addresses and identities. Declare the Animation zero tangent
owner separately and attest the real PE data and xrefs in the
maintained probe; leave the existing Bullet symbol alone. The
VM random-range opcode remains GameRandom::range: its canonical
function body is anchored at 0x429800 (the distinct signed_range
body at 0x4298B0 must not be substituted). The focused normal
build passes, with unchanged code length and call-site counts.

### 2026-12-05: isolated complete native-type contribution, zero byte differences

The proposed native type/interface migration now has a reproducible isolated
replay, not merely a structural score. From maintained checkpoint c4e87961,
run:

    scripts/repo-python scripts/probe-animation-update-native-types.py

The diagnostic applies the small source patch
scripts/animation-update-native-types-experiment.patch only to a private
scratch copy, and uses the locked compiler on the real natural C++ sources.
It does not modify maintained headers or canonical receipts. The Timer
copy-assignment body first replays 29/29 bytes with its original independently
anchored Timer::set target. The VM then replays all 40,752 bytes:
39,470-byte function body, the compiler's genuine 2-byte 66 90 alignment,
644-byte jump table, and 636-byte opcode map. Every one of 216 COFF DIR32
fields agrees with PE HIGHLOW; all 505 REL32 calls and 161 table targets
match, with all 721 relocations resolved using canonical function-body
owners, previously attested data anchors and COFF internal labels. The
distinct zero tangent anchor is 0x56E058. No target-field inversion is
used to choose a relocation. The complete SHA-256 is
14e0b47d65c39417d59f49c45e94d7487df6d7b86ef32b38b3c6a4f6c9309829.

The crucial remaining migration is the genuine Timer copy assignment
and the observed packed Animation flag partition, combined with the
native bool conversion and distinct child pointer. Header closure replay
is mandatory before accepting this result in the maintained graph.
A Timer user-defined copy assignment may change implicit aggregate
assignment semantics in existing exact functions; those must be audited
and restored, not silently invalidated. The maintained normal build
remains NONEXACT and its old interface receipts stay valid. The private
zero-difference result grants no canonical exact credit; no full graph
cold replay was run.

### 2026-12-05: prepare real Timer assignment migration without losing raw template copy

AnimationBinding's existing native copy_base is a full 0x4C0 memcpy,
not a memberwise assignment. A genuine nontrivial Timer copy-assignment
operator makes AnimationBase no longer trivially copyable, but does not
change its standard layout, trivial copy construction, or destruction.
Require those three properties instead of incorrectly requiring trivial
assignment. Keep the observed representation-copy protocol; do not
substitute base = source->base. All seven maintained AnimationBinding
canonical units replay exactly, and the same seven compiled against the
private native-type migration have identical full COFF contributions
and relocations. This is a preparatory migration checkpoint, not the
whole-VM canonical promotion or a shared-header receipt change.

### 2026-12-05: canonical manifest for the native-type migration

The exact private replay is now a proposed canonical unit with its complete
721-entry explicit relocation manifest. The pending manifest patch names the
existing 29-byte Timer body as the actual copy-assignment overload and
preserves its existing authored coverage. It adds the VM comparison extent
(39,470 code bytes, 40,752 total bytes), without adding an authored exact row
before the shared-type migration is accepted.

A real in-place build of the proposed sources and manifest passed the
unchanged canonical comparator for animation_update_vm_39470
(39470/39470 coverage bytes; 40752/40752 compared bytes). All 23 Timer.cpp
units passed in the same graph. Preserve their freshly compiled objects
and receipts under .analysis/native-vm-migration-staging/validated, at
their original relative paths, and restore the maintained inputs until
the complete captured header closure has been verified.

EnemyPattern's old trivially-copyable assertion likewise conflicts with
the recovered Timer assignment protocol. Its layout, trivial copy
construction and destruction remain unchanged. The pending header patch
now asserts these actual properties. ContextRelease's 20 units then pass.
EclLoaderBuffer's four lambda failures in a private-source-path experiment
were compiler-generated source-path-dependent symbol hashes, not a
regression: rebuilding at the original source path replays all 17 units.
The seven AnimationBinding units also replay at the original path.

### 2026-12-05: bounded original-path migration staging

Use scripts/stage-animation-update-native-types.py --list to derive the
affected providers from captured includes, and --source <file.cpp> to
build and strictly replay one provider under the proposed migration.
It saves untouched source and artifact backups before applying the patches,
stages only complete passing pairs, restores the maintained inputs and
objects, and supports recovery after an interrupted invocation. The
positive GraphicsPasses stage replayed all 19 units; unknown-source and
no-active-recovery controls fail without editing the graph. The earlier
multi-provider stage timed out after Animation/AnimationParameters passed;
their staged pairs remain intact and the exact inverse source patches and
protected object backups were restored. No reset of unrelated work was used.

The original-path staged closure now includes 405/494 existing providers
(1,656/1,745 units), plus the complete VM as a separate staged unit.
The 253-provider checkpoint included the complete AnimationDrawBoss
parent and the large Animation mode/rendering children. The latest
continuation adds Animation handle/particle/pool/renderer/ribbon owners,
then Timer, PlayerShot, Card, Enemy, Graphics, Item, Laser, and WeaponStone
providers. Substantial newly revalidated bodies include AnimationDrawBoss
(5,993 bytes), AnimationDrawMode8 (4,347), AnimationDrawMode6 (2,769),
AnimationQuadTextureStates (2,725), AnimationDrawMesh2425 (2,136),
FrontDrawSecondary (4,179), BulletEmitter (3,735), and several 1-2KB
gameplay/rendering routines. Each provider was compiled at its original
source/object path and every declared canonical unit passed; complete
object/receipt pairs are retained under
`.analysis/native-vm-migration-staging/validated/`.

The separate VM diagnostic was freshly rerun: original boundary/hash
39,470 bytes / 8,559 instruction heads / 505 E8 / 55 PE HIGHLOW verified;
the genuine Timer copy-assignment body passed 29/29 bytes; the isolated
native-type C++ candidate matched the complete 40,752-byte contribution
with 721 independently replayed relocations, 505 call sites, and all 161
switch destinations. SHA-256: `14e0b47d65c39417d59f49c45e94d7487df6d7b86ef32b38b3c6a4f6c9309829`.
This remains diagnostic/private evidence, not maintained-source exact credit.

The staging runner now accepts both `src/` and `probes/` providers.
`probes/EnemyShotAllocation.cpp` was staged at its original path and all
eight units passed, including the shared-pointer and control-block routines.
The temporary migration source and canonical-artifact changes are restored
after each provider. The maintained VM source and authored credit remain
withheld until all affected providers and final receipts are accepted.
Many pre-migration Animation.hpp receipts were already stale before this
work; use the actual staged receipts rather than rewritten receipt hashes.

## 2026-12-06: native Animation::update migration accepted

The shared native-type migration is now installed in maintained source and
canonical manifest. `Animation::update` at `0x0042B5D0` is EXACT as natural
C++: `animation_update_vm_39470` strictly compares 39,470/39,470 coverage
bytes and 40,752/40,752 complete contribution bytes. The complete
contribution includes the compiler-generated 644-byte jump table, 636-byte
opcode map and genuine 2-byte alignment. All 721 relocations are accounted
for (216 DIR32 / PE HIGHLOW and 505 REL32), all 505 call targets and all
161 switch destinations agree. Complete contribution SHA-256:
`14e0b47d65c39417d59f49c45e94d7487df6d7b86ef32b38b3c6a4f6c9309829`.

The accepted source uses the real `Timer::operator=(const Timer&)` protocol
at `0x00429280` (29/29 bytes), the observed packed `AnimationFlags`
bitfields, native bool conversion, and natural child/parent pointer
lifetimes. `EnemyPattern` now asserts the actual standard-layout, trivial
copy-construction and trivial-destruction properties; the raw AnimationBase
copy protocol remains a byte copy.

Final dependency evidence:

- 495 affected object providers / 1,746 header-closure units staged.
- 1,746/1,746 closure units passed strict canonical comparison; all 495/495
  object receipts were fresh and matched the final migrated inputs.
- A second strict replay covering 1,747 units across the 495 affected objects
  also completed with 1,747/1,747 exact and zero failures.
- The independent VM leaf verifier passed 8/8 leaves (305/305 bytes),
  including the 43-byte Color3 constructor, the 29-byte Timer assignment,
  four Angle interpolation leaves, and two Animation speed setters.
- `AnimationDrawBoss` passed its full 5,993-byte canonical unit and the
  independent native CFG/dispatch audit.
- `scripts/build.py --check`, `scripts/validate-tracking.py --require-target`,
  and the focused VM/draw-Boss verifiers all passed.

No full-project cold replay was run. Only the captured shared-header
dependency closure, the VM Boss, and its independently required leaf set
were strictly replayed. The accepted source/configuration migration is
committed as `d5d812f3` (`gpt-web: install exact native Animation VM
reconstruction`). The original staged object/receipt pairs and pre-install
backup are retained under `.analysis/native-vm-migration-staging/` and
`.analysis/native-vm-migration-install-backup/` for audit/recovery.
