# AnimationPoolOwner::draw: C1 typed-IL and call-lowering frontier

This note records a live C1/C2 investigation of the still-NONEXACT
`AnimationPoolOwner::draw` parent. It does not claim that a same-size object or
an unparsed IL byte stream is exactness evidence. The production source remains
unchanged at this checkpoint.

## Live C1 typed-IL capture

At the C2 pass-driver entry, `-il` points to a small root object rather than a
flat stream. Its first five qwords are segment pointers and the next five
qwords are byte lengths. A capture of the current `src/AnimationDrawBoss.cpp`
translation unit produced these five segments:

| Segment | Length | Observed contents |
|---|---:|---|
| 0 | `0x346b4` | source paths, mangled function names and compiler identifiers |
| 1 | `0x1e367` | identifier records, including local names in `draw` |
| 2 | `0x6b762` | opaque typed expression/statement record stream |
| 3 | `0x3aa4` | compact source/function mapping records |
| 4 | `0x76be9` | type and symbol records |

The dump is kept under `.analysis/draw-boss-session/c2debug/` and is not a
committed compiler artifact. `scripts/inspect-animation-draw-boss-c1-typedil.py`
prints the segment sizes, the target symbol offset and candidate segment-2
references found after selected identifier records. These references are
reported as offsets only; the expression bytecode and opcode schema remain
undecoded.

For the first mode35/36 local-record group, the current capture contains these
identifier records and candidate segment-2 offsets:

| Identifier | Segment-1 record | Candidate segment-2 offset |
|---|---:|---:|
| `quad_count` | `0x16ec5` | `0x5a590` |
| `inherited_scale` | `0x16f46` | `0x5a591` |
| `adjusted_scale` | `0x16ea1` | `0x5a592` |
| `second_color` | `0x16ee5` | `0x5a593` |
| `shape_width` | `0x16f25` | `0x5a594` |
| `aux_half` | `0x16f07` | `0x5a596` |
| `first_color` | `0x16f6b` | `0x5a59d` |

The offsets are useful anchors for comparing captures, not a declaration of
the serialized node format. A complete decoder is still needed before making
claims about C1 tree shape.

## Isolated C1 argument-lowering controls

Four small source controls were compiled with the same pinned MSVC 19.44
`/Od /Ob0` profile and captured from the live C2 entry:

| Source form | Segment-2 length | Relevant generated order |
|---|---:|---|
| two-argument `sink2(getter()+h/2, w+h/2)` | `0x10b` | width half first, then getter, then scale half |
| three-argument `sink3(getter()+h/2, w+h/2, h)` | `0x115` | width half first, then scale half, then getter; scale add uses XMM1 |
| reordered `sink3(getter()+h/2, h, w+h/2)` | `0x115` | width half first, then getter, then scale half |
| nine-argument `sink9(x,y,getter()+h/2,w+h/2,...)` | `0x169` | width half first, then scale half, then getter; scale add uses XMM1 |

The argument count/order changes the C1 record stream and the resulting C2
lowering. The nine-argument control proves that a call-containing scale
expression can naturally produce the native-style `fstp`/XMM1/register-add
sequence, but it also precomputes the width expression before the getter. The
native parent instead computes the scale half, calls the getter, forms the
adjusted scale, and only then computes the width half while preparing the
renderer arguments. Thus this control is explanatory, not a promotable source
rewrite.

A `__thiscall` member control with the same native parameter order was also
compiled. Under MSVC 19.44 it still computes the width expression before the
scale expression, unlike the target binary. A reversed source operand order
and a `register` local do not solve the discrepancy: the former changes which
value becomes the `addss` destination, and MSVC 19.44 warns that `register` is
unsupported and emits identical code.

## Native acceptance windows

The native mode35 window at `0x0044487e` computes the scale half, calls the
inherited-scale getter at `0x00444896`, materializes the x87 result at
`[ebp-0x148]`, loads the getter result into XMM0 and the half into XMM1, then
uses `addss xmm0,xmm1` at `0x004448b1`. Its width half is computed later at
`0x004448e8` and combined while pushing the renderer arguments.

Mode36 follows the same order: scale half at `0x0044496b`, getter call at
`0x00444983`, x87 materialization at `[ebp-0x164]`, XMM0/XMM1 loads and
`subss xmm0,xmm1` at `0x0044499e`; width subtraction is formed later at
`0x004449d5`–`0x004449e7`.

These are the acceptance conditions for the next source experiments. The
first-result write-only stores at `[ebp-0x160]`, the getter call positions,
the two XMM1 reloads, and the later width expressions must be recovered
without inline assembly, padding, or unrelated changes to other modes.

## Next compiler question

The current source's named `aux_half` and `inherited_scale` locals let C2 fold
the half reload into a memory-source `addss/subss`. The native has an explicit
XMM1 reload. The remaining problem is to discover which natural source-level
lifetime/tree causes MSVC to retain the spilled half as a register operand
while still delaying the width expression until after the getter. The live
C1 segments and C2 stack-allocation snapshots provide concrete anchors for
that investigation; the expression opcode stream and relevant C2 local-node
records are not yet decoded.
