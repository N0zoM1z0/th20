# PlayerShot growing beam

Natural C++ privately reproduces the complete 447-byte callback at
`0x00502DB0`: all 128 instruction heads and 28 independently bound relocations.
Its 47-byte `Animation::set_scale_x` dependency also agrees completely.
Canonical publication and affected replay remain pending; no new exact credit
is assigned at this checkpoint.

## Native behavior

Every invocation adds 0.1 to Motion speed; there is no Shot-state guard.
The fallback length is 16. The callback finds animation child identifier 9,
ordinal 0 through the real handle. If present, it adds current Motion speed
to that child's X scale, marks scale dirty through `set_scale_x`, and reads
back the new scale as length.

If the DamageHandle resolves, normalize the Motion +0x38 vector to
`-length/2`, then add the Shot position. Publish that position, the current
Motion angle, dimensions `(length,28)` and Shot damage to the DamageRegion.
The native normalization helper preserves its existing small-magnitude path;
substituting velocity multiplication would change behavior. Return 1 when the
Shot Timer is at least 130 and 0 otherwise, independently of handle resolution.
The setter writes Animation +0x50 and ORs bit 2 into the +0x49C flags word.

## Language mode and value materialization

Locked MSVC 19.44.35211 x86 C++14 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc` reproduces the callback.
The same maintained source can compile against the actual PlayerStorage,
Animation, DamageRegion and MotionMath headers without an interface substitute.
The setter uses the existing C++20 profile. These are per-provider results.

A minimal probe with the real Motion/Vector3 declarations isolates the first
mismatch: C++14 emits a 52-byte call that pushes the float argument before
calling the Motion vector getter; C++20 emits 73 bytes and uses two additional
stack homes. In the full callback the native frame is 0x48, while the C++20
candidate uses 0x50. Braced assignment to the existing Vector2 then preserves
the native direct temporary loads. Parenthesized construction in C++14 emits
446 bytes; braced assignment gives all 447. The corrected same-source C++20
control emits 463 bytes. All shared interface declarations remain unchanged.

Explicit float/const-reference casts, a private pointer-return hypothesis,
`noexcept` on the getter, strict floating-point mode and disabled EH did not
remove the C++20 staging. No public ABI correction follows from those failed
controls. The original 462-byte first draft also guessed dimensions.y as 8;
locked data inspection corrects it to 28 before complete comparison.

## Independent bindings and complete evidence

The 28.0 literal uses the independently accepted progress-marker spacing
object at `0x0056FD48`. Other callees, constants, the sign mask and security
cookie already have canonical identities. All relocations bind independently
of the parent field under comparison. Neither contribution owns a switch
table, shared tail or EH graph. All branches target reviewed instruction heads;
complete replay includes every PE HIGHLOW position.

Evidence is `.analysis/gpt61-shot-growing-beam/`: attested native listings,
`inputs/`, the C++14/C++20 argument probes, profile controls and
`private-proof.log`. The active parent pair is
`build/gpt61-shot-growing-beam/Frame-cpp14.obj`; the full same-source modern
control is Frame-modern.obj. Keep the isolated source/header context until
canonical providers supersede it.
