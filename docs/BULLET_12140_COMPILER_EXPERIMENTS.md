# Bullet::run_extended_commands compiler experiments

Target: `0x0047DCF0`, 12,140-byte original body, 34 primary opcode cases.
The function remains NONEXACT; this document records compiler experiments,
not exact credit.

## Pinned-MSVC probe

The focused translation unit is compiled alone with `/Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc`. No full cold replay is involved.

| Probe | Complete COFF contribution | Delta from original body + 212 table bytes |
|---|---:|---:|
| Initial natural C++ candidate | 12,448 bytes | +96 bytes |
| Signed index / cached opcode / single switch guard / native 64-bit shift | 12,380 bytes | +28 bytes |
| Explicit shared-pointer `get()` access | 12,388 bytes | +36 bytes |

The first revision made four compiler-visible corrections:

- `field_38` is compared as signed for the native `< 24` guard (`jl`, not `jb`).
- The opcode is materialized once and reused by the zero guard, 64-bit mask,
  and primary switch.
- The duplicate `opcode > 33` pre-check is removed; the switch default
  performs the native command-index advance.
- The explicit `opcode < 64` branch is removed. The natural 64-bit shift
  emits the original `__allshl` runtime call instead of an extra bounds path.

The subsequent metadata access change uses `metadata.get()->...` and
`spawned_metadata.get()->...`, rather than `shared_ptr::operator->`. Under
the pinned `/Ob0` profile this emits `_Ptr_base<EtamaArgInf>::get` calls,
which share the original 16-byte getter body at `0x0040C300`.

## Current verification

- `verify-bullet-command-call-coverage.py`: 34/34 primary command IDs remain
  represented in the natural C++ switch; its source check accepts both reference
  and pointer member syntax for the command record.
- The current focused object has a 12,344-byte complete contribution: 12,131
  executable body bytes, one compiler-emitted alignment byte, and the three
  real 34+8+11 switch tables. The native contribution is 12,352 bytes; the
  executable-body gap is 9 bytes and 11 instruction heads.
- `verify-bullet-command-candidate-roles.py` verifies 210/210 REL32 targets in
  original call-site order, all 53 switch entries and alias partitions, 34/34
  primary opcodes, and reports the remaining stack/relocation/body differences.
- The current frame is 0x534, matching native 0x534; body DIR32 count is 40
  versus 38 native PE HIGHLOW fields. The parent remains NONEXACT and receives
  zero byte credit.

## Command-13 pointer and selector convergence (2026-12-06)

The maintained source keeps the current command as `const BulletCommand*`.
This is the address of the live 44-byte PMR-vector element, not pointer punning.
The command-13 sequence advances that cursor by one record before incrementing
`field_38`, then reads the following record through the advanced cursor.
Command 27's two-record payload uses the same typed pointer relationship.
Under the pinned `/Od /Ob0` profile this restores the native 153-instruction
command-13 block and the `0x534` parent stack frame.

The speed selector is spelled in native comparison order:
`native_selector_min >= command->operand_08 ? speed : command->operand_08`.
The COFF relocation for its constant load names
`?native_selector_min@th20@@3MB`; the native PE load is from `0x56FD80`.
The cancel-after-fire operand remains a raw `std::uint32_t` word: converting
it to `bool` increased the handler to 162 instructions and reduced native
instruction correspondence. The candidate and native each have 153 opcode-13
instruction heads; the cleanup-tail CFG still differs by one branch/NOP.
An explicit two-branch `continue` probe restored the normal-path cleanup/jump
shape but added a four-instruction cleanup path, so it was not adopted.
C++17 and C++20 produced identical output for this block; `noexcept` experiments
on the cancel/fire declarations did not change the cleanup frontier. The
handler and parent remain NONEXACT; these experiments award no byte credit.

## Opcode-27 Laser branch reconstruction (2026-12-06)

The native discriminator at `BulletCommand+0x10` is read as an integer and
selects type 0 or type 1. It is not a floating-point comparison. The two
handlers construct different typed parameter records and have different
native lifetimes:

- Type 0 copies the PMR command vector and Bullet position, then reads the
  current record's type/color/cancel word and angle/speed operands. It advances
  the command pointer by exactly one 44-byte record before updating `field_38`
  and reading the following record's fields. Both cancel and non-cancel paths
  continue the command loop.
- Type 1 initializes its flags from the low byte plus bit 1, copies position
  and type/color, extracts the cancel bit and command index with signed shifts,
  performs the three-threshold angle selection, then advances the pointer before
  copying the four timing words and the width/radial-offset fields. Both
  cancel and non-cancel paths destroy the parameter record and continue the
  command loop; neither path returns from the function.

The maintained C++ source now expresses these as separate natural `if/else`
branches. The Type-1 angle-selection condition is written in the positive
player-selection form (`angle >= player_hi && angle < wobble_lo`), rather than
its negative disjunction. This is important under x86 `COMISS` unordered
flags: the native branches to the raw-angle arm for an unordered operand, and
the positive form preserves that behavior. It also makes MSVC emit the exact
native operand order: `COMISS angle, player_hi; JB raw_angle`, then
`COMISS wobble_lo, angle; JBE raw_angle`. Reversing the C++ comparison
operands alone was canonicalized back to the previous sequence; a stack-local
angle probe also changed the frame to `0x53C` and was rejected. The positive
form retains the `0x534` frame and the existing 210/210 call-role proof. A
bounded 38-byte comparison of candidate offset `0x2056` against native VA
`0x0047FD4F`, after normalizing the two COFF DIR32 fields, is byte-identical.

The original PE settles the Type-1 exit semantics: the call at
`0x0047FF0C` is followed by a cancel branch at `0x0047FF2F` and a no-cancel
branch at `0x0047FF54`. Both execute `LaserType1Parameters` destruction; the
no-cancel path jumps through `0x0047FF67` to the loop header at `0x0047DD36`.
The earlier source `return` was therefore incorrect. A pinned 19.44 `/Od /Ob0`
scratch compile using `if (cancel_after_fire != 0) cancel(0); continue;`
retains 210/210 E8 roles, all 53 switch aliases, all 34 primary opcodes and
the native `0x534` stack frame. Its body is 12,127/12,140 bytes and 2,479/2,490
instruction heads, with 40 in-body DIR32 fields versus 38 native PE HIGHLOW
fields. This is a semantic correction, not an exactness claim.

A nested C++ `switch` probe preserved the branch semantics but
introduced an extra destructor cleanup call and enlarged the frame to `0x53C`.
The `if/else` form restores the native `0x534` frame and the full 210-call
target sequence. Remaining differences are still material: the type-0 normal
cleanup is shared in the candidate where the native has distinct exit blocks,
the type-1 threshold compares have different operand ordering. At this
intermediate probe snapshot, the parent had a 13-byte / 11-instruction body
gap and 40 candidate DIR32 fields versus 38 native PE HIGHLOW fields. No
exactness or byte credit was claimed; later cleanup/sentinel/integer-operand
experiments are recorded below.

## Command sentinel, integer timer operands, and split Laser cleanup (2026-12-06)

The native loop checks the 32-bit command opcode at `BulletCommand+0x20`
for zero immediately after the vector lookup. Ghidra expresses this as
`if (local_194 == 0) goto LAB_00480c3f`; the machine code is the compare and
exit branch at `0x0047DDC2..0x0047DDCB`. The zero opcode is a stream terminator,
so the earlier natural-C++ dispatcher was missing this early return even though
its switch table still contains the unreachable opcode-0 body. The separate
flags check at `BulletCommand+0x24` remains conditional on a zero flags word.

The native operands for opcodes 8, 11, 26 and 30 are consumed as 32-bit integer
words, not converted from IEEE floats. In particular, the native decompiler
shows `(int)local_188[4] < 1` for opcodes 26 and 30, and the original instructions
compare the word at `+0x10` directly against zero (`0x0047EFE1` and
`0x0047F069`). Opcode 8 copies the raw word into its timer; opcode 11 passes the
raw integer to the sound request. The source now uses `operand_10` for these
paths, avoiding the extra `CVTTSS2SI`/`COMISS` sequences produced by the float
aliases.

The Type-0 and Type-1 Laser records now use nested natural C++ scopes. A cancel
branch performs `cancel(0)` and continues from inside the object scope; the
non-cancel path exits the scope and jumps to a shared `laser_command_done`
continuation. This makes MSVC emit the two distinct destructor paths per type
and the shared normal-completion loop exit found in the original CFG. RAII
still owns all destruction; no assembly, padding, or synthetic bytes are used.

At this intermediate checkpoint, a fresh pinned 19.44 `/Od /Ob0` object
passed 210/210 E8 target/order checks, 53/53 switch-table alias relationships,
and 34/34 primary opcode coverage. The stack frame was `0x534`, and in-body
DIR32 relocations were 38/38 against the native PE HIGHLOW count. The body was
12,127/12,140 bytes and 2,481/2,490 instruction heads. Subsequent dispatch and
operand-order experiments are recorded below.

## Laser dispatch, enemy-animation order, and repeat-state CFG (2026-12-06)

The opcode-27 subtype dispatch now uses a natural nested C++ `switch` with
separate scoped Type-0 and Type-1 parameter objects. MSVC emits the native
`== 0` / `== 1` comparison order before either constructor, without an extra
EH cleanup call or stack-frame growth. Cancel paths continue from inside their
object scopes and run the matching destructor. On normal completion, Type-0
falls through to the same loop-exit block as the default case; Type-1 uses a
separate loop-exit block, matching the native CFG.

The opcode-9 high-bit animation-file path obtains the enemy controller
before reading the type/script operands, resolves the animation file before
loading the script operand, and materializes the animation pointer in its own
local before staging the `load_script` arguments. The low-bit style path uses
the signed 32-bit command operand directly for `bullet_radius` and
`type_to_script`, and uses the masked `field_4e` member directly for color
lookups rather than introducing redundant `type` and `color` locals. The
child-script condition and second load both index `bullet_styles` with the raw
32-bit command operand; the file pointer is materialized before the second
child-script load, matching the native argument-staging order. These are
source-level lifetime and operand-width corrections, not just call-multiset
matches.

Opcode 16 now uses the signed 32-bit `operand_14` value. Its non-positive path
sets `field_38` from `operand_10`; positive repeat handling tests `field_3c`
for zero and one in native branch order, then decrements the remaining count
on the other path. This removes the prior float-to-integer conversion and the
unsigned 16-bit comparison. The one-count path resets `field_3c` and leaves the
switch through its native common tail.

At the preceding checkpoint, a fresh pinned 19.44 `/Od /Ob0` object passed
210/210 E8 target/order checks, 53/53 switch-table alias relationships, and
34/34 primary opcode coverage. The stack frame was `0x534`; in-body DIR32
relocations were 38, matching the native PE HIGHLOW count. That snapshot was
12,117/12,140 bytes and 2,480/2,490 instruction heads. The newer split-loop-
exit experiment below supersedes those body metrics.

## Opcode-10 conditional cancel-script update (2026-12-06)

The native opcode-10 case compares the raw `BulletCommand+0x10` dword with 1
and, on equality, writes `-1` to `Bullet+0x34` before calling `cancel(0)`. The
sequence is at `0x0047F691..0x0047F6B6`. The source now preserves that state
transition using the signed 32-bit operand alias, then executes the existing
natural C++ cancel call. This corrects the prior note's misattribution to
opcode 9: the sequence is the primary opcode-10 case immediately after the
opcode-9 branch. It introduces no new helper call.

## Opcode-9 raw operands and argument staging (2026-12-06)

The high-bit path now gives the animation pointer a local lifetime before
`load_script`, matching the native stack staging for the two call arguments.
The low-bit path no longer stores the command type or color into extra locals:
`bullet_radius` and `type_to_script` consume the signed 32-bit command operand
at their native use sites, while color lookups consume `field_4e` directly.
The child-script test and reload both use the full 32-bit command operand as
the style index. Inside the true branch, the file pointer is obtained first,
then the child-script value is loaded into its own local before `spawn`.
This reproduces the native re-read after `bullet_controller()` rather than
reusing a pre-call local value.

At the previous checkpoint, a fresh pinned 19.44 `/Od /Ob0` compile passed
210/210 E8 target/order checks, all 53 switch-table alias relationships, and
34/34 primary opcode coverage. That snapshot was `0x534` stack frame,
12,160/12,140 bytes, 2,491/2,490 instruction heads, and 39/38 in-body
DIR32/PE HIGHLOW relocations. Opcode 29's branch correction below supersedes
those metrics.

## Opcode-29 unordered comparison and radius lifetime (2026-12-06)

Opcode 29 now expresses the negative-radius branch first, with a local radius
value used for both size stores. The source condition is `operand_00 < 0.0f`;
MSVC emits `xorps xmm0,xmm0`, `comiss xmm0,[command+0]`, and `jbe` to the
non-negative branch, exactly matching the native compare operand order and
branch target. The negative branch spills the `bullet_radius` result to the
native local before writing both size members. This also removes the prior
`__real@00000000` DIR32 relocation: the candidate's in-body relocation count
is now 38/38 against the native PE HIGHLOW count.

The fresh pinned 19.44 `/Od /Ob0` candidate at this checkpoint passed
210/210 E8 target/order checks, 53/53 switch-table alias relationships, and
34/34 primary opcode coverage. The body was 12,153/12,140 bytes and
2,495/2,490 instruction heads; the frame was `0x52C` versus native `0x534`.
The shared-loop-tail correction below supersedes these body metrics.

## Opcode-25 shared loop tail (2026-12-06)

Opcode 25 was initially routed through the shared post-switch increment.
The later call-bounded disassembly shows that this is not the native topology:
the native case stores `draw_group`, increments `field_38` locally, and jumps
back to the loop head. The current source restores that case-local increment
and `continue`; the opcode-25 region now matches native at 75/75 bytes and
19/19 instruction heads. The historical shared-tail experiment is retained
here as a superseded result, not the current implementation.

## Opcode-23 position lifetime and opcode-6 pointer spills (2026-12-06)

The native opcode-23 block loads the three `Bullet+0x64/0x68/0x6C` position
words into separate stack locals before calling `BulletExtendedCommands::at(12)`.
It then adds `0x18` to the returned `ExtendedCommand*` and copies the three words
through the destination. Production source now expresses the same value lifetime
as `commands.at(12).vector_18 = position`; under C++20 sequencing, pinned MSVC
materializes the three-word copy before the `at(12)` call. This restores the
native pre-call load order and integer-word copy shape. The fresh object passes
210/210 E8 target/order checks, 53/53 switch-table alias relationships, and
34/34 primary opcode coverage. The body is 12,139/12,140 bytes, with 2,493/2,490
instruction heads, 38/38 in-body DIR32/PE HIGHLOW relocations, and a `0x53C`
frame versus native `0x534`. The opcode-23 dataflow and flag-mask opcode reload
are now aligned with native. The parent remains NONEXACT: three extra
instruction heads, a one-byte body deficit, and an eight-byte frame overrun
remain.

Opcode 6 uses explicit lvalue captures so each `at(4)` call precedes its
constant load. Pinned MSVC still spills the returned pointer to a local and
reloads it, while native keeps the `at()` result in a register and writes at
`+0x18/+0x1C`. Reused pointers, nested reference scopes, structured bindings,
register hints, `std::move`, and forced-inline helper probes did not remove the
spills. A `memcpy` intrinsic preserves call-before-load order and removes the
pointer spill, but emits integer `mov` stores and changes the instruction count;
it is not adopted. Keep this natural lvalue form until a compiler-native
expression matches the target sequence.

## Type-27 scoped switch and distinct loop exits (2026-12-06)

The Type-0 and Type-1 `Laser*Parameters` objects now live in independent nested
case scopes. The switch emits direct equality branches to the two constructors;
there are no label trampolines and no additional destructor call. Type-0 normal
completion falls through to the default label and then a shared `laser_type0_done`
loop exit. Type-1 normal completion branches to `laser_type1_done`. Cancellation
continues from inside each object scope, so the destructor runs before the loop
continues. This matches the native distinction between Type-0/default and
Type-1 normal exits while preserving the native `0x534` stack frame.

A fresh pinned 19.44 `/Od /Ob0` compile from the production source passes
210/210 E8 target/order checks, 53/53 switch-table alias relationships, and
34/34 primary opcode coverage. The frame is `0x534`; in-body DIR32 relocations
are 38/38 against native PE HIGHLOW fields. The body is 12,119/12,140 bytes
and 2,479/2,490 instruction heads. The parent remains NONEXACT: the remaining
21-byte / 11-head body gap and exact relocation positions are unresolved.

## Language-mode experiment

A minimal pinned-MSVC probe confirms that `/std:c++20` sequences the assignment
right operand before the left operand, while `/std:c++14` emits the legacy
left-first order seen in the native opcode-6 default-coordinate stores. The
full dispatcher cannot use `/std:c++14` with the installed 14.44 STL: even
with `_HAS_CXX17=1`, the PMR headers require C++17 language constructs. No
production language-mode change was made. Opcode 6 remains a compiler-order
mismatch, not a reason to use assembly or synthetic padding.

## Native flag-mask opcode reload (2026-12-06)

The 64-bit ignored-flag mask now shifts by `command->opcode` directly rather
than reusing the cached `opcode` local. This restores the native reload sequence
(`mov ecx,[command]`, then `mov ecx,[ecx+0x20]`) before `__allshl`, matching the
native instruction order across the complete guard block. The fresh object
passes 210/210 E8 target/order checks, 53/53 switch aliases, 34/34 primary
opcode coverage, and 38/38 in-body relocations. The flag-mask block matches
native instruction-for-instruction.

Opcode 7's sentinel branch now calls
`context->player()->direction_to(position)` directly rather than spilling a
`Player*` local. This removes the pointer reload and restores the native
register/dataflow shape around `0x47FD90`. A fresh compile after the flag-mask,
player-call, and opcode-33 tail changes is 12,135/12,140 bytes and
2,491/2,490 instruction heads; the frame remains `0x53C` versus native
`0x534`. The parent remains NONEXACT with a five-byte body deficit, one extra
instruction head, and an eight-byte frame overrun.

## C++ sequencing and intrinsic experiments (2026-12-06)

A fresh `/std:c++17` build is byte-for-byte equivalent to the production
`/std:c++20` candidate for this function: 12,136/12,140 body bytes,
2,492/2,490 instruction heads, `0x53C` frame, and 38/38 in-body relocations.
The language-mode change does not restore the native left-before-right
assignment sequence. `/std:c++14` remains unavailable with the installed 14.44
STL/PMR include closure; enabling `_HAS_CXX17` still exposes C++17-only library
constructs.

A three-word `std::memcpy` snapshot with `#pragma intrinsic(memcpy)` restores
the native `0x534` stack frame and retains 210/210 calls, 53/53 switch aliases,
34/34 opcode coverage, and 38/38 relocations. Its local word array is placed
near `EBP` rather than in the native deep stack slots, however, shortening the
body to 12,124/12,140 bytes while retaining 2,492/2,490 instruction heads.
It is not adopted over the direct aggregate assignment.

For opcode 6, `memcpy` intrinsic calls with `&commands.at(4).vector_18.x` as the
destination evaluate `at(4)` before the source load and remove the pointer
spill. The intrinsic emits integer `mov` loads/stores instead of native
`movss`, reducing the parent to 12,100/12,140 bytes and 2,486/2,490 instruction
heads (frame `0x534`). `std::copy_n`, `std::ranges::copy_n`, `atomic_ref`,
deferred-reference conversions, and immediately invoked lambdas all introduce
extra helper calls or stack temporaries. None is adopted. Moving the 64-bit
flag local between function and loop scopes also leaves the `0x53C` frame
unchanged.

## C++14 assignment-order and helper ABI probes (2026-12-06)

The direct C++20 form for opcode 6,
`commands.at(4).vector_18.x = native_screen_rect_inner_width_384_56cda4`,
loads the constant before the `at(4)` call and spills that float to a local.
The corresponding y assignment behaves the same. This candidate is
12,146/12,140 bytes with 2,491/2,490 instruction heads and a `0x53C` frame;
it is not closer overall than the production lvalue-reference form.

A C++14 compile using a local PMR compatibility shim changes the source
sequencing as expected: the direct assignment evaluates `at(4)` before loading
the width/height constants. It still does not reproduce the native local
sequence. For x, the shim build emits `call at(4)`, `add eax,0x18`, spills and
reloads that adjusted address, then loads the constant and stores through
`[eax]`; y has the analogous `+0x1C` address materialization. Thus C++14 fixes
the RHS/LHS order but does not remove MSVC's address temporary. The shim also
changes the PMR allocator/template implementation: the whole candidate is
10,093/12,140 bytes and 2,178/2,490 instruction heads, with a `0x2B4` frame
and seven E8 target-order mismatches. It is a local compiler experiment, not
a production candidate.

The installed 14.44 PMR header is not directly usable under `/std:c++14`.
Enabling `_HAS_CXX17` exposes C++17-only syntax throughout the STL include
closure (`type_traits`, `atomic`, `utility`, `tuple`, `vector`, `xmemory`,
`xstring`, `memory`, and related headers). A local compatibility shim can
compile the function, but cannot preserve the real PMR implementation or its
code generation. No production language-mode change was made.

## Opcode-4 subtype-7 selector branch (2026-12-07)

The native decompilation and disassembly establish a nested selector, not the
previous flat `else if` chain: when `operand_00 <= native_selector_min`, use
the Bullet `Angle` conversion; otherwise compare against
`native_selector_player_hi`, using the raw operand below that boundary and
`Context::player()->direction_to(position)` at or above it. The old source used
an incorrect literal `990.0f` for the player boundary. The production source
now uses the actual native constant and the inverted inner predicate
`operand_00 >= native_selector_player_hi` for the player path. That polarity is
important to MSVC's CFG layout: it leaves the player call on the fallthrough
path and branches to the raw-operand store after the call, matching the native
branch topology. With this form, call-bounded regions 70–73 match native in
instruction counts and byte lengths: 9/49, 8/39, 5/22, and 12/67. Stack-slot
offsets, constant relocations, and branch displacements remain subject to the
parent's unresolved layout differences. A fresh `/Od /Ob0` compile retains the
210/210 E8 target order, 53/53 switch alias relationships, 34/34 natural-C++
opcode coverage, 2,492 instruction heads, and 38/38 in-body relocations. The
parent after the subsequent Opcode-27 Type-1 staging correction is
12,162/12,140 bytes with a `0x53C` frame. No volatile, inline
assembly, or padding workaround is adopted.

## Opcode-27 Type-1 laser angle staging (2026-12-07)

The Type-1 laser branch has the same native two-float staging pattern as the
Opcode-4 subtype-7 branch. Native control flow first selects the Bullet Angle
conversion when `operand_00 <= native_selector_min`; otherwise it stages a
branch-selected value in one local, copies it to a separate target-angle local,
and then stores the target into `LaserType1Parameters::angle`. The player path
must remain the fallthrough branch so the command-angle path is emitted after
the player-direction call. The production source now expresses that as a
nested `target_angle` / `selected_angle` pair with the player condition first.
The candidate retains the original 210/210 E8 target order and 53/53 switch
aliases. Call-bounded regions 145 and 147 now match native instruction counts
and byte lengths (12/58 and 58/337); the prior flat form was short by 16 bytes
in region 147. This source-shape correction adds two instructions and 16 bytes
to the whole parent; the current body is 12,162/12,140 bytes with 2,492/2,490
instruction heads and a `0x53C` frame. The 16-byte local mismatch is resolved,
but the parent still has a 22-byte overrun across other regions. No assembly or
padding is used.

## Opcode-27 laser loop exits (2026-12-07)

The separate `laser_type0_done` / `laser_type1_done` labels were redundant C++
control-flow scaffolding. Type-0 normal completion falls through to the
switch's `default` continue, while Type-1 normal completion reaches its own
continue; both cancel paths retain their immediate loop continuation. Replacing
the two `goto` labels with direct `continue` statements preserves all 210 E8
targets, all 53 switch aliases, all 34 natural opcode handlers, and the
2,490-instruction count, while reducing the parent by seven bytes from
12,162 to 12,155. The Type-1 exit call-bounded segment 152 is now 66/309 versus
native 67/305: one fewer instruction but four extra bytes remain in its branch
layout. The two direct continues produce separate jumps to the loop head;
native uses a shared short-jump trampoline. The parent frame remains `0x53C`.

## Opcode-13 owner-scope exit topology (2026-12-07)

The named allocator corrected the temporary owner slot but still left the
normal, non-cancel path's cleanup call falling through into the next switch
case in the candidate layout. Native has an explicit loop-back edge after each
of the two `shared_ptr` cleanup calls. Giving the allocator, owner, metadata
pointer, and shot parameters a dedicated inner scope, then placing the outer
loop `continue` after that scope, causes MSVC to emit the missing five-byte
loop-back edge on the normal path. Call-bounded region 131 now matches native
exactly at 11 instructions / 54 bytes; region 117 remains exact at 4 / 8.
The parent grows from 12,148 to 12,153 bytes and from 2,491 to 2,492 heads
because the previously missing native edge is now present. It remains
NONEXACT at 12,153/12,140 bytes, frame `0x53C`, with 38/38 in-body relocations,
210/210 E8 targets, 53/53 switch aliases, and 34/34 primary handlers. Eight
call-bounded regions remain open: 86, 87, 88, 89, 95, 97, 129, and 201. The
one-byte excess in region 129 is still the cancel-call return/cleanup-label
NOP. This is a source-scope/lifetime correction, not padding or assembly.

## Opcode-13 allocator object lifetime (2026-12-07)

The native opcode-13 preamble constructs the allocator-backed shared owner in a
stable eight-byte local: the native sequence zeroes that local with
`FUN_0040c080` (a `memset(this, 0, size)` helper) before the shared-owner
construction path. The previous temporary expression
`allocate_shared<ShotMetadata>(DebugAllocator<ShotMetadata>{})` caused MSVC to
place the related local at `ebp-0x1c`, three bytes away from the native
`ebp-0x20` object layout, and the pre-call argument setup was 11 rather than
8 bytes. Giving the semantically equivalent allocator object an explicit
case-local lifetime (`DebugAllocator<ShotMetadata> metadata_allocator{};`) moves
the temporary owner layout to the native stack slot and makes call-bounded
region 117 exactly 4 instructions / 8 bytes. The natural-C++ parent falls from
12,151 to 12,148 bytes while retaining 2,491/2,490 instruction heads,
210/210 E8 targets, 53/53 switch aliases, 34/34 opcode coverage, and 38/38
in-body relocations. The frame remains `0x53C`; the parent is still NONEXACT.
Remaining deltas are in regions 86, 87, 88, 89, 95, 97, 129, 131, and 201,
which still require source/compiler investigation. No assembly or padding is
used.

## Opcode-16 shared loop continuation (2026-12-07)

Native Opcode 16 routes its three ordinary loop-continuation outcomes through
a single local trampoline: a nonpositive operand stores the requested command
index; a zero counter loads the operand into `field_3c` and stores the index; a
counter above one decrements the counter and stores the index. Only the
`field_3c == 1` case resets the counter and exits the opcode switch rather than
continuing the command loop. The former source put a `continue` in each normal
branch, so MSVC emitted separate long jumps directly to the loop head. Expressing
the three normal outcomes as one `if / else if / else` chain followed by one
`continue`, while retaining the special switch `break`, makes MSVC emit the
native shared short-jump trampoline. Call-bounded region 152 is now exactly
67 instructions / 305 bytes, matching native. The full natural-C++ parent is
12,151/12,140 bytes with 2,491/2,490 instruction heads, frame `0x53C`, and
38/38 in-body relocations. The remaining body delta is 11 bytes across ten
other call-bounded regions; all 210 call targets, 53 switch aliases, and 34
primary opcode handlers still pass. No assembly or padding is involved.

## Opcode-6 lvalue lifetime and calling-convention matrix (2026-12-06)

The first `/Od /Ob0` production form used separate `float&` lvalues so the
two `at(4)` calls preceded their constant loads. It materialized each member
address (`add eax,0x18` / `add eax,0x1C`) and spilled/reloaded it. Replacing
those with separate block-scoped `ExtendedCommand&` object references removes
the member-address additions and reduces the parent by four bytes and two
instruction heads. A fresh production compile is 12,146/12,140 bytes,
2,490/2,490 instruction heads, frame `0x53C`, and 38/38 in-body relocations.
The opcode-6 call-bounded regions improve from 10/52 and 13/68 to 9/50 and
12/66; native is 7/39 and 10/54. The adjusted-member-address adds are gone,
but each call still spills/reloads the returned `ExtendedCommand*` once.

Several other natural-C++ alternatives were compiled from isolated copies of
the same parent: no-argument and float-argument member setters, `const float&`
setters, `__fastcall` pointer setters, `__vectorcall` setters, write-through
proxies, and `__declspec(property)` setters. Under `/Od /Ob0` they either keep
the setter out of line; under `/Od /Ob1` they inline but still spill the object
pointer (and, for by-value setters, the float value). Container-taking
`__forceinline` helpers evaluate the C++20 assignment RHS before `at(4)`, so
they reverse the required order.
Applying `#pragma optimize("t", on)` to the parent does not change the spill
pattern. `#pragma optimize("gt", on)` can remove the spills in the opcode-6
block, but optimizes/restructures the entire 12-KB parent: the candidate
contribution falls to 6,151 bytes / 1,392 instruction heads and the canonical
210-call structure no longer matches. Optimizing only the helper definition
also leaves the parent pointer spills in place. None of these experiments is
adopted.

Other previously tested copy, range, atomic-reference, deferred-reference,
and immediately-invoked-lambda forms still add helper calls or stack
temporaries. Moving the 64-bit flag local between function and loop scopes or
removing its `alignas(8)` has no effect: the current frame remains `0x53C`.

## Opcode-33 fallthrough layout (2026-12-06)

Opcode 33 now explicitly falls through into the no-op/default label group
(5/14/28/default), which reaches the shared post-switch increment. The default
path therefore retains its increment-and-continue semantics without a separate
increment block. This aligns the tail region to 181/181 bytes and 40/40
instruction heads. The remaining byte-level tail difference is the destination
register of the final OR (`or edx, ecx` versus native `or ecx, edx`); the branch
relocations also remain shifted by the unresolved earlier body-size deltas.

## Opcode-24 spawn initialization and opcode-25 loop path (2026-12-06)

The native opcode-24 parent writes `EnemySpawn::field_0c` and `field_10` to zero
after setting health. Relying only on the out-of-line constructor did not emit
those parent stores. Explicit natural C++ assignments restore the exact
212/212-byte, 37/37-instruction call-bounded region.

Opcode 25's native block is not the shared post-switch increment: after writing
`draw_group`, it increments `field_38` and jumps to the loop head. Restoring
`++field_38; continue;` makes the 75-byte, 19-instruction region exact. A fresh
pinned 19.44 `/Od /Ob0` object retains 210/210 E8 target order, 53/53 switch
alias relationships, 34/34 primary opcode coverage, and 38/38 in-body
relocations. The full body before the opcode-6 object-reference adjustment was
12,150/12,140 bytes (10 bytes larger) with 2,492/2,490 instruction heads.
The current object-reference candidate is 12,146/12,140 bytes (six bytes
larger) with 2,490/2,490 heads; the stack frame remains `0x53C` versus native
`0x534`. Opcode 6 still has one pointer spill/reload per default-coordinate
store, and several other call-bounded regions remain open.

## Remaining source/compiler frontier

Opcode 27's Laser dispatch and cleanup topology match the native branch
order: Type-0/default normal completion shares one loop exit, Type-1 has a
separate loop exit, and both cancel paths destroy their scoped parameter object
before continuing. The Type-1 threshold operand order still matches the
original `COMISS` behavior. Opcode 9 follows the native raw-operand,
controller/file, and argument-staging order. Opcode 25 uses its native case-local
increment/continue path. Opcode 29 matches the native `xorps`/`COMISS`/`JBE`
branch and local radius lifetime. Opcode 23 now snapshots the three position
words before `at(12)` through aggregate assignment. A fresh production compile
is NONEXACT at 12,155/12,140 bytes with 2,490/2,490 instruction heads and 38/38
in-body DIR32/PE HIGHLOW relocations. Its stack frame is `0x53C`, eight bytes
larger than native. Opcode 24's spawn stores and opcode 25's loop path now match
native in their call-bounded regions; opcode 33 has the native fallthrough tail
shape apart from the OR destination register. Opcode 6's object-reference form
removes the adjusted-address adds but retains pointer spills. C++14 direct
assignment fixes evaluation order but still materializes the adjusted member
address; C++20 direct
assignment spills the RHS values, and `memcpy` removes the pointer spill only
by replacing native float moves with integer moves. The PMR shim also changes
the whole function's allocator ABI/code generation, so none of these forms is
adopted.

Command 13 now compiles to 153 instruction heads, matching the native 153;
the native block is 675 bytes and the candidate block is 674 bytes because
the switch target begins one byte later. The candidate selector load carries
a COFF DIR32 relocation to `native_selector_min`, the same native constant
at `0x56FD80`. Its remaining instruction-sequence mismatch is the cleanup tail:
the ordinary pointer-source form merges cleanup and emits a NOP where native
emits a loop jump. An explicit two-branch `continue` probe restores the native
normal-path cleanup/jump shape but adds a four-instruction cleanup path, so it
is not adopted.

Continue by comparing native stack-slot lifetimes and exception-state
transitions; do not alter already converged cases. The parent remains NONEXACT
until all 12,140 body bytes, complete contribution and relocation positions
pass the canonical comparator.


## Switch-exit layout and remaining call-bounded regions (2026-12-07)

Opcode 30 and Opcode 26 positive paths now use case-local break trampolines:
the positive branch jumps to a label immediately before that case's `break`,
while the non-positive branch retains its own increment-and-continue path.
This reproduces the native branch topology at the call boundaries: region 95 is
**27/27 instructions, 123/123 bytes** and region 97 is **24/24 instructions,
112/112 bytes**. These are native-equivalent natural C++ control-flow blocks,
not byte padding.

The no-op cases 5/14/28 and `default` now precede Opcode 23 in source order.
Opcode 33 ends with its own `break` instead of falling through to that group.
The compiler consequently emits the native separate default-to-switch-exit
branch before Opcode 23; region 201 is now **25/25 instructions, 113/113
bytes**. The combined fresh `/Od /Ob0` candidate retains 210/210 original E8
target order, 53/53 switch-table alias relationships, 34/34 primary opcode
coverage, and 38/38 in-body DIR32 relocations. With the later Opcode-13 cleanup
expression below, the parent is **12,161/12,140 bytes**, **2,494/2,490
instruction heads**, with frame `0x53C` versus native `0x534`; it remains
NONEXACT.

Only four call-bounded regions remain nonexact:

| Region | Native | Candidate | Focus |
|---:|---:|---:|---|
| 86 | 7/39 | 9/50 | Opcode 6 default X store |
| 87 | 10/54 | 12/66 | Opcode 6 default Y store |
| 88 | 7/35 | 7/34 | Opcode 6 following field store |
| 89 | 9/48 | 9/47 | Opcode 6 following field store |

Regions 95, 97, 129, 130, 131, and 201 are now exact. No whole-project cold
replay was run; validation was limited to the touched parent object, its
E8/role verifier, and its 210 call-bounded regions. The parent remains NONEXACT
until the complete 12,140-byte contribution and all relocation positions match.


## Opcode-13 cancel/cleanup sequencing (2026-12-07)

The cancel condition is expressed as the short-circuit expression
`cancel_after_fire && (cancel(0), cancel_after_fire != 0)`. It preserves the
original behavior: zero skips `cancel(0)`, nonzero invokes it, and the case then
exits the loop through the same scoped `shared_ptr` cleanup. Under the pinned
MSVC `/Od /Ob0` profile this removes the extra one-byte NOP immediately before
the native exception-state reset and shared-pointer destructor. The focused
cleanup entry region 129 is **2/2 instructions, 10/10 bytes**; regions 130 and
131 remain exact (4/16 and 11/54). The 210 E8 call sequence, all switch aliases
and all primary opcode roles remain verified.

Using the original nonzero value as the comma-expression result instead of the
literal `true` preserves region 129 while shrinking the parent by another six
bytes: **12,161/12,140 bytes**, **2,494/2,490 instruction heads**. This also
removes the 19 one-byte branch-distance shifts previously observed in later
call-bounded regions. Only Opcode-6 regions 86–89 remain nonexact. Continue
with Opcode 6; the parent is not yet exact.

## Opcode-6 typed-IL and x86 stack-allocation trace (2026-12-07)

A fresh `/Od /Ob0 /std:c++20` compile of the current parent was captured with
C1's typed-IL option and followed into the x86 C2 stack-allocation pipeline.
The C1 identifier segment contains two distinct `default_command` declaration
records at offsets `0x2AF78` and `0x2AF9F`, matching the two block-scoped
`ExtendedCommand&` bindings in the default-coordinate branch.

The live C2 trace reached Stack Allocation at RVA `0x0F7604` and the return
from wrapper 7 at `0x0F78B1`. After wrapper 7, the function object has
`+0x98 == 2`, `+0xA8` pointing to an 8-KiB local-metadata record, and
`+0x150 == 0xC811` (up from `0x4811` at Stack Allocation entry). The `+0x98`
value is a count in this object layout, not a record pointer. The `+0xA8`
record exposes `_cancel_after_fire` and `_spawned_metadata` names alongside
negative frame displacements; its complete field schema is not yet decoded.

The pool's linked records at `+0x330` and `+0x338` contain repeated identifiers
`0x092B`, `0x0837`, `0x0838`, and `0x0833`. These values also occur in C1's
segment 2, providing a concrete join key between the typed-IL stream and C2's
allocation records. The record graph has been captured at 4 KiB per node, but
the identifiers have not yet been mapped to physical registers or stack slots.

This trace narrows the next question: the C1 source-name table contains the two
reference declarations, while the post-wrapper local-metadata record exposes
only `_cancel_after_fire` and `_spawned_metadata`. The `at(4)` pointer spills
therefore need to be traced through C2's temporary/record graph rather than
attributed automatically to a named source local. A separate `/Od /Ob1`
`__forceinline` helper taking `Vector3&` and `const float&` still emits one
pointer spill/reload per default-coordinate store, so that form is not adopted.

## C2 register-allocation pass map for Opcode 6 (2026-12-07)

The pinned MSVC 14.44 c2.dll exposes pass labels in .rdata, and the
corresponding RIP-relative references map the later code-generation pipeline.
With the DLL image base 0x180000000, the following pass labels and dispatch
blocks are present:

| Pass label | Label-reference RVA | Dispatch block RVA |
|---|---:|---:|
| Build Interferences | 0x3E1236 / 0x61B076 | 0x0F7964 |
| Liveness | 0x415EA1 | 0x1B7DAB |
| SpillAvoid | 0x416215 | 0x1B7FDA |
| Post Spill | 0x416538 | 0x1B7EA3 |
| Insert Physreg Spills | 0x416606 | 0x1B7EDB |

The Liveness dispatcher at 0x1B7DAB passes the function object in RCX
and the phase indices in EDX/R8D to helper 0x1B5E80. Its subsequent
linked-node walk calls 0x1B80D4 for each node. SpillAvoid, Post Spill,
and Insert Physreg Spills are distinct phase blocks in the same larger
dispatcher, not independent C++ functions: the blocks share the surrounding
frame and branch into the common cleanup path. The Build Interferences
entry at 0x0F7964 also calls the small predicate helpers at 0x0F65F0 and
0x0F6690; those helpers inspect compiler-internal state and are not the
register allocator itself.

A live trace of Stack Allocation at 0x0F7604 still captures the target
function object and pool. However, GDB 15.0.50's Wine remote backend raises
finish_step_over: Assertion ecs->event_thread->control.trap_expected when
resuming from the stack-allocation breakpoint after C2 creates its worker
threads. The failure reproduces with sequential breakpoints and
scheduler-locking step; scheduler-locking on instead stalls the compiler's
worker pool. This is a debugger limitation, not evidence about the compiler's
spill decision. The pass map above is from static C2 disassembly and string
cross-references; no live Liveness/SpillAvoid state has yet been claimed.

The next trace should either constrain C2's worker count before process start
or use a debugger backend that can step over breakpoints with the C2 worker
threads active. Keep the existing natural-C++ opcode-6 source unchanged until
the live-range/spill cause is established.

## Rejected dirty Opcode-6 setter form (2026-12-07)

The two-file worktree experiment that replaced the scoped references with
`ExtendedCommand::set_vector_18_x/y(const float&)` was rebuilt under the
production `/Od /Ob0` profile before deciding its fate. Both setters remained
out of line and introduced two E8 targets absent from the native call sequence:
`?set_vector_18_x@ExtendedCommand@th20@@QAQXM@Z` and
`?set_vector_18_y@ExtendedCommand@th20@@QAQXM@Z`. The candidate-role verifier
rejects both call sites. This form is strictly unsuitable for the current
parent and is not retained; the previously committed block-scoped reference
form remains the better natural-C++ baseline for Opcode 6.

## Rejected Opcode-6 SSE setter experiment (2026-12-07)

A second dirty two-file variant used `_mm_load_ss` at the call site and
`__forceinline` `__m128` member setters that called `_mm_store_ss`. Under the
locked `/Od /Ob0` profile, MSVC still emitted out-of-line calls to
`set_vector_18_x` and `set_vector_18_y`, which are absent from the native call
sequence. It also retained the `at(4)` pointer spills, materialized each value
through an extra `movaps` stack temporary, and added `xorps`/`movss` setup.
The candidate-role verifier reports both setter calls as unmapped. The form is
rejected and the two source/header edits are reverted.

## Opcode-6 C2 stack-operand list scan (2026-12-07)

A breakpoint at C2 RVA `0x286165`, immediately after the stack-allocation
helper loads its node-list head, exposed a top-level `0x092C` node with 59
operand records followed by a `0x092B` sentinel. The operand descriptors carry
type tag `0x7245`; their `+0x70` field is the assigned frame displacement.
Across the captured operand records, only two nonzero frame displacements occur:
`-0x178` and `-0x518`. The `-0x360` and `-0x368` slots used by the two
`at(4)` pointer spills in the emitted object do not occur anywhere in this
stack-allocation operand list.

This separates the source-local stack layout from the remaining mismatch:
the two pointer spill slots are not assigned as ordinary operands by this
`0x2860A4` stack-allocation pass. They are introduced later, during register
allocation or final code generation. The operand descriptors' `+0x18` pointers
lead to C1 metadata chains, but those chains have not yet been decoded to
source names. The next useful trace is the later interference/register-allocation
path, following the temporary pointer's live range and physical-register
candidate mask rather than changing the source syntax again.


## 2026-12-07: serial live C2 allocator trace for Opcode 6

The current `Bullet::run_extended_commands` candidate was rebuilt from the
tracked source with the locked MSVC 19.44.35207 x86-target compiler and the
same `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`
probe profile. To make the remote GDB session deterministic, the debugger
changed four *in-process C2 instructions only* at the loaded `c2.dll` base:
RVA `0x1CE283`, `0x2990F3`, `0x2991E6`, and `0x41B8F9`. Each instruction reads
the compiler's worker count; replacing that read with `1` limited the compiler
to one C2 worker. `worker-winedbg.log` records one worker creation and a clean
worker exit. No compiler binary, tracked source, or compiler option was
changed by this diagnostic patch.

With the one-worker run, the following C2 boundaries were hit on the same
translation unit/function object:

| Stage | C2 RVA | Live hits |
| --- | ---: | ---: |
| Stack Allocation entry | `0x0F7604` | 1 |
| Build Interferences | `0x0F7964` | 1 |
| Interference helper A | `0x0F65F0` | 8 |
| Interference helper B | `0x0F6690` | 8 |
| Liveness dispatcher | `0x1B7DAB` | 1 |
| Liveness helper | `0x1B5E80` | 4 |
| Post Spill | `0x1B7EA3` | 1 |
| Insert Physreg Spills boundary | `0x1B7EDB` | 1 |

`SpillAvoid` (`0x1B7FDA`) and the candidate liveness-node entry (`0x1B80D4`)
were not hit in this run. The `Insert Physreg Spills` row records a live pass
boundary, not proof that this function inserted a physical-register spill.
The full GDB log and per-stage register/arena snapshots are retained under
`.analysis/draw-boss-session/c2debug/BulletRunExtendedCommands-op6-baseline-regalloc-allphases/`
and `.analysis/draw-boss-session/c2debug/regalloc-allphases-BulletRunExtendedCommands-op6-baseline-regalloc-allphases/`.

This is new evidence that the x64-host `c2.dll` pass blocks at
`0x1B7DAB`, `0x1B7EA3`, and `0x1B7EDB` really do execute while compiling this
x86-target translation unit. It supersedes the earlier provisional statement
in `ANIMATION_DRAW_BOSS_C2_DEBUG_TRACE.md` that those named passes belonged to
an unrelated path and were not reached by this unit. Keep the distinction:
these are functions in the x64-host compiler process, but the live run was
compiling the x86 `BulletRunExtendedCommands.cpp` object.

The trace also establishes a useful allocator boundary for the two default
float stores in Opcode 6. The pre-register-allocation stack-operand walk still
contains 59 operand records and does not contain the final candidate's
`[ebp-0x360]` / `[ebp-0x368]` pointer homes. The final code's two extra
pointer spill/reload pairs therefore are not ordinary named C1 stack locals
from that operand list; their exact creator within the subsequent C2
interference/liveness/register-allocation work remains open. The native
sequence for each default component is `call at(4)`, `movss xmm0,[constant]`,
`movss [eax+member],xmm0`; the current reference-local candidate saves and
reloads the `at(4)` result through those extra homes. This narrows the next
experiment to the lifetime/virtual-register representation of those two
pointers, not a broad source rewrite.

No production source was changed and no exactness credit is claimed by this
trace. The parent remains NONEXACT at 12,161/12,140 bytes with four extra
instruction heads concentrated in Opcode 6 regions 86-89.


## 2026-12-07: reference-home vs direct-assignment C2 graph comparison

A second controlled compile changed only the two Opcode 6 default-component
statements: the tracked reference-local form

```cpp
ExtendedCommand& default_command = commands.at(4);
default_command.vector_18.x = native_screen_rect_inner_width_384_56cda4;
```

was compared with the direct-member form

```cpp
commands.at(4).vector_18.x = native_screen_rect_inner_width_384_56cda4;
```

(and the corresponding `y` statement). Both were traced with the same locked
compiler profile and the same one-worker C2 instrumentation described above.
The reference-local output is 12,161 bytes / 2,494 instruction heads; the
direct-member output is 12,146 bytes / 2,491 heads. Both retain the 210 direct
call sites. In the reference-local output, the two `at(4)` return pointers are
stored/reloaded through `[ebp-0x360]` and `[ebp-0x368]`. In the direct-member
output, the constants are evaluated before the calls and held in float
stack-homes instead, so the returned `EAX` pointers can be used directly.

The important compiler result is that the normalized C2 `Build Interferences`,
`Liveness`, `Post Spill`, and `Insert Physreg Spills` data are effectively the
same between these two source forms. In particular, the captured Liveness
helper arrays (`R9`/`R10`) and the post-spill records are byte-identical after
normalizing heap/stack addresses. The later register-allocation graph is
therefore not showing extra interference or register pressure for the
reference-local version. The first persistent non-pointer metadata delta in
the function's `+0x48` record is a single qword (`0x13C` vs `0x144`), while the
prolog frame reservations are `0x58C` and `0x5A0` respectively. The exact
meaning of that record qword is still undecoded; do not label it a frame-size
field merely from its value.

This corrects the earlier working hypothesis that the pointer spill pairs
were caused by C2 register pressure during Liveness. The evidence instead
points to the source/front-end temporary-home representation created by the
named reference locals (or the earlier stack-allocation record that carries
them). The existing 59-operand `0x092C` walk still does not expose those two
homes, so the remaining task is to locate the separate local/temporary record
that contributes them. A `register` pointer spelling (MSVC warns that the
storage-class specifier is ignored) and a `__restrict` pointer spelling both
left the generated code unchanged.

The direct-member form is not adopted: although it is shorter, it moves the
constant loads before the `at(4)` calls and does not reproduce the native
instruction sequence. No production source changed in this comparison.


## 2026-12-07: reuse one Opcode 6 destination pointer and compare the C2 frame record

A focused source experiment replaced the two separately scoped
`ExtendedCommand& default_command` locals in Opcode 6 with one ordinary pointer
local that is assigned from `&commands.at(4)` before each component store:

```cpp
ExtendedCommand* default_command = &commands.at(4);
default_command->vector_18.x = native_screen_rect_inner_width_384_56cda4;
default_command = &commands.at(4);
default_command->vector_18.y = native_screen_height_448_56d7c0;
```

This is still natural C++, and it preserves the two independent `at(4)` calls
and the X-then-Y store order. The locked `/Od /Ob0` candidate still has 210
calls and the same 12,376-byte COFF function contribution, but the C1-generated
frame is eight bytes smaller: the after-Wrapper-7 function-object field at
`+0xB0` changes from `0x54C` to `0x544`, and the x86 prologue changes from
`sub esp,0x53C` to `sub esp,0x534`. The pointer's stack home is reused at
`[ebp-0x180]` instead of allocating the two separate homes used by the
reference-local candidate. Each component still has a store/reload pair for
that pointer, so this is a frame-allocation improvement, not an exact Opcode 6
body.

The C2 frame-record trace was also run for direct-member assignment,
one-reference-X, one-reference-Y, and the reused-pointer candidate. The
16-KiB `stack-entry-field-0a8.bin` snapshots have the same non-pointer qwords
across all four candidates; the differing qwords are process-specific pointer
values. In particular, the C2 function-object graph reached by the existing
Build Interferences, Liveness, Post Spill, and Insert Physreg Spills trace does
not change with these source forms. This agrees with the earlier same-graph
comparison: the choice between pointer homes and float-value homes is already
present before those C2 graph passes, rather than being introduced by a
candidate-specific interference edge or a later physical-register spill.

The remaining source-level distinction is therefore narrower: direct member
assignment makes the RHS float value live across `at(4)` and stores that value
in a stack home; a named reference makes the returned `at(4)` pointer live
across the constant load and stores that pointer in a stack home; reusing one
pointer local shares the home but still requires the spill/reload pair. The
native sequence keeps the `at(4)` result directly in EAX while loading the
constant afterward. The next useful investigation is the C1/front-end
lowering that creates these temporaries, not another broad C2 register
allocation sweep.

No production source was changed and no exactness credit is claimed by this
experiment. Opcode 6 regions 86-89 remain NONEXACT.


## 2026-12-07: per-reference Stack Allocation record and sibling-node trace

The earlier 59-entry `0x092C` operand walk was not a sufficient test for
whether a named reference had a stack home. A fresh set of one-function C2
traces captured the function object's `+0xA8` Stack Allocation record at the
actual x86 Stack Allocation entry (`C2 RVA 0x0F7604`) and again at Liveness and
Post Spill. The raw qwords at record offsets `+0x20` and `+0x28` change in a
strict per-reference pattern:

| Source form | Stack-entry `+0x20` | Stack-entry `+0x28` | Liveness `+0x20` | Liveness `+0x28` |
| --- | ---: | ---: | ---: | ---: |
| Direct member assignments | `0x35DD2` | `-0xD0` | `0x35E48` | `-0x10` |
| Only the x reference local | `0x35DD3` | `-0xD4` | `0x35E49` | `-0x10` |
| Only the y reference local | `0x35DD3` | `-0xD4` | `0x35E49` | `-0x10` |
| Both reference locals | `0x35DD4` | `-0xD8` | `0x35E4A` | `-0x10` |
| `#pragma intrinsic(memcpy)` ordering control | `0x35DD4` | `-0xD0` | — | — |

The values are raw record contents; the exact field schema is still not
claimed. The controlled one-reference builds are particularly useful: x-only
and y-only each move the `+0x28` cursor by four bytes at Stack Allocation
entry, while the two-reference source moves it by eight bytes. The `+0x28`
value is normalized to `-0x10` by Liveness. This is direct evidence that each
named `ExtendedCommand&` contributes a 32-bit local home before the later
register-allocation stages; it is not evidence of a physical-register spill.

**Correction to the initial interpretation:** `+0x20` is not a local-home
count. The `memcpy` ordering control has no reference locals and leaves the
`+0x28` cursor at the direct-assignment value `-0xD0`, but its raw `+0x20`
value is `0x35DD4`, the same value as the two-reference build. Thus `+0x20`
tracks some other front-end/stack-allocation metadata and must remain
unlabelled until its schema is decoded. Only the per-reference `+0x28` delta
currently supports the 4-byte-home conclusion.

A broader node-graph capture also followed the `0x092B` sibling node that the
original `0x092C` operand-only walk did not decode. Its reachable graph
contains `0x092D`, `0x092A`, and `0x0932` nodes. After pointer normalization,
the x-only and y-only graphs are identical, while the direct-member and
reference forms differ in several `0x092A`/`0x0932` records. The node kinds and
changed fields are retained in the ignored
`.analysis/draw-boss-session/c2debug/local-nodes-*` snapshots, but their schema
is not yet decoded and none is yet mapped uniquely to `[ebp-0x360]` or
`[ebp-0x368]`. Do not infer a local-variable meaning from the node-kind number
alone. This establishes a second metadata path worth tracing; it does not
replace the per-reference Stack Allocation evidence above.

### Sequencing controls

`std::move`/rvalue-cast forms do put the `at(4)` call before the eventual store,
but MSVC materializes the scalar into a float stack home before the call, so
they do not match the native load-from-global sequence. Placement-new forms
produce the desired `at(4)`-then-`movss` order, but retain an extra placement
`operator new` call and a pointer home; they are rejected.

A controlled `#pragma intrinsic(memcpy)` form is the first no-reference
expression tested that preserves the call-before-source-load order without a
pointer home:

```cpp
::memcpy(&commands.at(4).vector_18.x,
         &native_screen_rect_inner_width_384_56cda4, 4);
```

The emitted sequence is `call at(4)`, `mov edx,[native constant]`, then
`mov [eax+0x18],edx`; the y store is analogous. It has 210 direct call sites
and its COFF contribution is 12,344 bytes, but it uses integer `mov` rather
than the native `movss` load/store pair. It is an ordering control, not an
accepted implementation. Recasting the source/destination pointers as
`__m128*` and using `std::copy` did not improve the instruction form; the
latter also reintroduced helper calls. Atomic-reference and proxy-member
controls similarly introduce calls under the locked `/Od /Ob0` profile.

No production source was changed. The maintained reference-local source
remains intact pending a natural C++ expression that reproduces both the
native sequencing and the exact scalar SSE instructions.


## 2026-12-07: x-only vs y-only C1 typed-IL byte comparison

The earlier statement that the x-only and y-only experiments had the same
C1 record payload was too broad. A byte-for-byte comparison of the five
captured C1 typed-IL segments corrects that interpretation:

| Segment | x-only vs y-only |
| --- | --- |
| 0 (source/function identifiers) | 33 differing bytes in two runs; includes the one-character local-name change and capture-specific metadata |
| 1 (identifier records) | exactly one differing byte at `+0x2AF80` (`x` vs `y`) |
| 2 (typed expression/statement stream) | 228 differing bytes in eight runs, all within `0x96A6F..0x96B5F` |
| 3 (source/function mapping) | byte-identical |
| 4 (type/symbol records) | 80 differing bytes in ten 8-byte runs, consistent with capture-specific identifiers |

The segment-2 difference runs are:

```text
[0x96A6F, 0x96A87)  24 bytes
[0x96A89, 0x96A8C)   3 bytes
[0x96A8D, 0x96ABE)  49 bytes
[0x96ABF, 0x96AEB)  44 bytes
[0x96AEC, 0x96AF6)  10 bytes
[0x96AF8, 0x96B0F)  23 bytes
[0x96B13, 0x96B50)  61 bytes
[0x96B51, 0x96B5F)  14 bytes
```

This is a useful correction to the prior C2-only interpretation. The x-only
and y-only C2 `0x092A`/`0x0932` node graphs have the same pointer-normalized
topology, but their C1 typed expression streams are not identical. The
single-byte identifier change in segment 1 and the localized segment-2 delta
are now separate anchors for tracing how a local reference and its selected
member are represented before C2 constructs the graph. The segment-2 bytes
are still opaque: they have not yet been decoded into named C1 opcodes or
assigned to a specific expression, so this is not evidence that the differing
bytes alone cause the pointer home.

A reproducible comparator is now available as
`scripts/compare-c1-typedil-segments.py`. It reports segment hashes, changed
byte counts, and contiguous differing ranges without relying on heuristic
sequence alignment. The targeted comparison is:

```sh
scripts/repo-python scripts/compare-c1-typedil-segments.py \\
  .analysis/draw-boss-session/c2debug/il-segments-BulletRunExtendedCommands-op6-one-reference-x \\
  .analysis/draw-boss-session/c2debug/il-segments-BulletRunExtendedCommands-op6-one-reference-y
```

No production source was changed and no exactness credit is claimed. Opcode 6
remains NONEXACT; the maintained block-scoped reference form is unchanged.

## 2026-12-07: Opcode-6 native store order and C2 local-node differential

The native acceptance window for the default-coordinate branch is now pinned
from `resources/th20.exe`, not inferred from the reconstructed source. The two
stores are separate `at(4)` calls, and each returned pointer stays in EAX
through one absolute-address scalar load:

```asm
0047ee36  mov     ecx, [ebp-0x174]
0047ee3c  add     ecx, 0xa0
0047ee42  mov     [ebp-0x358], ecx
0047ee48  push    4
0047ee4a  mov     ecx, [ebp-0x358]
0047ee50  call    0x47c680                 ; at(4)
0047ee55  movss   xmm0, dword ptr [0x56cda4]
0047ee5d  movss   dword ptr [eax+0x18], xmm0
0047ee62  mov     edx, [ebp-0x174]
0047ee68  add     edx, 0xa0
0047ee6e  mov     [ebp-0x35c], edx
0047ee74  push    4
0047ee76  mov     ecx, [ebp-0x35c]
0047ee7c  call    0x47c680                 ; at(4)
0047ee81  movss   xmm0, dword ptr [0x56d7c0]
0047ee89  movss   dword ptr [eax+0x1c], xmm0
```

The required shape is therefore **two calls, two post-call absolute `movss`
loads, two direct `[eax+member]` stores, and no saved `at(4)` result**. The
native order is not one shared `at(4)` result reused for both coordinates.

### Source-form controls under the pinned `/Od /Ob0 /std:c++20` profile

The following are compiler experiments only; none changed the maintained
production source:

| Source form | Observed result | Decision |
|---|---|---|
| Direct member assignments | Global values are loaded before `at(4)`; stores use EAX directly | Reject: wrong order |
| Separate `ExtendedCommand&` locals | Correct `at(4)`-before-global ordering, but each reference is materialized in a stack home and reloaded | Reject: pointer lifetime differs |
| Separate `float&` / `float*` locals | Same ordering and pointer-home problem as the object reference | Reject |
| One `Vector3&` local for both stores | One `at(4)` call and one saved pointer reused for x/y | Reject: native has two calls |
| No-argument member setters | The `/Od /Ob0` profile emits an out-of-line helper call; separate setters also call `at(4)` separately | Reject: extra call |
| Setter with pointer/reference argument | C2 hoists the scalar read before `at(4)`; volatile variants still introduce a helper call | Reject |
| Template helper and lambda controls | Add helper/lambda call and/or pointer home; do not recover the native window | Reject |
| Comma-expression controls | Preserve an extra `at(4)` call on the right-hand side, then call `at(4)` again for the store | Reject: duplicate call |

A `/std:c++14` probe was also attempted to test the pre-C++17 assignment
sequencing rule. This translation unit cannot compile in that mode: its current
headers require C++17 library facilities such as `std::pmr`, and enabling the
MSVC `_HAS_CXX17` library switch under `/std:c++14` then fails in the C++17
library headers. The pinned `/std:c++20` and `/std:c++17` direct-assignment
controls both lower the scalar load before the destination `at(4)` call.

### C1 identifier-to-expression links and C2 graph comparison

The C1 identifier segment gives a direct anchor from local names to segment-2
records:

- The maintained two-reference source has two `default_command` records at
  segment-1 offsets `0x2af78` and `0x2af9f`, linked to segment-2 offsets
  `0x6abac` and `0x6abaf`.
- The x-only and y-only controls each have one corresponding local record at
  `0x2af78`, linked to segment-2 offset `0x6abae`.
- In the x-only and y-only C2 captures, pointer-normalized local-node graphs
  are byte-identical: 27 nodes, the same node-kind counts, and zero differing
  node records. This confirms that changing x to y changes the selected
  coordinate expression, not the local-node topology.
- Direct assignment and one-reference controls also have 27 nodes with the
  same traversal topology, but eight node records differ after pointer
  normalization. Most of the scalar metadata differences occur in `0x0932`
  and `0x092a` nodes. Their exact compiler-internal field meanings remain
  undecoded; the values are recorded as evidence, not assigned speculative
  names.

The graph comparison is reproducible with:

```sh
scripts/repo-python scripts/compare-c2-local-node-graphs.py \\
  .analysis/draw-boss-session/c2debug/local-nodes-BulletRunExtendedCommands-op6-one-reference-x \\
  .analysis/draw-boss-session/c2debug/local-nodes-BulletRunExtendedCommands-op6-one-reference-y
```

The tool normalizes pointers to captured nodes to stable node IDs and collapses
other process-heap pointers to an opaque marker. It compares captured local
node structure and scalar metadata; it is diagnostic and does not award
exactness.

### Current conclusion and next compiler question

Opcode 6 remains **NONEXACT**. The maintained block-scoped reference source is
unchanged. The target's key property is not merely the `movss` instruction: it
is that each `at(4)` call returns directly into the store's base register and
that the global scalar load is delayed until after that call. The next step is
to trace the differing `0x0932` / `0x092a` metadata through the relevant C2
allocation and lowering consumers, then find a natural source expression that
preserves the two-call order without introducing a reference/pointer home.
No ASM, padding, or full cold replay was used.

## 2026-12-07: C2 node-kind scan and `0x0837` metadata follow-up

The C2 DLL itself now provides a second independent anchor for the local-node
records. In the pinned `c2.dll`, the function at image RVA `0x1662c` walks a
linked node list, branches on node kinds `0x0932` and `0x0933`, reads the
16-bit field at node offset `+0x30`, and stores that value into thread-local
compiler state at offsets based on `+0xf99c` / `+0xf990`. This establishes
that `+0x30` participates in C2's local-node bookkeeping. It does **not** yet
prove that this number is the same namespace as the compact C1 identifier
byte; those IDs must not be equated without a direct join.

The function at image RVA `0x1aaa8` constructs a node with kind `0x0837` and
stores its input pointer at `+0x40`. Thus `0x0837` is a real C2 node kind,
not a padding value or an arbitrary stack-slot number. Other C2 code checks
for kinds `0x0838` and `0x083c`; their semantic names are still open.

The targeted Stack Allocation graph gives a reproducible field-level
differential between direct assignment and one-reference source forms:

| Node | Field | One-reference | Direct assignment |
|---|---:|---:|---:|
| `0x0932`, local node ID 2 | `+0x98` / `+0xa0` | zero / zero | `0x1000100000837` / `0x61004` |
| `0x0932`, local node ID 3 | `+0x98` / `+0xa0` | zero / zero | `0x1000100000837` / `0x61004` |

The `0x0932` and `0x0933` graph nodes also carry local-node IDs at `+0x30`
(1–6 in this captured subgraph). Their exact relationship to source-level
reference lifetimes is not yet decoded. The new inspection helper prints
these fields without assigning speculative names:

```sh
scripts/repo-python scripts/inspect-c2-node-kind-fields.py \\
  .analysis/draw-boss-session/c2debug/local-nodes-BulletRunExtendedCommands-op6-one-reference-x \\
  --fields 0x8,0xc,0x30,0x50,0x58,0x78,0x80,0x98,0xa0
```

A separate live trace of the `0x1662c` scanner sees a broad 256-node list on
its first hit, followed by smaller lists. That first list is an aggregate
compiler structure, not the 27-node per-function Stack Allocation graph. It
is therefore not safe to join its `+0x30` values directly to the C1 local
records yet. The next step is to identify the per-function context in this
scanner and correlate it with the `0x092c` root captured at Stack Allocation.

No production source was changed. Opcode 6 remains NONEXACT; the current
reference form is retained while the C2 field meanings and per-function join
are investigated.

### `/Od /Ob0` restrict-pointer control

A final source-level control used block-scoped `ExtendedCommand* __restrict`
(and `const __restrict`) pointers, plus a `Vector3* __restrict` variant. All
compiled successfully, but the Opcode-6 default branch retained the same
shape as the ordinary pointer-local control: each `at(4)` result was stored to
a frame slot, reloaded, and only then used for the `movss` store. The compiler
also kept the scalar load after the call, so this isolates the remaining
mismatch to the pointer home rather than evaluation order. `__restrict` and
`register` did not make the result stay in EAX; none of these variants is
promoted.

## 2026-12-07: Opcode-6 assignment sequencing is language-mode sensitive

A minimal MSVC 19.44.35207 x86 control isolated the central ordering difference
without relying on the larger translation unit. With `/Od /Ob0`, this source:

```cpp
commands.at(4).vector_18.x = native_x;
commands.at(4).vector_18.y = native_y;
```

emits `call at(4)` before the global scalar load under `/std:c++14`. The same
source under `/std:c++17` and `/std:c++20` loads each global first, homes the
float in a stack slot, then calls `at(4)` and reloads the float. The latter is
the language-mandated assignment sequencing introduced in C++17; MSVC's
pre-C++17 ordering in this control is the ordering present in the TH20 native
function.

A direct-intrinsic attempt using `_mm_store_ss(&commands.at(4).vector_18.x,
_mm_load_ss(&native_x))` does not fix the C++20 ordering. MSVC evaluates the
source value first, then calls `at(4)`, materializes the destination address
with an extra `add eax, 0x18`, and uses a 16-byte `movaps` temporary. The
intrinsic form is rejected.

The source form that best explains the native default branch is two separate
block-scoped references to the *wrapper object*, not references to the returned
`ExtendedCommand`:

```cpp
{
    BulletExtendedCommands& default_commands = commands;
    default_commands.at(4).vector_18.x = native_screen_rect_inner_width_384_56cda4;
}
{
    BulletExtendedCommands& default_commands = commands;
    default_commands.at(4).vector_18.y = native_screen_height_448_56d7c0;
}
```

A C++14 probe of this form produces, for each component, the native structural
sequence: materialize the `BulletExtendedCommands` object pointer in a
per-expression stack home, push index 4, reload `this`, call `at(4)`, load the
absolute global with `movss`, and store directly through EAX at `+0x18` or
`+0x1c`. The two homes and register choices differ from the target's exact
`[ebp-0x358]` / `[ebp-0x35c]` and ECX/EDX sequence, but the result pointer is
not spilled and the global load follows the call. By contrast, C++14 direct
member assignments have the correct call/load/store order but do not create
the two object-pointer homes; block-scoped `ExtendedCommand&` locals home the
*returned* pointer and are also unsuitable.

The full translation unit was also compiled in C++14 mode with a temporary,
build-only compatibility header for the project's C++17 `std::pmr` declarations.
This is a compiler-behavior probe, not a maintained build configuration: the
compatibility header is not committed and its object is not eligible for strict
comparison. Its complete function contribution is 10,344 bytes versus the
native 12,140-byte extent, so no prefix comparison or exactness credit is
claimed. The maintained production source remains unchanged.

### Next decision

The remaining question is whether the target's translation unit was compiled
under pre-C++17 sequencing, or whether an equivalent source construct under the
repository's C++20 profile can preserve the same natural expression order. The
next useful experiment is to verify the source-specific build/profile path and
the `BulletExtendedCommands` wrapper's C1/C2 local records. Do not change the
production translation unit's language mode or add the temporary PMR shim until
the complete owner/relocation comparison explains the rest of the function.

## 2026-12-07: the wrapper-reference source form has a distinct C2 local record

The earlier C++14 experiment used a temporary PMR compatibility header whose
allocator model was too small to trust as a production substitute. A second
probe now mirrors the MSVC 19.44 `memory_resource` virtual layout and the
`polymorphic_allocator` member layout and operations used by this translation
unit. Compile-time checks confirm the MSVC container sizes used here:
`pmr::string` 28 bytes, `pmr::vector` 16, `pmr::list` 12,
`pmr::forward_list` 8, `polymorphic_allocator<int>` 4, and
`memory_resource` 4. This improves the experiment's ABI discipline, but does
not turn the shim into a maintained replacement for the MSVC standard library.

Under `/std:c++14 /Od /Ob0`, the wrapper-reference form still emits the native
opcode-6 store sequence. The full parent contribution remains 10,344 bytes
against the original 12,140-byte extent, with 210 direct calls; the remaining
whole-function mismatch is therefore not explained by container object sizes
alone. No prefix comparison or exactness credit is claimed.

C2 graph captures isolate the source-form difference. Under the same C++14
mode and the same compatibility declarations, direct member assignment and
the two block-scoped `BulletExtendedCommands&` references each produce 28
local nodes with the same node-kind counts. In the wrapper-reference graph,
two `0x0932` nodes carry stack-slot references at `+0x118` (node #11) and
`+0x160` (node #14); the corresponding fields are zero in the direct-assignment
graph. These two records correlate with the two container-pointer homes in
the generated wrapper-reference code. The `0x092B` node #17 also changes when
the local is changed from `ExtendedCommand&` to `BulletExtendedCommands&`, but
only at byte `+0x148` (`0x4e` versus `0x54`). Its `+0x110` qword is
`0x0000000100000001` in both captures; it is a flag, not a stack pointer. The
C2 graph exposes both the local-record distinction and the two stack-slot
references, while the generated machine code identifies which pointer is
actually homed: the wrapper-reference form homes the container object before
calling `at(4)`, whereas the command-reference form homes the returned
`ExtendedCommand*` after the call.

The C++20 wrapper-reference graph is different again: it has 27 nodes rather
than 28, and its `0x0932` nodes retain the C++20 RHS temporary metadata. Its
machine code loads each global before calling `at(4)` and spills both the
returned pointer and the float. C++14 produces the post-call `movss` load and
direct `[eax+member]` store, but still does not reproduce the rest of the
12,140-byte function.

### Next C2 question

Trace the `0x092B` local record's consumer and stack-slot assignment, and
identify which C2 pass turns the wrapper-reference node into the two native
container-pointer homes. Keep the production source and project profile
unchanged until the complete parent and its relocations can be replayed.

## 2026-12-07: C2 local-record construction has a two-stage wrapper path

The C2 disassembly explains how the compiler builds one family of local
records. The generic node factory at RVA `0x116814` allocates a 0x48-byte
node, records its payload pointer at `+0x38`, and records its selected node
kind at `+0x08`. The separate constructor at RVA `0x1AAA8` allocates another
0x48-byte node, sets kind `0x0837`, and stores its second argument at `+0x40`.

The parent builder at RVA `0x1A8C4` uses this pair twice: it calls the generic
factory at `0x1A9B2`, wraps its result through `0x1AAA8` at `0x1A9CC`, then
repeats the sequence at `0x1AA47` and `0x1AA61`. A second builder in the
`0x1A300` range also reaches the `0x0837` constructor. The wrapper's `+0x40`
field therefore links a generic C2 node to a separate local-record payload;
it is not itself the stack address visible in the generated x86 function.

This gives a concrete next trace point: follow the `0x0837` wrapper's `+0x40`
payload into the pass that assigns or consumes local storage. Do not infer the
meaning of the `0x092B` or `0x0932` fields from their numeric kind alone; the
C2 constructor and consumer path must establish that relationship.

## 2026-12-07: C++20 store-call ordering and language-mode controls

A fresh full-translation-unit control confirms that `/std:c++17` and
`/std:c++20` produce the same `Bullet::run_extended_commands()` candidate
under `/Od /Ob0`: 12,161 body bytes, 2,494 instruction heads and a `0x53c`
frame. Both modes load the default screen-width/height globals before the
`at(4)` call for ordinary scalar assignment. Switching the complete unit to
C++14 with the temporary PMR compatibility layer instead shrinks the body to
10,344 bytes and the frame to `0x2bc`; its call-order differences and large
extent loss rule out that profile as a whole-function solution.

Several controlled attempts to change only C++20 scheduling were negative:
`__declspec(noalias)`, `__restrict` on the wrapper pointer/reference, and
`#pragma optimize("g", on)` do not move the global load past `at(4)` under
`/Od /Ob0`. `/O2` with the `at()` body visible in the same translation unit
can move the load after the call, but it also inlines/changes too many of the
parent's original call sites. The `/Ob1` full-unit control similarly loses
many required calls. These modes are not accepted as parent profiles.

A useful new compiler lead comes from the distinction between the two opcode-6
paths. The operand-driven path naturally evaluates its scalar operand before
`at(4)`. The default path requires an object expression to be evaluated before
the global scalar argument. A minimal, standard-defined control using an
inline `Vector3` member that stores through `std::atomic_ref<float>` reproduces
the target's default-store window under `/Od /Ob1`:

```cpp
__forceinline void store_x_atomic(float value) noexcept {
    std::atomic_ref<float>(x).store(value, std::memory_order_relaxed);
}

{
    BulletExtendedCommands& default_commands = commands;
    default_commands.at(4).vector_18.store_x_atomic(native_screen_width);
}
```

With a separate block for y, the emitted sequence is a wrapper-pointer stack
home, `at(4)`, the absolute `movss` global load, and a direct `movss [eax+0x18]`
(or `+0x1c`) store. The direct temporary `std::atomic_ref<float>(
commands.at(4).vector_18.x).store(...)` form does not work: it materializes the
field pointer, adds the member offset and spills/reloads the pointer. A
reinterpret-cast view containing `std::atomic<float>` can also produce the
sequence, but that view is not a live atomic object and is undefined behavior;
it is rejected.

The member-helper result is a minimal compiler control, not yet an exact parent
solution. Its `/Ob1` inlining behavior must be reconciled with the parent's 210
call roles and the other three failing regions before any production promotion.
The experiment leaves the maintained `Vector3` and opcode-6 source unchanged.


## 2026-12-07: full-current C++14 wrapper-reference control

The earlier 10,344-byte C++14 wrapper-reference object was built from an old
snapshot, `BulletRunExtendedCommands-op6-cxx14-wrapper-ref-per-store.cpp`, which
predates several later opcode handlers. It has only 25 calls in the parent and
is not a full-function comparison. Do not use its extent or frame size as
evidence about the target language mode.

A new control was generated from the current complete source, changing only
the two opcode-6 default-coordinate references to block-scoped
`BulletExtendedCommands&` locals. It compiles with the temporary C++14 PMR
compatibility headers under `/std:c++14 /Od /Ob0`. Both default-coordinate
stores now have the native instruction order and addressing shape:

```asm
mov     ecx, [ebp-0x174]
add     ecx, 0xa0
mov     [ebp-0x358], ecx
push    4
mov     ecx, [ebp-0x358]
call    at
movss   xmm0, dword ptr [0x56cda4]
movss   dword ptr [eax+0x18], xmm0
```

The Y store independently repeats the wrapper-address home and `at(4)` call,
then loads `0x56d7c0` and stores directly to `[eax+0x1c]`. This is the first
full-current-source control that reproduces both native default-store windows.

The parent is still NONEXACT: its contribution is 12,213 bytes against the
native 12,140, and its frame is `0x53c` against `0x534`. The focused call-role
audit finds one mismatch among 210 calls (zero-based call index 113): native
`0x0047c570`, candidate `0x0047c7c0`. The remaining 209 call targets agree.
The next step is to identify these two helper bodies and determine why the
C++14 PMR compatibility build selects the alternate helper, then account for
the remaining 73 bytes. No full cold replay was run.

### C1 and C2 evidence for the wrapper-reference form

A fresh C1 Typed-IL capture was made for the C++20 wrapper-reference source.
Compared with the current two-`ExtendedCommand&` control, segment 2 differs by
132 bytes in 20 small runs, beginning at `0x96a7d`; the other segment sizes are
unchanged apart from small identifier/metadata growth. The identifier segment
contains two `default_commands` records at offsets `0x2af78` and `0x2afa0`.
The first links to segment-2 offset `0x6abac`; the second links to `0x10004`.
This localizes the C1 change to the two wrapper-reference expressions rather
than a broad change in the function's typed-IL stream.

The corresponding C2 local-node graph has 27 nodes, as does the one-reference
control, with 10 differing node records including `0x0932` nodes. The C++14
wrapper-reference graph has 28 nodes. These graphs help locate local-reference
representations; they do not award exactness.

The C++20 wrapper-reference control preserves the 210 native call targets but
still loads the screen-size global before `at(4)`. `/Zc:evalOrder-` does not
change this C++20 assignment ordering. `/O1` can move the load after `at(4)` in
a small control, but its full-function frame and code shape diverge from the
native `/Od` candidate. A minimal `std::atomic_ref<float>::store` member
control also failed to reproduce the target under `/Od /Ob1` with the pinned
STL: it leaves an `_Atomic_storage::store` call; the simple store only appears
under stronger optimization, which does not preserve the parent shape.

## 2026-12-07: C++14 call-order repair and C++20 wrapper-reference baseline

A full-function C++14 control initially had seven call-sequence mismatches in
three source expressions. The differences were not missing calls: they were
argument/object evaluation-order swaps introduced by compiling the translation
unit in C++14 mode:

- `context->player()` versus `commands.at(12)` in the `direction_to` call;
- `context->bullet_controller()` versus `type_to_script(...)` in the animation
  load call;
- `context->bullet_controller()` versus the `shared_ptr` move construction in
  the bullet-fire call.

A build-only source control introduced explicit local controller/player/file
pointers before those three expressions. This restored the original order of
all 210 direct call targets and all 53 switch-table entries/alias partitions.
The role verifier reports 34/34 primary opcode cases. This is useful evidence
that the three swaps are language-mode sequencing effects and can be repaired
with ordinary source-level sequencing when testing C++14.

The C++14 control is **rejected as a production candidate**. Its compatibility
header aliases `std::pmr::vector` to a C++14 `std::vector` instantiation rather
than using the real MSVC C++17 PMR implementation. The actual MSVC 14.44
`<memory_resource>` header is unavailable in `/std:c++14`; forcing
`_HAS_CXX17=1` also fails in the 14.44 STL headers. A fresh receipt-backed
rebuild of the ordered control with the canonical compatibility include path
has a 10,356-byte function contribution, 2,291 instruction heads, and a
`0x2BC` frame versus the native 12,140 bytes / 2,490 heads / `0x534` frame.
It confirms the 210/210 call-target order, but matching call roles does not
make this body close or exact. Earlier 10,143-byte diagnostic figures belong
to a different pre-rebuild object and are not used as the current baseline.

The best maintained-language baseline remains the natural C++20
wrapper-reference control. Its only source changes are two block-scoped
`BulletExtendedCommands&` references around the default x/y stores. The fresh
role audit passes 210/210 original call-site targets, all 53 switch entries,
and 34/34 primary opcode cases. Its diagnostic body is 12,172/12,140 bytes
with 2,494/2,490 instruction heads and a `0x53C` frame versus `0x534` native.

The instruction-level difference is now explicit. Native Opcode 6 performs
`call at(4)`, then the absolute `movss` load, then `movss [eax+0x18/0x1c]`.
The C++20 wrapper-reference candidate performs the global `movss` first,
homes the float, calls `at(4)`, reloads the float, and stores it. Thus the
remaining four instruction heads and eight frame bytes are consistent with
the two C++20 right-hand-side float homes; this is not a later C2 physical
register spill. No production source was changed and the parent remains
NONEXACT.

A minimal `/Zc:evalOrder-` attempt was also rejected: MSVC 19.44 reports
D9002 and ignores that option. The compiler mode must not be treated as changed
by that probe.


## 2026-12-07: maintained direct-member baseline and targeted inline control

The maintained `src/BulletRunExtendedCommands.cpp` still uses the two
block-scoped `ExtendedCommand&` locals. Its C++20 `/Od /Ob0` candidate is the
best maintained baseline: 12,146/12,140 body bytes, 2,490/2,490 instruction
heads, and frame `0x53C` versus `0x534`. It preserves the 210-call order, all
53 switch aliases, and 34/34 primary opcode coverage. The 12,172-byte
wrapper-reference variant is an experimental alternative, not the maintained
baseline; its extra RHS homes and four instruction heads make it worse.

A full-parent natural-C++ control added `__forceinline` no-argument
`ExtendedCommand::set_default_screen_width/height()` members and changed only
the two default stores to `commands.at(4).set_default_screen_*()`. It was
compiled with `/std:c++20 /Od /Ob1` and `#pragma auto_inline(off)` at the parent
function. This did sequence `at(4)` before the global load, but C2 still homed
the returned `ExtendedCommand*` and reloaded it for the store. More
importantly, `/Ob1` still inlined nine other native call sites despite the
pragma: the parent grew to 12,496 bytes and retained only 201 direct calls.
The control is rejected; it does not improve the maintained baseline. The
production `BulletValues.hpp` and `BulletRunExtendedCommands.cpp` were restored
immediately after the build-only test.

The C2 local-node graph comparison also confirms that direct-member and
wrapper-reference source forms are not interchangeable front-end inputs: the
direct form has 28 nodes, the wrapper-reference form 27, and their `0x0932`
records differ. A capture of the `0x0837` local-record payload does not directly
expose the native EBP-relative homes `-0x358` / `-0x35c`; those homes must be
followed through the downstream stack-allocation consumer rather than inferred
from node kind or a single payload field. That consumer trace remains open.

## 2026-12-07: Opcode-6 native store bytes and C++20 sequencing controls

A direct decode of the locked PE bytes, independent of the decompiler, fixes
the two default-coordinate store windows precisely. The X path is:

```asm
0047EE42  mov     [ebp-0x358], ecx
0047EE48  push    4
0047EE4A  mov     ecx, [ebp-0x358]
0047EE50  call    0x0047C680
0047EE55  movss   xmm0, dword ptr [0x0056CDA4]
0047EE5D  movss   dword ptr [eax+0x18], xmm0
```

The Y path independently uses `[ebp-0x35c]`, calls the same `at(4)`
function at `0x0047EE7C`, loads `0x0056D7C0` at `0x0047EE81`, and stores to
`[eax+0x1c]` at `0x0047EE89`. These bytes establish that the native function
homes the **container** pointer before the call, then keeps the returned
`ExtendedCommand*` in EAX across the scalar load. It does not home the returned
pointer or the float value.

Additional `/std:c++20 /Od /Ob1` source controls tested no-argument and
`__forceinline` member setters, overloaded assignment/tag operators, empty
base setters, `__declspec(property)` setters, free/fastcall helpers, pointer
and float parameters, and `__vectorcall` scalar/SSE helpers. The member-call
forms do sequence `at(4)` before the global load, but C2 homes the returned
object pointer; parameterized forms additionally home the scalar or build
vector temporaries. The free-function and calling-convention variants retain
the same pointer home, and the vectorcall variants add alignment and XMM
spill traffic. None reproduces the native EAX-live store window without extra
code or stack storage. The `std::atomic_ref` path remains rejected for the
same reason: the pinned STL emits helper/store traffic unless stronger
optimization is enabled, which changes the parent.

This narrows the current C++20 mismatch to the source-level sequencing shape,
not a late register-allocation spill: the 12,172-byte wrapper-reference parent
has four extra instruction heads and two 4-byte RHS homes (`0x53c` versus
`0x534`). No one of these experiments changes maintained source or receives
exactness credit. Continue with the single `Bullet::run_extended_commands()`
parent; do not promote a helper or switch to another function yet.

## 2026-12-07: C++17/C++20 mode and accessor-temporary controls

The direct-assignment ordering control was repeated with both `/std:c++17` and
`/std:c++20` under the pinned MSVC 19.44 `/Od /Ob0` profile. Both modes load
the global float before evaluating `at(4)` and home the scalar across the call.
There is no useful C++17-vs-C++20 language-mode distinction for this expression.
The `/Zc:evalOrder-` spelling remains invalid for this compiler (D9002), so it
cannot be used to request legacy sequencing.

Additional focused C++20 controls attempted to keep the post-`at(4)` object
address in EAX while deferring the global load: no-argument and explicit
assignment member calls; free helpers with pointer/reference parameters;
`__fastcall`/`__vectorcall` variants including `__m128`; `__declspec(noalias)`
and `__declspec(nothrow)` on accessors/setters; a `__declspec(restrict)`
pointer-returning accessor; lazy RHS/reference wrappers; compound-assignment
and overloaded-comma proxies; direct `std::atomic_ref` stores; and typed
`memcpy`/`std::copy_n` controls. These are not promoted: they either retain a
4-byte home for the returned object pointer, materialize the scalar in a stack
home, add a helper/atomic call, or use integer-copy instructions instead of
the native scalar SSE load/store pair. In particular, adding noalias/nothrow
attributes to the accessor or setter does not remove the C1 local home.

The current source remains unchanged. Keep the direct-member C++20 object as
the closest code-size/instruction-count reference (12,146/12,140 diagnostic
bytes; 2,491/2,490 instruction heads; `0x53C`/`0x534` frame), not the worse
wrapper-reference control (12,172 bytes; 2,494 heads). Neither is exact, and
neither reproduces the native Opcode-6 load/call/store order. The next useful
step remains a C1/C2 front-end representation investigation of the temporary
created by the C++20 expression, rather than another broad syntax sweep.


## 2026-12-07: C++14 helper semantics imported into the C++20 parent with LTCG

A two-translation-unit control establishes a useful way to isolate the legacy
assignment sequencing without compiling the whole parent in C++14 mode. The
helper TU is compiled `/std:c++14 /Od /Ob1 /GL`; the caller TU is compiled
`/std:c++20 /Od /Ob0 /GL`. Both are linked with `/LTCG`. Even with `/Ob0` on
the C++20 caller, the linker inlines an explicitly `__forceinline` helper from
the C++14 TU. Its C++14 evaluation order survives the inline expansion: the
caller contains `at(4)`, then the absolute scalar load, then the direct field
store, with no helper call left behind.

The full `run_extended_commands()` scratch parent was then changed to call two
C++14-compiled `__forceinline` member helpers on its existing
`BulletExtendedCommands& commands` reference. The helper bodies are ordinary
C++ assignments:

```cpp
__forceinline void BulletExtendedCommands::set_default_screen_width_cxx14() noexcept {
    at(4).vector_18.x = native_screen_rect_inner_width_384_56cda4;
}

__forceinline void BulletExtendedCommands::set_default_screen_height_cxx14() noexcept {
    at(4).vector_18.y = native_screen_height_448_56d7c0;
}
```

The parent remains C++20 `/Od /Ob0 /GL`; only the helper TU uses C++14 with the
MSVC 14.44 C++17 library compatibility overlay. Compiling the helper with
`/EHs-c-` avoids introducing helper-local EH state transitions into the
inlined stores. A noinline anchor in the helper TU keeps the force-inline
bodies present in its LTCG IR; it is not intended to survive the final link.

The direct member-helper form (calling `commands.set_default_screen_*_cxx14()`
without an additional wrapper-reference local) now reproduces both native
Opcode-6 default-store windows, including the native container-pointer homes:

```asm
; X
mov     ecx, [ebp-0x174]
add     ecx, 0xa0
mov     [ebp-0x358], ecx
push    4
mov     ecx, [ebp-0x358]
call    at
movss   xmm0, dword ptr [native_screen_width]
movss   dword ptr [eax+0x18], xmm0

; Y
mov     edx, [ebp-0x174]
add     edx, 0xa0
mov     [ebp-0x35c], edx
push    4
mov     ecx, [ebp-0x35c]
call    at
movss   xmm0, dword ptr [native_screen_height]
movss   dword ptr [eax+0x1c], xmm0
```

This is a stronger result than the whole-function C++14 build: the parent
keeps the C++20 code-generation path while only these two expressions receive
C++14 sequencing. An intermediate variant that introduced an additional
block-scoped `BulletExtendedCommands& default_commands` before each helper call
shifted the homes to `-0x35c/-0x360`; the direct calls on the existing
`commands` reference are the matching form.

The scratch link used `/FORCE:UNRESOLVED`, so the emitted call to `at` appears
through an unresolved IAT slot in the test DLL. The real `at` definition must
be resolved in the final build to verify the direct relative call. The linked
parent's complete function extent, frame, call roles, switch aliases and
byte-for-byte comparison have not yet been accepted; this is not an exactness
claim and no production source has been promoted. Next: resolve the real `at`
implementation under the project's normal linkage, measure the full parent,
and check that LTCG drops the helper anchor and out-of-line helper copies.

## 2026-12-07: LTCG Bullet-member helper stack-home investigation

A C++14 helper method on `Bullet`, inlined into the C++20 parent through
LTCG, reproduces the native Opcode-6 call/load/store ordering and the
`0x534` frame. The helper's block-local container reference still lands at
`-0x35c/-0x360`, four bytes below the native `-0x358/-0x35c` homes.
Removing `noexcept` eliminates the helper's EH-state stores but does not
change those homes; a static helper taking `Bullet&` and a pointer-local
variant also retain the same offset. The discrepancy is therefore not merely
the helper's EH state or reference-vs-pointer spelling.

The next experiment passes `commands` directly as the sole parameter to a
C++14 free helper, eliminating the parent-side alias and the redundant
`Bullet*` helper object. The scratch parent remains NONEXACT and no
production source is promoted.

## 2026-12-07: Bullet-member LTCG helper and the remaining four-byte C2 slot

A second cross-language LTCG control places the C++14 helper methods on
`Bullet` itself. With the parent compiled as C++20 `/Od /Ob0 /GL` and the
helper TU compiled as C++14 `/Od /Ob1 /GL`, the linker inlines the helper
bodies into `Bullet::run_extended_commands()`. The resulting default X/Y
paths have the required `at(4) -> global movss -> [eax+0x18/0x1c]` ordering,
and the parent frame is `0x534`.

The member-helper body was then varied without changing the parent call
sites: a block-local `BulletExtendedCommands&`, a block-local pointer, and a
static helper taking `Bullet&`. All retain homes four bytes below the native
pair (`-0x35c/-0x360` rather than `-0x358/-0x35c`). Marking the helper
`noexcept` adds EH-state stores around the inlined body; removing
`noexcept` removes those stores but does not repair the home offsets. The
static helper likewise does not remove the extra slot.

This isolates the remaining member-helper mismatch to the C2 local/stack-slot
allocation representation, not the source-level assignment order or frame
size. Continue tracing the local-allocation consumer; do not promote these
member-helper variants. Production `Bullet.hpp` and
`BulletRunExtendedCommands.cpp` remain unchanged.

## 2026-12-07: direct free-helper and pointer-parameter stack-home controls

The parent now calls C++14 free helpers directly with `commands`, and a
separate control passes `&commands` to a pointer-parameter helper. These
controls remove the explicit parent-side alias and avoid the extra
`Bullet*` helper object from the member-method form. The targeted linked
disassembly audit has not yet certified both native homes
(`-0x358/-0x35c`); the Bullet-member helper still reproduces the
call/load/store order and `0x534` frame but homes the pointers four bytes too
low. Continue with the C2 local-allocation consumer trace. No production
source is promoted.

## 2026-12-07: C2 local-allocation trace evidence collected

The existing C2 register-allocation and local-record traces have been
collected into the ignored build-session report
`build/gptweb-bullet-12140-session/c2-stack-allocation-evidence.txt`.
This preserves the raw node-scan, frame-record, and stack-allocation entries
for the next pass that maps the parent pointer locals to the native EBP homes.
No inference is made from a node kind alone; the downstream frame consumer
remains the authority for physical stack-slot assignment.

## 2026-12-07: C++14 opcode-6 sequencing helpers promoted into the maintained parent

The maintained `Bullet::run_extended_commands()` now calls two ordinary
`Bullet` member helpers for the Opcode-6 default-coordinate branch. Their
C++14 definitions live in `src/BulletRunExtendedCommandsCxx14.cpp`; the parent
remains C++20. The explicit-coordinate branch remains direct C++20 assignment,
which already matches the native RHS-before-LHS order for the command operands.
The helper TU must be compiled `/std:c++14 /GL /EHs-c-` with the pinned MSVC
14.44 C++17 compatibility overlay; the parent TU is `/std:c++20 /Od /Ob0 /GL`
and the final link uses `/LTCG`. The helper anchor keeps both force-inline
bodies in LTCG IR and is discarded by `/OPT:REF`.

A targeted production-source compile/link was run for the parent, helper,
reflection accessor, and native float globals. The resulting linked parent
contains both expected scalar store windows: `at(4)` is called before the
absolute native width/height load, and the returned object pointer remains in
EAX through the `movss` store. This is a real source-level improvement, not
ASM or padding. It is not yet exact: the current helper-inlined candidate
homes the two container pointers at `-0x35c/-0x360`, while the locked target
uses `-0x358/-0x35c`; the same four-byte displacement propagates into earlier
case-local homes even though the total frame remains `0x534`.

The C2 Stack Allocation pass trace narrows the next investigation. At pass
entry (`C2+0x0f7604`), the local record of kind `0x0837` carries `+0x58 =
0x29000`. After stack wrapper 7 (`C2+0x284e94`), that field is `0x61004` and
child records of kinds `0x0833` and `0x0838` have been materialized. `0x61004`
is an intermediate allocation token, not yet proven to be the final EBP
offset. The next trace follows the write to `node+0x58` and the later consumer
that maps this token to the concrete frame slot. Keep the work on this same
parent until the four-byte home displacement and full function extent match.

## 2026-12-07: Reproducible targeted C++14/C++20 LTCG build

Added `scripts/build-bullet-run-extended-commands-ltcg.py` to reproduce the
per-translation-unit compiler profile without a full cold replay. It compiles
only `BulletRunExtendedCommands.cpp`, `BulletRunExtendedCommandsCxx14.cpp`,
`BulletReflection.cpp`, and `NativeFloatGlobals.cpp`; the helper is C++14 and
the parent is C++20, with `/GL` on all four objects and `/LTCG` at link. The
script emits a DLL, linker map, per-TU logs, and a SHA-256 build receipt under
`build/bullet-run-extended-commands-ltcg/`. This gives us a repeatable artifact
for the remaining exactness and C2 stack-allocation work.


## 2026-12-07: C++14 free helpers with block-scoped wrapper references

The two Opcode 6 default-coordinate assignments now use ordinary C++14 free
helpers, while the C++20 parent creates one block-scoped
BulletExtendedCommands& for each independent at(4) store:

    {
        BulletExtendedCommands& default_commands = commands;
        set_default_screen_width_cxx14(default_commands);
    }
    {
        BulletExtendedCommands& default_commands = commands;
        set_default_screen_height_cxx14(default_commands);
    }

The C++14 helper bodies are ordinary assignments to
commands.at(4).vector_18.x/y. Under the pinned MSVC 19.44 LTCG build this
preserves the native call-before-global-load order. Both default stores retain
separate at(4) calls. The complete linked parent has a 0x534 frame, unlike
the two-member-helper form (0x53C) and the direct free-helper form (0x52C).

A dependency-resolved diagnostic link was made from the maintained parent and
helper objects plus the relevant canonical dependency objects and the pinned
libcmt.lib/libvcruntime.lib. Its run_extended_commands contribution is
exactly 12,140 bytes and 2,490 instruction heads, including one final RET.
All 210 direct call targets match the native call-target sequence in order.
The three native switch tables also match their 34/8/11-entry alias
partitions. The stack frame is exactly 0x534.

This is not yet an exact function. A relocation-normalized instruction
comparison still reports 316 differences: 289 EBP-relative local accesses
are uniformly shifted by four bytes, four branch targets differ in the
return/cleanup and nested command paths, and nine register choices differ in
the final state update. The remaining operand differences include unresolved
absolute data references and several ExtendedCommand member offsets
(0x20 versus 0x24). The function remains the sole focus; next work is to
remove the extra local home and reconcile the member/cleanup roles before
claiming byte exactness.

## 2026-12-07: Primary switch shared-increment control-flow recovery

The main 34-entry opcode switch now models the original shared increment path
directly in natural C++. The default label branches to a single
increment_command label after the switch. Opcode 33 updates the high flag
word and explicitly falls through to opcodes 5, 14, and 28; those three
otherwise-empty opcodes branch to the same increment label. The ordinary
break paths also reach that label naturally.

This layout was derived from the native CFG, not from source-style preference:
the native default trampoline at +0x2c47 jumps to the shared
field_38 increment at +0x2f35; opcode 33's flag update falls through to
that same increment; and main-table entries 5, 14, and 28 point directly to
+0x2f35. A pinned MSVC 19.44 C++20 /Od /Ob0 /GL + LTCG experiment with
the new source form reproduces all three native switch tables by target
address: 34/34 main entries, 8/8 secondary entries, and 11/11 tertiary
entries. It also retains the native 12,140-byte body, 2,490 instruction
heads, 0x534 stack frame, and 210 direct calls. This avoids both the
earlier five-byte default-trampoline displacement and the duplicate
increment block produced by spelling the no-op cases as independent
continue statements.

This is a control-flow improvement, not full function exactness. The
relocation-normalized comparison still has the known 289 EBP-local accesses
shifted by four bytes, plus remaining register and local-layout differences.
The parent remains NONEXACT; no assembly, padding, or synthetic byte credit
is used.

## 2026-12-08: Case-13 union home and case-4 float operand order

The next C2/local-allocation pass isolated the remaining four-byte stack
colouring problem to the case-13 cancel-after-fire operand. With the operand
declared as a plain uint32_t, MSVC homes it at EBP-0x1b0, displacing the later
command-27 switch temporary to EBP-0x1b4. The native code instead homes the
cancel word at EBP-0x3e8, uses the adjacent pointer at EBP-0x3e4, and reuses
EBP-0x1b0 for the later switch temporary.

A float-only local moved the stack home but changed the zero test into floating
code and grew the body. A local union with an integer bit view and a float
view restores the native integer test and C2 local classification. The
short-circuit expression cancel_after_fire.bits && cancel(0); is the natural
C++ form that retains that union home without introducing the extra one-byte
NOP emitted by the equivalent standalone if form. The union's bits member is
populated from the raw command operand; the float member documents the same
four-byte operand representation.

A second two-slot discrepancy at +0x0c9d/+0x0ca5 was traced to the case-4
angle combination. The native instruction sequence loads the result of
direction_to first and adds the stored target angle second. Reversing the
source expression from target_angle + player_angle to player_angle +
target_angle reproduces that order and makes every EBP/ESP memory
displacement in the 12,140-byte body match at the same instruction offset.

Pinned MSVC 19.44 C++20 /Od /Ob0 /GL plus the C++14 sequencing TU and
targeted LTCG now produce a candidate with:
- exactly 12,140 body bytes and 2,490 i386 instruction heads;
- exactly 210 direct calls at the original call-site offsets;
- the original 0x534 stack frame;
- all 34/34, 8/8, and 11/11 switch-table destinations exact;
- zero EBP/ESP displacement mismatches across the body.

This is a strong code-generation alignment milestone, not a canonical exact
receipt. Relocation-bearing call/global references still need the dedicated
whole-parent oracle; the maintained parent remains NONEXACT and receives no
12,140-byte exact credit. No inline assembly, padding, or synthetic bytes
were introduced.

## 2026-12-08: Reproducible case-13/case-4 layout and LTCG link context

The dirty source checkpoint contained two useful source-level adjustments:
case 13 now keeps the raw 32-bit cancel operand in a natural union (integer
and float views) and uses the short-circuit expression
cancel_after_fire.bits && cancel(0); the case-4 angle sum evaluates
normalize_angle(player_angle + target_angle) in native operand order.
Both changes were retained and revalidated rather than discarded.

The full-dependency candidate in
build/gptweb-bullet-12140-session/case13-union-cancel-reversed-add/
reproduces the native parent layout exactly:
- body 12,140 bytes, 2,490 i386 instruction heads, 210 direct calls;
- stack frame 0x534;
- 1,127 EBP/ESP memory references, with every displacement matching at
  the same instruction offset;
- main/secondary/tertiary switch destinations 34/34, 8/8, and 11/11;
- all 210 direct-call sites at the same offsets.

The non-LTCG role-analysis COFF object now preserves the source symbols and
relocations separately from the linked LTCG candidate. Six previously
unresolved roles were matched from their native leaf semantics: the two
screen-default wrappers each map to BulletExtendedCommands::at, shared_ptr
autoclass initialization maps to the native zero-initialization helper,
std::move maps to the identity-reference leaf, Interpolation<Vector3>'s
set_start maps to the twelve-byte Vector3 copy, and the decorated security
check maps to the native cookie checker. The diagnostic now reports 210/210
mapped direct-call roles with no missing, extra, or unresolved roles. This
remains a role diagnostic, not a byte-exact relocation replay or canonical
exactness receipt, and receives no parent byte credit.

A control experiment exposed why the earlier four-TU convenience link was
misleading: linking only the parent, C++14 helper, reflection, and float
globals produced a 12,261-byte body with different switch destinations,
despite using the same source. LTCG needs the focused prebuilt dependency
objects present so its whole-program optimizer sees the same live call graph
and COMDAT owners. scripts/build-bullet-run-extended-commands-ltcg.py
now compiles only the four changed TUs but links the 33 pinned dependency
objects as well, recording their hashes in the receipt. The same builder
also emits a separate non-LTCG analysis COFF object so the call-role verifier
does not silently inspect an older/stale object or attempt to parse LTCG
bitcode. The analysis object is not linked into the candidate. This remains
a targeted build, not a cold replay.

## Compiler-runtime call closure and speed-field correction

The focused LTCG link now includes the pinned x86 libvcruntime.lib and
libcmt.lib archives and records both archive hashes in its receipt. This
resolves the two original compiler-runtime call roles through their real
library contributions rather than leaving synthetic unresolved placeholders:
__allshl is the complete 31-byte libcmt.lib(llshl.obj) body and is byte
identical to the native 0x005432F0 helper; __security_check_cookie is the
complete 14-byte libcmt.lib(secchk.obj) body, with its only differences
being the expected absolute cookie address and tail-branch displacement.
The checker resolves to the linked ___security_cookie and the linked
___report_gsfailure; the cookie value is the original 0xBB40E64E.
The parent call sites remain at their original offsets and resolve to these
real linked functions. This closes the two compiler-runtime call roles,
not the original parent's whole-byte exactness gate.

Native operand analysis also corrected five mistaken Bullet::field_24
(speed) accesses in opcodes 17, 18, 23 and 27 to Bullet::speed at +0x20.
The source now reads/writes the same native speed field as the original
instructions. The independent 12,140-byte layout verifier still reports the
three switch tables, 210 direct-call sites, 1,127 stack references and
instruction-head layout as a separate gate; no parent exactness credit is
claimed by the speed-field correction or runtime-role mapping alone.


## 2026-12-08: case-13 A/B rejection and full-context parent layout recovery

The pre-existing dirty source change replaced the conditional expression
`cancel_after_fire.bits && cancel(0);` with
`cancel_after_fire.bits == 0 ? 0 : cancel(0);`. I tested both versions with
the same pinned MSVC 19.44 compiler, C++14 helper TU, C++20 parent TU, reflection
and float-global TUs, and all 33 pinned dependency objects in the LTCG link.
Only that one expression differed.

The committed short-circuit version produced 12,140 body bytes and 2,490
instruction heads, with 210/210 direct-call sites, 1,127/1,127 ordered stack
references, and all switch destinations exact (34/34, 8/8, 11/11). The
ternary version produced 12,158 bytes and 2,493 heads; only 16/34 primary
switch destinations remained at the native offsets. The ternary was reverted;
no other dirty source was reset.

After restoring the short-circuit expression, the maintained source (including
the five semantically required `Bullet::speed` reads at `+0x20`) passes the
focused full-context LTCG layout verifier. The native and candidate prologue
allocation sequence is identical (`sub esp, 8`, then `sub esp, 0x534`). The
runtime helper verifier passes the original `__allshl` and
`__security_check_cookie` bodies/owners, and the non-LTCG role analysis maps
all 210 direct-call roles with no missing, extra, or unresolved roles.

These results close the previously reported opcode-6 layout windows and prove
structural alignment for the complete parent. They do not yet prove every
linked-image relocation field or constitute a canonical exactness receipt.
The positional `compare-coff-function.py` diagnostic was run against the
separate non-LTCG role-analysis object, not the linked LTCG parent, so its raw
byte mismatch must not be interpreted as a failure of the linked candidate.
The next task is a relocation-aware comparison of the linked PE function
against the native body, preserving the separate canonical acceptance gate.


## 2026-12-08: linked-image global data binding remains open

A Capstone comparison of the linked LTCG PE against the native parent, aligned
by the already-verified instruction-head offsets, exposed a separate closure
problem that the layout and call-role checks do not cover. At 28 instruction
locations the native absolute operand is `0x005BA830` (the `process_sound`
object declared in `Bullet.hpp`), while the linked candidate operand is
`0x10000000`, the candidate DLL ImageBase. One further native operand at
`0x005BA9F0` is also collapsed to `0x10000000`; its C++ owner remains unnamed
until the source/COFF ownership trace establishes it.

This is consistent with unresolved data externals being tolerated by the
focused linker configuration. It is not a harmless relocation difference: a
reference to ImageBase is not a substitute for the original global object.
The new focused diagnostic is
`scripts/diagnose-bullet-run-extended-global-bindings.py`. It reports these
known sites and fails while any remain collapsed. Next, locate the defining
translation unit or reconstruct the natural C++ global owner, add that real
object to the focused LTCG closure, and rerun the same function-only checks.
Do not add absolute-address stubs, padding, or assembly to make the diagnostic
pass.


## 2026-12-08: opcode-33 native bitfield update and linked relocation boundary

The final non-relocation instruction differences were isolated to the opcode-33
fallthrough path. The native body writes bit 33 of the 64-bit command flags:
`((operand_10_word & 1) << 1) | (high_word & ~2)`. Reversing the `|`
operands changes MSVC's register lifetimes and moves the subsequent increment;
splitting the values into locals introduces an extra stack home. Both variants
were rejected by the focused layout verifier.

The natural C++ representation is a third view in `BulletCommandFlags`:
64-bit `bits`, 32-bit `words`, and a bitfield view containing the low word,
`high_bit_0`, `high_bit_1`, and the remaining 30 high-word bits. Opcode 33 now
assigns the raw `operand_10_word` directly to `fields.high_bit_1`; the bitfield
assignment itself truncates to one bit and preserves every other flag.
This is the source-level operation evidenced by the native `and`, `shl`, and
`or` sequence. No assembly, padding, or synthetic instruction bytes are used.

The maintained production LTCG build now passes the focused parent layout
verifier with 12,140 bytes / 2,490 i386 instruction heads, all 210 direct-call
sites, all 1,127 ordered EBP/ESP references, the 0x534 stack frame, and all
three switch tables exact (34/34, 8/8, 11/11). The non-LTCG call-role audit
also maps all 210 direct calls with no unresolved call roles. A linked-image
Capstone comparison found 252 differing instructions, but all 955 differing
bytes are contained in encoded immediate/displacement fields; there are no
remaining non-relocation instruction-byte differences.

This does not close the data relocation gate. The focused link currently
permits unresolved externals, and a separate absolute-operand audit finds 19
native data-reference sites collapsed to the candidate ImageBase. They cover
five `process_sound` references, three `script_random` references, six
`native_selector_min` references, two zero-vector references, and three
selector/threshold operands (including the 990.0f threshold). The 28-site
`process_sound` count in the earlier exploratory note was an intermediate
pre-alignment observation, not the current count. These are real global-owner
references, not harmless code-address relocations. Next, recover the exact
native global owners and fix the parent threshold names against native xrefs;
keep the global-binding diagnostic separate from the already-passing layout
and instruction-byte checks.


## 2026-12-08: native data-owner closure and threshold names

The focused link now supplies real C++ owners for the parent's previously
unresolved data references. `NativeGameGlobals.cpp` defines `script_random`
with stream ID zero (the native startup path calls `GameRandom` construction
for `0x005BA4A8`) and the immutable zero `Vector3` used at `0x0056FC08`.
`SoundLoading.cpp` now defines `process_sound` at the C++ owner level and a
`SoundInf` constructor: member constructors initialize the request/effect/
command storage and the constructor assigns all 90 effect-channel IDs, as
shown by native startup construction at `0x00425D70`.

Native PE float contents and Ghidra xrefs also exposed two misleading names in
the parent source. The opcode-4 selector uses the distinct `990.0f` global at
`0x0056FD4C`, not `native_selector_player_hi`. Opcode 13's player interval is
`[999990.0f, 1999990.0f)`, so it now uses `native_selector_player_lo` and
`native_selector_player_hi` at `0x0056FD54` and `0x0056FD58`. The shared
`NativeFloatGlobals.cpp` owner now defines these boundaries, the remaining
BulletAimSelector thresholds, `native_pi`, and the `native_448` alias.

The three global-owner translation units are intentionally compiled as normal
COFF objects (without `/GL`) and linked beside the LTCG parent. This prevents
whole-program constant propagation from folding native `.rdata` loads into
immediates: the parent must retain its original address-bearing memory
operands. The targeted global-binding diagnostic now checks 20 native data
reference sites and reports zero candidate-ImageBase collapses; the broader
absolute-operand scanner likewise reports zero. The 210-call role audit and
CRT helper audit still pass.

The remaining focused-layout blocker is now control-flow-only: instruction
heads, calls, ordered stack references, frame size, and switch destinations
are aligned, but four internal branch destinations still differ at offsets
`+0x0151`, `+0x1C76`, `+0x1CD4`, and `+0x1F68`. These map to the main switch
fallthrough and opcode-13/opcode-27 cleanup/continue paths. Continue using
source-scope and compiler A/B experiments; do not accept equivalent-looking
branch destinations as exact.

## 2026-12-08: opcode-27 shared post-switch continuation

The nested opcode-27 switch now models the native common exit explicitly.
Type 0 and type 1 retain their own scoped parameter lifetimes and their
cancel branches still call cancel(0) before continuing the command loop.
On normal completion, each case uses break; the default case also breaks;
one continue follows the nested switch. This is ordinary C++ control flow
and preserves the distinct cancel cleanup paths.

The pinned full-context LTCG build now places both the default branch at
+0x1CD4 and the type-1 normal-exit branch at +0x1F68 on the native common
continuation at body offset +0x2277. Previously the default branch reached
a candidate-only trampoline at +0x1F68. The source-level switch join removes
that trampoline without changing the parent body size or any instruction-head
offset.

Focused layout after this source change:

- 12,140 / 12,140 body bytes and 2,490 / 2,490 i386 instruction heads.
- 210 / 210 direct-call sites at identical offsets.
- 1,127 / 1,127 ordered EBP/ESP references.
- All three switch tables exact (34/34, 8/8, 11/11).
- Native and candidate stack-frame allocation identical (0x534).
- Global data-binding diagnostic: 20 native data-reference sites checked,
  zero candidate-ImageBase collapses.
- Candidate call-role audit: 210 mapped calls, zero unresolved roles.

The parent is still NONEXACT. The only remaining internal branch-target
mismatches reported by the focused layout verifier are +0x0151 (main
switch out-of-range/default path) and +0x1C76 (opcode-13 cancel-after-fire
cleanup split). The opcode-13 A/B work remains isolated; no full cold replay,
assembly, or padding was used.

## Opcode 13 cleanup-path A/B results (not adopted)

The current short-circuit form

    cancel_after_fire.bits && cancel(0);
    continue;

preserves the 12,140-byte parent and all 2,490 instruction-head offsets, but
MSVC sends the +0x1C76 zero-flag branch to +0x1C85; the native branch
lands at +0x1C9A, where it has a separate shared_ptr cleanup block.

Replacing the short-circuit with an explicit if (bits) { cancel; continue; }
continue; reproduces the native +0x1C76 target exactly. It also creates a
third call to the same shared_ptr<EtamaArgInf>::~shared_ptr at candidate
offset +0x1CB9, making the parent 12,156 bytes with 2,494 instruction
heads. The extra cleanup block persists when the caller sees nothrow
declarations and when the cancel, fire, and bullet-aim leaf definitions are
all rebuilt with nothrow signatures. It is therefore not yet attributed to
one throwing callee.

Other controlled variants were rejected:

- if/else and two-goto exits introduce cleanup trampolines or additional
  instruction heads.
- Temporary allocator construction changes the pre-case stack/code shape
  and does not retain the native branch offset.
- Explicit copy/direct/list initialization of the shared_ptr return does not
  change the original short-circuit code shape.
- Manual storage plus destroy_at avoids the third automatic cleanup but
  adds code and shifts the native stack references; it is not a natural
  reconstruction.

No opcode-13 experiment was copied into production. The committed source
therefore remains at the 12,140-byte checkpoint with only +0x0151 and
+0x1C76 unresolved. Further work should investigate the native MSVC EH
state and shared_ptr return construction rather than adding source-level
padding or accepting an extra destructor.

## 2026-12-08: opcode-13 distinct natural continue exits

The native +0x1C76 branch is the zero-cancel-word path. It must leave the
inner shared_ptr lifetime scope and then reach the outer command-loop
continue. The nonzero path calls Bullet::cancel(0) and continues from inside
that inner scope. The source now expresses those two exits directly:

    if (cancel_after_fire.bits != 0) {
        cancel(0);
        continue;
    }
}
continue;

This is different from the earlier short-circuit expression followed by an
unconditional inner-scope continue, and different from the tested variant
which also retained an unconditional continue inside the inner scope. The
two-exit form produces exactly the two native shared_ptr destructor calls:
one after cancel and one on the zero-word path. It does not introduce the
third destructor call seen in the three-continue experiment.

The native MSVC EH3 FuncInfo at 0x005AA544 was decoded from the original PE.
It has maxState 3 and exactly three unwind-map entries:
- state 0: shared_ptr cleanup at 0x00569100 (lea ecx,[ebp-0x20]);
- state 1: LaserType0 cleanup at 0x00569108 (lea ecx,[ebp-0xA0]);
- state 2: LaserType1 cleanup at 0x00569113 (lea ecx,[ebp-0x118]).

The focused candidate retains the same three EH states and cleanup funclets.
The two normal-flow shared_ptr destructor calls are distinct from the
exception-unwind funclet; the native branch association is recovered by the
two lexical continue exits, not by changing exception specifications.

A pinned full-context LTCG build of this source form reports:
- 12,140 / 12,140 body bytes and 2,490 / 2,490 instruction heads;
- 210 / 210 direct-call sites at identical offsets;
- 1,127 / 1,127 ordered stack references;
- all three switch tables exact (34/34, 8/8, 11/11);
- identical 0x534 stack-frame allocation;
- opcode-13 branch +0x1C76 now has the native target +0x1C9A.

Only the main switch out-of-range/default branch at +0x0151 remains different.
This result is a natural-C++ compiler reconstruction, with no assembly,
padding, or manual lifetime management.

## 2026-12-08: isolate the remaining primary-switch default edge

After opcode-13 cleanup convergence, the production source has one remaining
internal branch-target mismatch: native +0x0151 targets +0x2F35, while the
candidate targets +0x2C47. The candidate +0x2C47 instruction is an
unconditional jump to +0x2F35, so the two paths are semantically equivalent
but not layout-exact.

Native disassembly and Ghidra cross-reference analysis establish:
- +0x0151 is the unsigned range guard for opcode > 33.
- +0x2F35 is the common field_38 increment and loop-back block.
- +0x2C47 is a five-byte jump to +0x2F35.
- Ghidra reports no code or data references to +0x2C47; it is an orphaned
  block in the native function, not a live primary or nested switch-table
  destination.
- The native primary switch table has 34 entries and all values 0..33 are
  represented. Ghidra's decompilation has the common increment after the
  switch and no visible default case.

The maintained source currently has a default goto to the common increment
label. That makes MSVC route the range-guard edge through +0x2C47. The
following natural-C++ variants were compiled with the pinned full-context
LTCG toolchain and rejected because they either still route through the
trampoline, move the common tail by five bytes, or alter primary switch
destinations: removing the explicit default; replacing default goto with
break; moving default to the end of the switch; making the common increment
fall through; placing the increment in default; using an explicit opcode
range guard; using an enum-typed opcode; wrapping the switch in a do/while;
and signed/unsigned out-of-range sentinel cases.

Compiler-profile probes with /O1, /O2, and /Ob1 were also rejected: they
changed the wider function layout and did not provide an exact parent.
The production /Od /Ob0 build remains the closest verified candidate.

No source change was accepted for this remaining edge. The current production
state retains the opcode-13 exact cleanup branch, 12,140 bytes / 2,490
instruction heads, 210/210 direct-call positions, 1,127/1,127 ordered stack
references, all three switch tables exact, and zero global ImageBase
collapses. The parent remains NONEXACT until +0x0151 is exact; no ASM,
padding, dead-code injection, or full cold replay was used.

## 2026-12-09: primary-switch default-edge and loop-increment probes

The maintained source now expresses the primary switch's unknown-opcode arm
as an ordinary `default: break;` rather than an explicit `goto` to the shared
increment label. The `case 5/14/28` paths retain their original shared label;
this is a natural C++ cleanup and preserves the full closest-candidate layout.
The checkpoint is `ef78fe19` (`gpt-web: use natural switch break for unknown
opcode`). It is **not exact**.

A fresh pinned full-context LTCG build of that committed source reports:

- 12,140 / 12,140 body bytes and 2,490 / 2,490 instruction heads;
- all 210 direct-call sites at identical offsets;
- all 1,127 ordered EBP/ESP stack references identical;
- all three switch tables exact (34/34, 8/8, 11/11);
- identical 0x534 stack-frame allocation;
- the 20-site native global-binding audit still has zero candidate-ImageBase
  collapses, and the 210-call role audit has zero unresolved symbol roles.

The only focused internal-branch mismatch remains +0x0151: native targets
+0x2F35, candidate targets +0x2C47. The candidate +0x2C47 block is a five-byte
`jmp +0x2F35`; the original +0x2C47 block is also an orphaned five-byte jump,
but the original range-guard edge bypasses it. Thus semantic equivalence is
not being counted as exactness.

Additional natural-C++ A/B variants were rejected:

- Moving all one-step `field_38` increments into a `for (;; ++field_38)`
  iteration expression, retaining the first increments of the two-record
  opcode-13/opcode-27 paths and an explicit loop-head transfer for opcode 16,
  changed the parent to 11,830 bytes / 2,419 instruction heads and shifted
  many stack/call offsets. This is not the original loop shape.
- Grouping `default`, cases 5/14/28 and an inline `++field_38; continue;`
  preserved 12,140 bytes / 2,490 heads but changed the primary jump table to
  31/34 exact destinations and split the common exit between +0x2F30 and
  +0x2F3A. Rejected.
- An explicit `opcode > 33` guard followed by `__assume(opcode <= 33)` retained
  an additional range check and grew the body to 12,162 bytes / 2,494 heads.
  A conditional switch expression (`opcode > 33 ? 5 : opcode`) grew it to
  12,173 bytes / 2,496 heads. Both rejected.

No assembly, padding, synthetic bytes, or full cold replay was used. The
function remains the sole active focus; canonical replay acceptance is still
required before any function switch.

## 2026-12-09: orphaned +0x2C47 block and lexical-loop probes

A read-only Ghidra listing of native `0x00480910..0x00480960` confirms the
instruction at `0x00480932` unconditionally jumps back to the command-loop
header. The next listed instruction is the opcode-23 entry at `0x0048093C`;
Ghidra does not decode the five raw bytes at `0x00480937`. A bounded
`xrefs_to(0x00480937)` query reports no references. The raw bytes there are
`E9 E9 02 00 00`, a jump to the common increment block at `0x00480C25`
(function offset `+0x2F35`). The primary range guard at `+0x0151` targets
that common block directly. This is an unlisted orphaned jump, not a live
case-table target or a gameplay edge.

Further source-shape probes were rejected:

- Replacing the outer `for (;;)` with `while (true)` changed the parent to
  12,153 bytes / 2,493 instruction heads and moved the early loop branches.
- Wrapping the switch in a one-iteration `do { ... } while (false)`, using
  `default: continue` for that inner loop and explicit outer-loop gotos for
  existing continue paths, produced 12,148 bytes / 2,492 heads; the range
  guard still reached the candidate default stub.
- Removing the switch default and introducing a lexical
  `increment_command: goto increment_tail;` trampoline before case 23
  produced 12,145 bytes / 2,491 heads. It moved the common increment by five
  bytes and added a candidate-only backward branch; it did not recreate the
  native orphan block/edge relationship.
- An additional block scope around the switch had no effect on the
  +0x0151 target or the 12,140-byte closest layout.

All variants were rejected and the source was restored to the committed
`ef78fe19` state. The +0x0151 edge remains the sole focused-layout blocker;
no exactness is claimed and the active function remains unchanged.

## 2026-12-09: implicit default dispatch with distinct switch input

The primary-switch range edge is controlled by the distinction between an
implicit no-match exit and an explicit default arm. Removing the default
does make the generated unsigned range guard branch directly to the common
increment block, but the exact source expression used for the switch input
also changes the compiler's case table and local materialization.

Two controlled no-default variants were built:

1. Keeping switch(opcode) on the same local already tested by the early
   zero guard yields a 12,135-byte / 2,489-head body. The range guard goes
   directly to candidate +0x2F30, but the primary table has only 26/34
   exact destinations. The compiler folds the zero guard into switch
   reachability and no longer retains the native case-0 entry.
2. Re-reading command->opcode for the switch after the early guard keeps
   the case-0 entry and produces a 12,138-byte / 2,490-head body. The range
   guard goes directly to candidate +0x2F33. However, the switch input is
   loaded from the command object again (rather than copied from the
   previously materialized opcode local as in the native code), and the
   dispatch sequence is three bytes longer. Case destinations and the
   remaining function offsets consequently differ; the focused verifier
   reports 0/34 exact switch destinations.

The native dispatch sequence at +0x13E is a six-byte load from the saved
opcode local followed by a six-byte store into the switch temporary. The
second variant instead reloads the command pointer, reads command->opcode,
and stores that value into the switch temporary. This distinction is
observable in the native/candidate disassembly and is not treated as a
mere equivalent encoding.

Adding an explicit intermediate switch_opcode local does not recover the
native copy. MSVC homes that local separately and then creates another
switch temporary; the resulting body grows to 12,147 bytes / 2,491 heads.
A volatile intermediate similarly fails to reproduce the native frame and
instruction layout. No volatile qualifier or artificial spill was accepted.

The production source was restored to the committed 062cdaf0 checkpoint.
The implicit-default variants establish a useful control-flow distinction,
but none is a production improvement or exact reconstruction.

## 2026-12-09: lexical common-exit placement probes

Further controlled source experiments tested whether the default edge could
fall directly into a common increment label while preserving the native
case-table destinations.

- Moving default to the bottom of the switch while retaining the shared
  case-5/14/28 goto produced the same 12,135-byte / 2,489-head no-default
  layout. The range edge reached +0x2F30, not native +0x2F35; the primary
  table remained 26/34 exact.
- Moving the common increment label inside the switch, placing it after
  cases 5/14/28 and default, and routing the other outer-switch break exits
  to that label retained 12,140 bytes / 2,490 heads. It still moved the
  common increment to +0x2F30 and left the primary table at 26/34 exact.
  The explicit shared label did not recreate the native +0x2F35 edge.
- Replacing the default break with an explicit __assume(opcode > 33) followed
  by break preserved the closest 12,140-byte / 2,490-head candidate but did
  not change the +0x0151 target from +0x2C47.
- Marking the default arm [[unlikely]] also left the +0x0151 target and
  complete candidate layout unchanged.
- Making the BulletCommand pointer non-const in the no-default variant did
  not preserve the native switch table or recover the branch target.
- Moving the zero-opcode guard after the flags check did not preserve the
  native case-0 destination and did not improve the no-default layout.

These variants were discarded. The canonical production source remains the
ordinary default-break version at commit 062cdaf0, and the parent remains
NONEXACT. No volatile qualifier, artificial stack spill, assembly, padding,
or synthetic instruction was accepted.

## 2026-12-09: split in-switch and post-switch increment exits

One additional lexical arrangement placed the default and case-5/14/28
increment/continue block inside the switch, while retaining a second
post-switch increment for the other cases that use break. This preserves
the semantic distinction between direct switch exits and ordinary case
completion without adding synthetic operations.

The pinned build rejected it: 12,161 bytes / 2,495 instruction heads,
210/210 calls but shifted call sites, 1,127/1,129 ordered stack references,
and 26/34 primary destinations. The range edge reached +0x2F30 rather than
native +0x2F35. The compiler did not merge the two increment paths into the
native single common block.

The experiment was discarded and the canonical source restored. The only
accepted source change remains the natural default-break cleanup at
ef78fe19; all later commits in this line are experiment records.

## 2026-12-09: exact no-default table delta and the missing five-byte block

A fresh pinned build of the no-default variant was disassembled at its actual
jump-table address (RVA 0x4478), rather than comparing against the previous
default-bearing table address (RVA 0x447C). This corrects the initial
interpretation of the no-default result: **case 0 is still present and its
destination remains +0x1F2**. The table was not rebased to opcode 1.

The 34-entry table values are exact for 26 entries. The eight differing
destinations are all explained by the absent five-byte block:

| Opcode | Native target | No-default target |
|---:|---:|---:|
| 5 | +0x2F35 | +0x2F30 |
| 14 | +0x2F35 | +0x2F30 |
| 23 | +0x2C4C | +0x2C47 |
| 24 | +0x2D47 | +0x2D42 |
| 25 | +0x2E61 | +0x2E5C |
| 28 | +0x2F35 | +0x2F30 |
| 29 | +0x2E8D | +0x2E88 |
| 33 | +0x2F0A | +0x2F05 |

Every one of these candidate destinations is exactly five bytes earlier.
The no-default body is 12,135 bytes / 2,489 instruction heads; the native
body is 12,140 bytes / 2,490 heads. The no-default range guard correctly
targets its common increment at +0x2F30. The five-byte native jump at
+0x2C47 is absent, so case 23 and all later blocks shift left by five bytes.
This is the precise structural debt, not a missing case-0 entry or a
zero-based versus one-based switch index.

The closest default-break build retains the five-byte candidate jump at
+0x2C47 and restores all native table destinations and all instruction-head
offsets, but its range guard targets that jump instead of bypassing it.
Thus the remaining reconstruction problem is now isolated to expressing
the original orphaned five-byte jump in natural C++ while keeping the
no-default direct range edge.

## 2026-12-09: reject case-22 and shared-break trampoline substitutes

The native decompilation at the opcode-22 case (case value 3.08286e-44,
raw integer 22) explicitly performs the interpolation updates, increments
field_38 inline, and transfers to the command-loop head. It is not a switch
break that falls through to the common increment.

A controlled no-default variant changed only that case's final
"increment + continue" to "break". The result shrank to 12,114 bytes /
2,484 instruction heads, with 1,125 ordered stack references and the
primary table at 26/34 exact. The common tail moved 26 bytes earlier. This
cannot be used to synthesize the native +0x2C47 block: it contradicts the
native opcode-22 control flow and removes the case's inline increment.

A separate variant changed cases 5/14/28 from the shared increment label to
ordinary switch breaks and removed the label. With the default arm retained,
the body remained 12,140 bytes / 2,490 heads, but the primary table fell to
31/34 exact and +0x0151 still targeted +0x2C47. Removing default then
returned to the 12,135-byte no-default layout and its missing five-byte
block. The shared no-op cases therefore do not naturally account for the
orphaned jump.

Both experiments were discarded. The production C++ file was restored to
the default-break checkpoint; the function remains the only active focus.

## 2026-12-09: orphan-block xrefs and function optimization pragma

A bounded read-only Ghidra xrefs_to(0x00480937) query confirms that the
native five-byte jump at function offset +0x2C47 has **zero incoming
references**. Its bytes are E9 E9 02 00 00, and its destination is the
common increment block at +0x2F35. The immediately preceding opcode-22 path
already transfers to the loop head at +0x2C42. This confirms that the
five-byte jump is an orphaned compiler-emitted block, not a live opcode-22
break path and not a jump-table destination.

A function-scoped #pragma optimize("g", on) probe on the no-default source
was also rejected. MSVC optimized the function to 6,127 bytes / 1,385
instruction heads, reduced the stack frame from 0x534 to 0x138, and changed
the parent call-site layout. It does not reproduce the native orphan block
and is not a viable local switch fix.

The production source remains the default-break version. The baseline
focused build was rerun after restoring all probes: 12,140 bytes / 2,490
heads, 210/210 direct calls at identical offsets, 1,127/1,127 ordered stack
references, and all three switch tables exact. The sole reported layout
difference remains the +0x0151 branch target: native +0x2F35, candidate
+0x2C47. No exactness credit is claimed.

## 2026-12-09: guarded switch and default-assumption probes

The exact orphan-block question was narrowed further with function-local
source-only variants under the pinned /Od /Ob0 /GL build:

- default with __assume(opcode > 33u) followed by goto increment_command
  leaves the closest default-goto body unchanged at 12,140 bytes / 2,490
  heads. All call sites, stack references, instruction heads, and 34+8+11
  switch destinations remain exact; +0x0151 still targets +0x2C47 instead
  of +0x2F35. The assumption does not redirect the range edge.
- An explicit if (opcode > 33u) goto increment_command before a default-goto
  switch produces two independent range checks. The body grows to 12,154
  bytes / 2,493 heads; the added early guard and switch guard both shift the
  wider function. Adding __assume(opcode <= 33u) after the guard does not
  remove the second check.
- Wrapping the switch in if (opcode <= 33u) and sending the false path to the
  common increment still emits a second switch range check. The build is
  12,153 bytes / 2,492 heads; the original table and call offsets are not
  preserved. Adding the same assumption inside the guarded block does not
  improve the result.
- Materializing switch_opcode as a separate local, guarding it, and
  applying __assume(switch_opcode <= 33u) grows the body to 12,166 bytes /
  2,495 heads, with additional stack references and shifted call sites. The
  compiler homes the intermediate separately from its switch temporary.
- Function-scoped #pragma optimize("g", on) under the parent /Od /Ob0
  profile changes the entire function to 6,127 bytes / 1,385 heads and a
  0x138 frame; it is not a local switch-only optimization and is rejected.

All these source experiments were discarded. The production source is
restored to the default-break checkpoint. The sole remaining focused
mismatch is still the native range edge at +0x0151: its destination must
be +0x2F35 while the unreferenced natural five-byte default block at +0x2C47
remains emitted and the entire function layout stays fixed.

## 2026-12-09: split shared no-op cases from the default edge

A useful source-shape control separates the three primary no-op opcodes
(5/14/28) from the default arm:

- Changing cases 5/14/28 from the shared increment goto to ordinary switch
  breaks while retaining default break preserves 12,140 bytes / 2,490
  instruction heads, 210/210 call positions, 1,127/1,127 ordered stack
  references, and the 0x534 frame. The primary table is only 31/34 exact:
  those three entries no longer target the native common increment.
- Keeping those three cases as ordinary breaks but changing default to an
  explicit goto to the common increment restores all 34/34 primary table
  destinations, plus 8/8 and 11/11 nested destinations. The full 12,140-byte
  body, 2,490 instruction heads, all 210 call positions, all 1,127 stack
  references, and frame are again exact. The only internal branch mismatch
  remains +0x0151 -> +0x2C47 instead of native +0x2F35.

This proves the 5/14/28 table aliases can be restored without their explicit
shared goto. It does not change the default range-edge lowering, so the
variant is discarded and the production source remains the prior
default-break checkpoint.

## 2026-12-09: restore the orphaned switch block with natural C++

The remaining +0x0151 mismatch is now resolved in maintained source
src/BulletRunExtendedCommands.cpp at commit bff81b7e
(gpt-web: reproduce orphaned switch exit naturally).

The primary switch no longer has a default label. Immediately after
opcode-22's unconditional continue, the source retains a bare
goto increment_command statement before case 23. This statement is
unreachable by every switch path:

- opcode 22 executes continue before it;
- all other in-range opcodes dispatch directly to their own case labels;
- an out-of-range opcode in a switch with no default skips the switch body
  and proceeds directly to the common increment after the switch.

Under the pinned MSVC 19.44 /Od /Ob0 /GL full-context build, MSVC nevertheless
emits this unreachable statement as the native five-byte orphan jump at
+0x2C47. Crucially, the no-match range guard skips the statement and branches
directly to +0x2F35. This reproduces both the orphan block and the native
range-edge destination without assembly, padding, byte injection, volatile
spills, or artificial runtime behavior.

The focused layout verifier now reports:

- 12,140 / 12,140 body bytes and 2,490 / 2,490 instruction heads;
- 210 / 210 direct calls at identical offsets;
- 130 / 130 internal direct branches at identical offsets and targets;
- 1,127 / 1,127 ordered EBP/ESP stack references;
- primary and nested switch destinations 34/34, 8/8, and 11/11;
- identical 0x534 stack-frame allocation.

A new reproducible diagnostic,
scripts/verify-bullet-run-extended-relocation-normalized.py,
also compares the linked candidate against the native body while excluding
only relocation-controlled fields. It verifies 38/38 HIGHLOW offsets and
210/210 E8 call offsets. The candidate link map resolves every one of those
210 calls to the same native target at the same call site. The remaining
11,148 non-relocation bytes compare exactly; the 992 masked bytes are the
38 four-byte HIGHLOW fields plus 210 four-byte E8 displacements.

The global-binding diagnostic still finds 20 native data-reference sites
and zero candidate-ImageBase collapses; the call-role diagnostic resolves
all 210 calls with zero unresolved symbol roles. The source repair is
committed separately from the diagnostic script at
122426c0 (gpt-web: verify relocation-normalized parent bytes).

Exactness is not yet claimed. The 38 HIGHLOW target values still require
complete canonical relocation-target replay and an accepted factory receipt.
The focused source/layout breakthrough is complete, but this parent remains
locked as the sole active function until that final gate passes.

## 2026-12-09: native negative-990 global and complete relocation replay

A full HIGHLOW-target audit found a real semantic mismatch that the earlier
layout-only and masked-byte checks could not detect. Native operands at
function offsets +0x2832 and +0x2868 both reference 0x0056FD74. The original
PE stores the float bit pattern 0xC4778000 there (-990.0f), and Ghidra shows
six readers, including both sites in this parent. The previous source used
-998.0f (0xC4798000), which was wrong.

The correction is now maintained as natural C++:

- src/NativeFloatGlobals.cpp defines native_minus_990 as -990.0f;
- src/BulletRunExtendedCommands.cpp declares and uses native_minus_990 at
  both comparisons;
- config/known-globals.csv records the native data identity at 0x0056FD74.

The pinned LTCG build retains the exact parent layout: 12,140 bytes,
2,490 instruction heads, 210 direct-call positions, 130 internal direct
branches, 1,127 ordered stack references, 34/34 + 8/8 + 11/11 switch
destinations, and the 0x534 frame.

The relocation verifier was upgraded from masking relocation fields to
actually replaying every target. It resolves the 38 HIGHLOW fields through
the native symbol/global manifests, local switch labels, PE load-config
security-cookie address, literal contents, and the function-specific EH
handler signature. It resolves all 210 REL32 calls through the pinned link
map and native function ownership. It then rewrites those fields to native
addresses and compares the complete function body.

Current result:

- 38/38 HIGHLOW target fields replayed;
- 210/210 REL32 call targets replayed;
- 12,140/12,140 complete function bytes identical after relocation replay;
- focused layout verifier PASS;
- 20 native global-reference sites checked, zero ImageBase collapses;
- 210 call roles mapped, zero unresolved roles.

The source/global correction is committed at 79418fe4
(gpt-web: restore native negative 990 threshold). The full relocation replay
verifier is committed at aeb7816a
(gpt-web: replay all parent relocation targets).

This is a complete local relocation-replayed body match, but it is not yet a
factory-accepted canonical receipt: the factory currently exposes zero
source_present and zero codegen_exact claim candidates for this parent.
Therefore the function remains the sole locked focus; no next function may
be selected until the canonical acceptance gate is available and passes.

## 2026-12-09: canonical replay worker registration blocker

The live Factory inventory exposes the exact native boundary claim for this
parent: claim:th20-main:function:0047dcf0:boundary, subject
th20-main:function:0047dcf0, start 0x0047DCF0, size 12,140, source
src/BulletRunExtendedCommands.cpp.

A replay submission was attempted with a stable idempotency key. The Factory
rejected it before queueing because repository th20 is not registered with
the configured replay worker. The service explicitly reports that repository
shell and analysis remain available, but native replay requires an operator
worker registration.

The current imported claim inventory has no source_present or codegen_exact
candidate for this subject. Therefore the local full relocation replay
(38/38 HIGHLOW, 210/210 REL32, 12,140/12,140 body bytes) remains diagnostic
evidence only. No canonical acceptance receipt exists, and the function
remains locked as the only active focus until the worker is registered and
the codegen_exact replay is accepted.

## 2026-12-09: include all native switch-table destinations in relocation proof

The linked-image replay verifier now checks the three indirect-switch tables
as part of the same reproducible run, rather than relying on a separate
layout-only report. It reads the original PE tables at 0x00480C5C (34 entries),
0x00480CE4 (8 entries), and 0x00480D04 (11 entries), locates the three
candidate indirect jumps, reads their linked table data, and compares every
destination as an offset from the parent function. All 53/53 destinations
match.

The verifier also checks the original data word at 0x0056FD74 directly:
0xC4778000, the exact -990.0f value used by the corrected C++ global.
This guards against a future accidental regression to -998.0f while leaving
the parent instruction layout unchanged.

Latest focused verifier result:

- 38/38 HIGHLOW targets replayed;
- 210/210 REL32 targets replayed;
- 53/53 switch-table destinations exact;
- native -990.0f data identity verified;
- all 12,140 parent bytes exact after relocation replay.

The strengthened verifier is committed at 2c064fed
(gpt-web: verify all parent switch table targets).

The remaining limitation is external to source/codegen: the live factory
replay-submission configuration still does not register repository th20.
The inventory exposes the parent boundary but has no imported source_present
or codegen_exact claim, and the configured worker repository list excludes
th20. Until that worker is registered and a fresh canonical codegen_exact
receipt is accepted, this function remains the only active focus. No
function switch is permitted.


## 2026-12-09: semantic names for Bullet interpreter state

The full local parent match allowed several strongly evidenced Bullet state
members to be named without changing their layout or generated instructions.
The shared Bullet structure now records these original offsets explicitly:

- extended_command_index at +0x38: indexes metadata.commands, is incremented
  after commands, and is initialized from ShotMetadata::field_44 by the
  emitter;
- command_loop_remaining at +0x3C: opcode 16 loads the repeat count, decrements
  it on each backward command transfer, and clears it on loop completion;
- sound_effect_index at +0x40: receives ShotMetadata::alternate_sound and is
  passed to request_effect by the command interpreter, command-3, boundary,
  and wrap paths. Its signed 32-bit type preserves the -1/no-sound sentinel;
- bullet_type and bullet_color_index at +0x4C/+0x4E: the existing Bullet::type
  and Bullet::color_index accessors return these fields, and the emitter uses
  them to select BulletStyle and color data;
- collision_cooldown at +0x18: is set by the bullet-clear command, decremented
  during physics, and gates collision, graze, and cancellation paths. The
  related set/clear helpers now use collision-cooldown names.

Compile-time offsetof assertions preserve all five native offsets. The
affected producer/consumer translation units were compiled with explicit
pinned x86 MSVC profiles, including Bullet, BulletEmitter, BulletCommand3,
BulletBoundary, BulletWrap, BulletCollision, BulletPhysics, all three
cancellation paths, and EnemyStateBulletClearOpcode. The full-context LTCG
parent was rebuilt after each header/source change.

The semantic-debt router for src/BulletRunExtendedCommands.cpp now reports
17 anonymous-identifier candidates, down from 71 before these focused
renames. It reports zero raw-member-access, absolute-address, or opaque-
storage candidates for this file. This is a lexical routing heuristic, not
semantic-completion credit; remaining identifiers belong to other records
such as ShotMetadata, LaserParameters, EnemySpawn variables, and still-opaque
Bullet state.

The five semantic commits are:
c26c53db (name Bullet extended command cursor),
73220b54 (name Bullet alternate sound index),
26b9b375 (name Bullet style type and color fields),
c51f48af (name Bullet command loop counter), and
c41f799a (name Bullet collision cooldown).
After these changes, the focused layout verifier still passes and the
relocation verifier still reports 38/38 HIGHLOW, 210/210 REL32, 53/53 switch
destinations, and 12,140/12,140 body bytes exact after native relocation
replay.

Factory canonical acceptance remains blocked by the replay-worker
registration boundary described above. The parent remains the only active
function until that separate canonical gate passes.


## 2026-12-09: semantic names across Bullet, shot, laser, and enemy spawn records

The interpreter's opcode 13, opcode 24, and opcode 27 paths were followed
through their actual producers and consumers. The resulting names preserve
the original ABI/layout while making the natural C++ source describe the
gameplay data flow.

ShotMetadata / EtamaArgInf now names:
- radial_spawn_offset at +0x00: BulletEmitter applies it as a polar offset to
  each emitted bullet; all four EnemyState laser opcodes copy it to the
  corresponding laser radial_offset.
- spread_pattern at +0x38: BulletEmitter switches over the native 0..12
  emission-pattern modes. EnemyState queued-shot property opcode 607 writes
  this exact 16-bit field; Line and Curve ECL firing copy the same pattern.
- initial_command_index at +0x44: BulletEmitter copies this 32-bit value to
  Bullet::extended_command_index; Line and Curve shot creation propagate it
  as the child command index.

LaserType0Parameters now names:
- initial_length at +0x14: LaserLineInf::initialize_laser copies this into
  its live endpoint length, and LaserLineInf::advance grows it toward the
  separate target length.
- initial_sound at +0x48: the line-laser initializer plays it once on create.
- motion_sound at +0x4C: line command transitions and boundary reflections
  play it through request_effect. EnemyState opcode 702 maps the metadata
  sound/alternate_sound pair to these two distinct roles.

EnemySpawn now names its +0x20 EnemyCounters payload script_variables.
Opcode 24 populates its eight ECL argument slots; Enemy::apply_spawn copies
the payload into the new EnemyState's counter/variable block, and the
existing EnemyState spawn opcode copies that same block back into EnemySpawn.
The original 84-byte EnemySpawn layout is preserved with an offsetof assertion.

The following commits contain the source changes:
7691ab08 (name shot metadata pattern and cursor),
afc044bb (name line laser initial and motion fields), and
69c9672c (name EnemySpawn script variable block).

The directly affected producer/consumer translation units were compiled with
the pinned x86 MSVC profiles. The full-context parent LTCG build was rerun.
The focused parent layout verifier still passes, and the complete relocation
replay remains 38/38 HIGHLOW, 210/210 REL32, 53/53 switch destinations, and
12,140/12,140 body bytes exact after replaying all native relocation targets.
The call-role audit still maps all 210 calls with zero unresolved roles, and
the global-binding audit still finds zero candidate-ImageBase collapses.

The semantic-debt router now reports 12 anonymous-identifier candidates for
src/BulletRunExtendedCommands.cpp, down from 17 after the first Bullet-only
renames and 71 before the naming work. It reports zero raw-member-access,
absolute-address, and opaque-storage candidates for the parent source. This
heuristic is not semantic-completion credit.

Factory canonical acceptance remains unavailable: the current replay-worker
configuration lists th04, th08, th09, th095, th10, and th105, but not th20.
A fresh submission for claim
claim:th20-main:function:0047dcf0:boundary was rejected before queueing with
the explicit error that repository th20 is not registered with the configured
replay worker. source_present and codegen_exact candidate counts remain zero.
Do not select another function until a fresh canonical codegen_exact receipt
for this parent is accepted.


## 2026-12-09: close the remaining parent-source naming frontier

The opcode-15 destination and the opcode-24 Enemy variable/spawn records were
traced through their native producers, lifetime paths, and typed ECL accessors.

Bullet::script_parameter is the raw 32-bit member at +0x2C. Native opcode 15
copies command operand +0x10 directly to this slot with a plain MOV, not a
numeric float conversion. Bullet construction and deactivation both clear
the word. A focused scan of the registered Bullet method bodies found no
in-tree gameplay read of the member; the one +0x2C read in
BulletController::rebuild_active_bullets is a controller draw-array slot,
not a Bullet receiver field. The name therefore records the observed script
parameter role without inventing an undocumented consumer. An offsetof
assertion protects +0x2C.

EnemyCounters is the 48-byte ECL variable block: four integer slots at
+0x00..+0x0C followed by eight float slots at +0x10..+0x2C. The exact mapping
is corroborated by Enemy::integer_destination and Enemy::float_destination:
the native negative ECL variable indices resolve to these typed slots for
the current Enemy, selected Enemy, and EnemyController data. The names are
script_integer_0..3 and script_float_0..7. EnemyStateBulletClearOpcode's
duration source is now explicitly script_float_0.

EnemySpawn now names +0x0C identifier and +0x10 base_pattern_kind. The
native consumer copies the former into EnemyState::identifier_188 and passes
the latter to EnemyPattern::set_base_kind. The +0x20 script_variables block
retains the named EnemyCounters layout and all original offsets.

LaserType1Parameters::alternate_sound at +0x44 preserves the second sound
value assigned from ShotMetadata::alternate_sound by EnemyState opcode 703.
The original -1 sentinel in the Bullet opcode-13 laser branch is retained.
No in-tree consumer of this type-1 field has been found, so the name describes
the observed data mapping rather than claiming a playback path.

The semantic commits for this continuation are:
- 66928747 (name Bullet opcode 15 script parameter)
- 3ed79798 (name Enemy ECL variables and spawn fields)
- 8cd51248 (name LaserType1 alternate sound)

All directly affected translation units were compiled with pinned x86 MSVC
profiles. After each group the full-context parent LTCG candidate was rebuilt
and the focused layout and relocation-replay checks were rerun. The final
parent check remains:
- 12,140/12,140 native body bytes after relocation replay;
- 2,490/2,490 instruction heads;
- 210/210 E8 call sites and targets;
- 130/130 internal branch targets;
- 1,127/1,127 ordered stack references;
- 38/38 HIGHLOW and 210/210 REL32 relocations;
- 53/53 destinations across all three native switch tables.

The semantic-debt router now reports zero candidates in all four categories
for src/BulletRunExtendedCommands.cpp: anonymous-identifier,
raw-member-access, absolute-address, and opaque-storage. This is a lexical
source-routing result only; it is not proof that every gameplay behavior is
understood and does not award exactness credit.

The Factory gate is still external to the local source/codegen result. The
replay submission for claim claim:th20-main:function:0047dcf0:boundary was
previously rejected because th20 is not registered with the configured
canonical replay worker. source_present and codegen_exact candidates remain
absent. Keep this 12,140-byte parent as the only active focus until a fresh
canonical codegen_exact receipt is accepted; do not switch functions and do
not run a whole-project cold replay.


## 2026-12-09: assert the full Bullet dispatcher receiver contract

The parent source reads/writes a broad set of direct Bullet members. The
maintained Bullet.hpp now asserts their native receiver offsets explicitly:
flags +0x14, collision cooldown +0x18, animation +0x1C, speed +0x20,
script parameter +0x2C, command cursor +0x30, cancel script +0x34,
extended-command cursor +0x38, loop counter +0x3C, sound +0x40,
draw group +0x44, scale +0x48, type/color +0x4C/+0x4E, state +0x50,
animation handle +0x5C, draw link +0x60, position/velocity +0x64/+0x70,
size +0x7C, angle +0x84, command flags +0x90, metadata +0x98,
commands +0xA0, Vector3/float interpolation +0x420/+0x474, Timer block
+0x4A0, view index +0x51C, and Context +0x520. Existing assertions for
Bullet size, style, color, flags and controller storage remain in place.

The first compile intentionally caught an incorrect proposed flags offset:
IntrusiveLink<Bullet> contains five pointers (0x14 bytes), so flags begin
at +0x14 and not +0x10. The assertion was corrected to the actual type layout;
the complete set compiles under the pinned i386 MSVC profile. The follow-up
assertions cover the two members not added in the first commit (AnimationHandle,
draw_next) and the native Vector2 size at +0x7C.

The original opcode-13 cancel flag was also rechecked at native instruction
level. 0x0047F95F performs CMP dword ptr [EBP-0x3E8], 0, so the source's
raw-word union check is the correct representation. Do not change it to a
floating-point comparison merely because the decompiler inferred a float
local.

The two source commits are:
- 256ab095 — gpt-web: assert Bullet dispatcher receiver offsets
- 369414c0 — gpt-web: assert Bullet animation and size offsets

The focused parent rebuild after both changes retains the exact local
relocation-replayed result: 12,140/12,140 body bytes, 2,490/2,490 instruction
heads, 210/210 direct calls, 130/130 internal branches, 1,127/1,127 ordered
stack references, 53/53 switch destinations, 38/38 HIGHLOW and 210/210
REL32 targets.

Factory registration was independently rechecked. The th20 repository and
target-bound Ghidra provider are present, but the explicit canonical replay
worker configuration still registers only th04, th08, th09, th095, th10 and
th105. factory_list_claims returns zero source_present and zero
codegen_exact candidates for th20; no th20 replay job exists. Keep the
12,140-byte parent locked as the sole target. A local replay pass is not an
accepted Factory receipt, and no next function may be selected before the
canonical codegen_exact claim is accepted.


## 2026-12-09: express the orphaned opcode-22 edge as a switch break

The unreachable statement after opcode 22's unconditional continue is now
break rather than goto increment_command in
src/BulletRunExtendedCommands.cpp. It is a switch exit to the same shared
increment tail, and MSVC /Od emits the same native orphan branch without a
named cross-scope goto.

The focused MSVC 19.44 /Od /Ob0 /GL full-context build and relocation replay
were rerun after this source change. The complete linked function remains
12,140/12,140 bytes with 2,490/2,490 instruction heads, 210/210 direct calls,
130/130 internal branches, 1,127/1,127 ordered stack references, 53/53 switch
destinations, 38/38 HIGHLOW and 210/210 REL32 targets. The linked candidate
was also inspected directly: its bytes at function offsets +0x2C47 and
+0x0151 are respectively E9 E9 02 00 00 and 0F 87 DE 2D 00, identical to
the original PE; the orphan jump still reaches the common increment tail at
+0x2F35. Candidate role mapping remains 210/210 with no unresolved symbols,
and the 20-site global-binding audit reports no candidate-ImageBase collapse.

This supersedes the earlier source-spelling note in the orphan-block section:
the exact unreachable edge is now expressed as a break, not a goto.
The semantic commit is fd330025 (gpt-web: express orphan switch edge with
break). The Factory canonical replay worker remains unavailable for th20,
so this remains a locally relocation-replayed result rather than an accepted
Factory exact receipt.


## 2026-12-09: replace opcode 26 and 30 local goto exits

Opcodes 30 and 26 both had a positive-operand path that jumped to a label
immediately before the switch break, while the non-positive path incremented
the command index and continued the interpreter loop. Each has now been
expressed as a direct if/else followed by an ordinary switch break:

- opcode 30 keeps its flag 0x40000000 and slot-5 Timer assignment;
- opcode 26 keeps its flag 0x04000000 and slot-13 Timer assignment;
- both non-positive paths still increment the cursor exactly once and
  immediately continue the loop.

Each edit was built separately with the pinned full-context MSVC 19.44
/Od /Ob0 /GL profile and passed the complete linked parent replay. After
both edits the parent remains 12,140/12,140 bytes and 2,490/2,490 instruction
heads; all 210 direct calls, 130 internal branches, 1,127 ordered stack
references, 53 switch destinations, 38 HIGHLOW and 210 REL32 targets match.
The final candidate role audit maps 210/210 calls with no unresolved symbols;
the 20-site global audit reports zero ImageBase collapses.

The source commits are:
- da6c4941 — gpt-web: simplify opcode 30 switch exit
- 0df41db0 — gpt-web: simplify opcode 26 switch exit

These changes preserve the locked 12,140-byte Bullet command interpreter as
the sole active target. The local linked-image replay remains distinct from
Factory canonical acceptance, which is still blocked by th20 worker
registration.


## 2026-12-09: preserve raw cancel words and uncommon dispatcher edges

Opcode 13's cancel-after-fire operand is a raw 32-bit word. Its native branch
compares the saved DWORD against zero after the BulletController fire call;
it does not perform a floating-point comparison. The source's local union
had only its bits member read, so it is now a direct const uint32_t copied
from operand_18_word. The post-fire cursor increment, cancel call and loop
continue retain their original order. The pinned full-context parent replay
remains byte exact.

The opcode-27 nested laser-kind switch handles kinds zero and one. Its native
default branch jumps directly to the command-loop header without incrementing
the extended-command cursor. The C++ default-break followed by the outer
continue intentionally preserves this retry behavior; it is not a missing
cursor increment. A raw PE disassembly of the native default target confirms
the direct jump to 0x0047DD36.

Opcode zero is terminated by the early command-opcode guard before the
primary switch, but the 34-entry native jump table still contains a real
opcode-zero destination at 0x0047DEE2. That body sets the first command flag,
resets its Timer and clears the vector Z component before joining the shared
increment tail. The unreachable C++ case is retained to preserve the native
table destination and code body.

The primary switch deliberately has no default label. The native unsigned
range check for values above 33 branches directly to the common increment
tail at 0x00480C25. The source keeps that no-default structure and the shared
increment label after the switch.

The relevant source commits are:
- 9fb6f3b7 — gpt-web: simplify opcode 13 cancel flag
- 57cc0207 — gpt-web: document opcode 27 retry default
- 47c8d8af — gpt-web: retain unreachable opcode zero arm
- 0e847e96 — gpt-web: document primary switch range tail

The affected parent was rebuilt with the pinned MSVC 19.44 full-context LTCG
profile after each source change. The final focused replay remains 12,140/
12,140 body bytes, 2,490/2,490 instruction heads, 210/210 direct calls,
130/130 internal branches, 1,127/1,127 ordered stack references, 53/53
switch destinations, 38/38 HIGHLOW and 210/210 REL32 relocations exact after
native relocation replay. The call-role audit maps all 210 calls, and the
20-site global-reference audit finds zero candidate-ImageBase collapses.


## 2026-12-09: typed aim/cancel modes and a goto-free dispatcher tail

The nested opcode-4 switch now uses a local fixed-underlying-type
BulletAimMode enum (int32_t). Its eight values correspond to the native
0x00480CE4 table. Modes 0, 1 and 4 store the selected aim; mode 2 adds the
selected target angle to the direction toward the saved position; mode 3 adds
the selected angle to the saved angle; modes 5 and 6 independently consume a
signed random value and scale it by operand_00; mode 7 chooses current angle,
player direction, or a literal angle from operand_00 and independently adds a
random speed offset. Modes 1 and 4 share a native target; modes 5 and 6 remain
separate cases and separate random calls.

The opcode-4 mode-7 sentinel globals were verified in NativeFloatGlobals.cpp
and against the native COMISS branches: native_selector_min is -999990.0f,
which selects the current Bullet angle, and native_990 is +990.0f, which
selects direction_to(player). Values between them are used literally. The
native COMISS/JB behavior also agrees with the C++ ordered comparisons for
unordered inputs; NaNs take the explicit-angle branch.

The opcode-9 BulletStyle cancel_type dispatch now uses a local
BulletCancelBehavior enum (uint32_t). Values 0..10 describe the native
cancel-script policy: color-index-derived script, per-color script table,
no-script sentinel, fixed scripts 0x12/0x08/0x0E, color-record script, and
fixed scripts 0x107/0x10A/0x10D/0x116. The raw BulletStyle field and all shared
record layouts remain unchanged. Unknown values still fall through without a
default action.

The primary switch's last goto increment_command was removed. Opcode 33 still
falls through to the no-op opcode 5/14/28 group; that group now uses break and
naturally reaches the single increment after the switch. The switch remains
without a default, so the native unsigned out-of-range branch also reaches
that same increment. This leaves the parent source with no goto statements
and no cross-switch labels.

The explicit alignas(8) on the local uint64_t unhandled_flags mask was also
removed. MSVC 19.44's natural x86 alignment preserves the original 0x534
stack frame, all ordered stack references and the complete parent bytes.

The three source commits are:
- ab21c301 — gpt-web: type Bullet aim and cancel modes
- b4b499d8 — gpt-web: remove final dispatcher goto
- 86e19636 — gpt-web: use natural mask alignment

The focused full-context LTCG build and complete native relocation replay
were run after each source change. The final result remains 12,140/12,140
body bytes, 2,490/2,490 instruction heads, 210/210 direct calls, 130/130
internal branches, 1,127/1,127 ordered stack references, 53/53 switch
destinations, 38/38 HIGHLOW and 210/210 REL32 targets. Candidate call roles
remain 210/210 with no unresolved symbols; both CRT runtime helper checks
pass; the 20 native global-reference sites still have zero ImageBase
collapses. The semantic-debt router reports zero candidates in all four
lexical categories, which is not exactness credit.


## 2026-12-09: opcode-9 selector bits and opcode-27 laser creation schema

Opcode 9 uses bit 15 of operand_10_word to choose between loading an enemy
animation script and replacing the Bullet style. It separately uses bit 15
of operand_14_word, only on the style-replacement path, to request the
mode-2 animation interrupt. Although both masks are 0x8000, they are distinct
semantic flags attached to distinct operands. The low 15 bits of either
payload are selected by the shared 0x7FFF mask. These are now named
opcode9_enemy_animation_script_flag, opcode9_interrupt_animation_mode2_flag,
and opcode9_payload_mask.

Opcode 27's inner selector is now a uint32_t-backed LaserCreationKind enum:
line=0 creates LaserType0Parameters and enters LaserLineInf initialization;
infinite=1 creates LaserType1Parameters and enters LaserInfiniteInf
initialization. The full DWORD is deliberately retained: native code compares
the full 32-bit operand and routes any other value to the existing retry path.
No 16-bit narrowing is allowed.

The Type-1 operand_1C packing is named explicitly:
- bits 0..7: LaserType1Parameters::flags;
- bits 8..15: the command index;
- bit 16: cancel after create_laser;
- bit 1 is forced on and later copied by LaserInfiniteInf::cancel_segments
  to child Type-0 flag bit 0;
- bit 0 of the low-byte flags is consumed by LaserInfiniteInf::slot_18 to
  follow the currently selected enemy when one exists.

The Type-1 post-create cancellation local is now named cancel_after_create,
whereas opcode 13 retains cancel_after_fire for the post-fire Bullet path.
This reflects their actual distinct side-effect points.

The source commits are:
- f993e408 (name opcode 9 animation flags)
- c8bfa2ae (name opcode 27 packed laser fields)
- 9389d60f (distinguish laser create cancellation)
- 2eac1e26 (type opcode 27 laser creation kind)
- 0a2a6686 (document Infinite laser flag flow)

Each source change was rebuilt with the pinned full-context LTCG profile and
passed the focused parent layout and complete native relocation replay. The
latest result remains 12,140/12,140 body bytes, 2,490/2,490 instruction heads,
210/210 direct calls, 130/130 internal branches, 1,127/1,127 ordered stack
references, all 53 switch destinations, 38/38 HIGHLOW and 210/210 REL32
relocations. The frame remains 0x534. A trial that introduced a local pointer
alias for the opcode-13 second command record changed the body to 12,143 bytes
and the ordered stack layout; that experiment was reverted and is not part of
the committed source.


## 2026-12-09: clarify selector inputs and shot metadata ownership

The shared selector signature is
`select_bullet_aim(view_index, fixed_angle, position, direction_code, deviation)`.
The parent locals are now named after these actual inputs, not the movement
fields that consume the selected result:
- opcodes 2, 32 and 21: operand_04 is direction_code; operand_08 is deviation;
- opcode 4: operand_00 is direction_code; operand_08 is deviation;
- opcode 27 Type-0 Line Laser: first-record operand_00 is direction_code;
  second-record operand_0C is deviation;
- opcode 13: first-record operand_00 is direction_code; second-record
  operand_0C is deviation.

The Type-0 Line Laser source keeps the original native load order when naming
these locals: it reads the second-record deviation first and the first-record
direction code second, then passes them in the selector's direction/deviation
argument order. A trial that swapped those declaration loads retained the
same byte count but changed ordered stack references and instruction heads;
that version was rejected. The corrected load order restores exact replay.

Opcode 13 is a paired 44-byte command-record protocol. The first record
provides spread_pattern, initial_command_index, count, rows, selector code,
angle step, speed and speed step. The second record's operand_0C is consumed
as selector deviation before advancing the command pointer. After advancing,
its operand_10, operand_14 and operand_18 provide shot type, color and the raw
cancel-after-fire DWORD. The cursor advances once for each record.

The local ownership names are now shot_metadata_allocator,
spawned_shot_metadata_owner (the shared_ptr owner),
spawned_shot_metadata (a non-owning raw observer) and shot_parameters. Only
the parent command vector is copied into the new metadata. EtamaArgInf's
constructor defaults sound=21 and alternate_sound=38 remain unchanged.
BulletController::fire emits rows/columns and plays metadata.sound after the
emission loop; BulletEmitter copies metadata.alternate_sound to each Bullet's
sound_effect_index. These are two distinct sound lifetimes, so copying the
entire parent metadata object would be incorrect.

Opcode 27's two stack parameter objects are now independently named
line_laser_parameters and infinite_laser_parameters. Their continuation
records are distinct: Line consumes initial/motion sounds, target length,
width, radial offset and command index; Infinite consumes delay/grow/sustain/
shrink timers plus width and radial offset.

The five source commits are e591fd1e, 35acb7e8, 17e51ab6, ef37312d and
cbb54ffe. The pinned MSVC 19.44 full-context LTCG build and complete
relocation replay after the final source edit still match 12,140/12,140 body
bytes, 2,490/2,490 instruction heads, 210/210 direct calls, 130/130 internal
branches, 1,127/1,127 ordered stack references, 53/53 switch destinations,
38/38 HIGHLOW and 210/210 REL32 targets, with the original 0x534 frame.


## 2026-12-09: close the Type-0/Type-1 segment flag bridge

Opcode 27 Type-0 Line Laser creation now ORs the named
`laser_type0_flag_bit_0` into its parameter word instead of using a literal.
The matching Type-1 `laser_type1_child_segment_flag` is 0x2; the Infinite
segment cancellation path copies `(parameters.flags >> 1) & 1` into the child
Type-0 bit-0 field. The Type-0 name is deliberately neutral: the transfer is
confirmed, but the full runtime meaning of Type-0 bit 0 has not been promoted
beyond that evidence.

Three compile-time assertions verify that Type-1 operand_1C's low-byte flags,
8-bit command index and bit-16 cancel flag have pairwise-disjoint masks. The
source commits are 42ed84fd (name Type0 laser segment flag) and 6f12985f
(assert packed laser operand masks).

The full-context MSVC 19.44 LTCG build and focused parent relocation replay
were rerun. They remain 12,140/12,140 body bytes, 2,490/2,490 instruction
heads, 210/210 direct calls, 130/130 internal branches, 1,127/1,127 ordered
stack references, 53/53 switch destinations, 38/38 HIGHLOW and 210/210
REL32. The original 0x534 stack frame is unchanged. Canonical Factory
acceptance remains a separate gate.
