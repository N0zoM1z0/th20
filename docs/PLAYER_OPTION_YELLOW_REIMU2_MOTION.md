# Yellow Reimu2 PlayerOption motion

The complete callback at `0x00536AC0` reproduces 652 bytes and 163 instructions
under locked canonical comparison. Three 26-byte initializers also match,
giving four accepted authored roots and 730 code bytes. The complete affected
replay and runtime comparisons pass on the repository's locked Japanese
TH20 v1.00a Steamless target.

## Native behavior and owner

The diagnostic-identified Reimu2 owner selects initializers `0x005361F0` and
`0x00536580` in vtable slots 10/11 at `0x00576438`. They write the same actual
PlayerOption member pointer to +0x11C and +0x120 respectively. Marisa2's
slot 11 at `0x00537A10` writes its already accepted `0x00537EC0` callback to
+0x120; slot 10 and its primary assignment were accepted separately. These
original slots and assignments establish the concrete owner and both callback
fields independently of the compiled code being compared.

On option Timer frame zero, Reimu2 assigns a random angle to +0xD4. Its orbit
uses x = sin(angle) * 40 and y = sin(angle * 2) * 8. Each fixed-position
component obtains a fresh Context -> Player -> fixed-position reference,
then adds the corresponding signed conversion of orbit * 128. The live
Player focus flag selects offset 0 or 1, added through the actual IntPoint
aggregate-return operator.

The unfocused branch advances the angle by pi * 2 / 1000 plus a uniform
random fraction of that step. The focused branch changes only the constant
base to pi * 2 / 3000; its random term still divides by 1000. The two original
calls and their per-branch evaluation order are retained. The option Timer
increments at the common tail. This motion uses fixed axes; the separately
accepted [Marisa2 motion](PLAYER_OPTION_YELLOW_MARISA2_MOTION.md) rotates its
25/8 orbit through the selected option offset direction.

All three Weapon initializers store real four-byte PlayerOption member
pointers at the appropriate +0x11C/+0x120 fields and return with RET 8.
Each complete emitted contribution has nine instructions and one pointer
relocation. The diagnostic factory/vtable/member-callback chain and custom
motion behavior corroborate the four game-authored entries.

## Compiler and independent data bindings

Locked MSVC 19.44.35211 x86 C++20 with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc` reproduces the complete body on the first natural
source probe. Player coordinate lookup precedes orbit conversion in each
addition, reusing the observed evaluation order from the Marisa2 work.
All 44 motion relocation fields and all three initializer pointer fields
are independently bound before complete comparison. The full motion matches
uniquely before its address is used by either Reimu initializer. All control
flow heads agree with attested Ghidra listings and are reachable.

The 40.0 literal has two raw byte hits. Its emitted COFF scalar section has
four-byte alignment; only `0x00570560` satisfies that identity. The other
hit at `0x00597ABE` is unaligned. The 3000.0 literal uniquely selects
`0x00575698`. Other constants and callees reuse established canonical roles.
No relocation in the parent supplies its own destination.

## Affected validation

The public layout and existing member signatures are unchanged. The only
shared input change is the new PlayerStorage.hpp member declaration. Captured
include closures select 220 existing units in 68 providers. Four new roots
add two providers. Fresh canonical comparison passes all four new units in
two providers and all 220 existing units in 68 providers: 224/224 units in
70 fresh providers.

All six nonexact frontier receipts omit the changed header. Their passing
complete runtime evidence from the preceding motion checkpoint is reused;
their current receipts and hashes are checked without another cold build.
All 68 existing providers retain their entire runtime bytes and relocation
roles, with no symbol normalization. Both new canonical providers preserve
the complete successful private runtime. The target and 1,278 unaffected
canonical/frontier files retain their hashes.

Evidence is `.analysis/gpt61-yellow-reimu-option-motion/`: attested owner,
secondary initializer, native and xref queries; private inputs; `private-proof.log`;
the captured affected scope and exact header diff; `new-replay.log`, `affected-replay.log`, `canonical-proof.log` and
`products-check.log`. Canonical outputs are Motion.obj and Initializers.obj
under `build/gpt61-yellow-reimu-option-motion/`. Completed duplicate preimages
were removed after checking retained hashes; private source/header inputs
and the exact hypothesis diff remain.
