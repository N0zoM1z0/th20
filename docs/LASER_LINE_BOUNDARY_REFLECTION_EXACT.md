# Line boundary reflection

Line virtual +0x6C now reproduces the complete 1,717-byte native method at
`0x004D49E0`: all 434 instruction heads and 65 independently resolved
relocations match. The method supplies opcode 6's boundary reflection behavior
and adds one authored exact function. Existing shared declarations suffice.

## Endpoint and four edge tests

The method constructs the endpoint from the Laser's angle and current length,
adds its world position and clears endpoint z. It proceeds only when the
existing Bullet screen test reports that endpoint outside the unpadded frame.

Command slot 4's `word_38` selects four independently evaluated edges:

| Flag | Endpoint condition | Intersection edge | Child angle |
| --- | --- | --- | --- |
| `0x01` | y below 0 | (-256, 0) to (256, 0) | negative parent angle |
| `0x02` | y above 448 | (-256, 448) to (256, 448) | negative parent angle |
| `0x04` | x below -384 / 2 | (-384 / 2, -192) to (-384 / 2, 448 + 192) | normalize(-angle - pi) |
| `0x08` | x above 384 / 2 | (384 / 2, -192) to (384 / 2, 448 + 192) | normalize(-angle - pi) |

A corner can satisfy two edges and create two children. The code preserves the
independent tests rather than selecting one edge. The native comparisons and
original global divisions/additions remain intact.

## Parameter edits and completion

For each selected edge, flag `0x10` suppresses child creation. Otherwise the
existing segment-intersection helper writes directly into the parent's Type0
parameter position x/y. Its return is ignored. The source then clears that
parameter position z, reflects its angle, takes child speed from command
slot 4's `scalar_10`, clears radial offset and creates a kind-zero Line from
the same parameter object. Other parameter fields and the command vector
remain part of that real object; no temporary parameter copy is introduced.

Any selected edge sets the native integer completion value, including when
`0x10` suppressed creation. Completion clears active-command low bit `0x40`,
requests `parameters.field_4c` sound when nonnegative and returns integer one.
With no selected edge it returns zero and leaves the command active.
The opcode-6 interpreter in `LaserLineRunCommands.cpp` independently establishes
slot 4's speed, edge flags and the `0x40` active bit.

The endpoint z assignment retains its native float-zero store. Integer-zero
assignments to the two parameter float lanes produce the original immediate
word stores with the same maintained float types. The private first source
candidate matches the entire contribution without layout or ABI changes.

## Evidence and replay scope

The existing Line constructor independently binds vtable +0x6C. Existing exact
Bullet screen, angle, intersection, command-accessor, Controller creation and
sound units bind every call and constant. The complete 16-byte compiler sign
mask matches its existing independent binding. Complete instruction decoding
agrees with the attested Ghidra listing, every branch reaches a native head
and all PE HIGHLOW fields agree.

Only `src/LaserLineBoundaryReflection.cpp` is new. Its single canonical unit
passes a fresh pinned MSVC 19.44.35211 x86 C++20 build with `/Od /Ob0 /GS /Gy
/Zl /arch:SSE2 /fp:strict /sdl /EHsc`, complete canonical relocation replay and
the independent code/data proof. Jobs run serially at reduced priority;
existing providers retain their evidence.

Raw listings, first source, full proof and replay log are in
`.analysis/gpt61-line-command6/`. The canonical object and receipt are
`build/gpt61-line-command6/Command.obj` and its adjacent receipt file.
