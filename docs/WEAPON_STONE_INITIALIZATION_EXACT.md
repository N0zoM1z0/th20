# WeaponStone initialization and resource setup

`WeaponStoneInfo::initialize` at 0x00532FB0 matches the complete 237-byte
native method through 0x0053309C. Its Context selector and publication setter,
draw callback chain and AnimationFile loading wrapper also have complete
canonical units. Together these six contributions compare 365 bytes. Only
the 237-byte initializer and 48-byte Context selector receive authored credit;
the four simple support bodies retain pending origins.

## Actual initialization order

The initializer logs `initialize WeaponStoneInf`, saves the incoming view
index and resolves its Session Context. It publishes itself at Context +0x2C,
then selects that view on the process AnimationPool owner. A real Context
reference groups this setup before resource loading.

It calls the separate 29-byte `load_file` wrapper at 0x0044EE50 with index
0x17 and `aura.anm`. That wrapper forwards to the independently exact
`find_or_load_file_44eb30` at 0x0044EB30. Replacing this layer with a direct
find/load call would omit a real native boundary.

The returned pointer is assigned to `animation_file` before its null test.
On failure, the initializer reports the existing resource-error string at
0x0056F610 and returns -1. Context publication has already happened; the
native failure path does not undo it. Callback registration, weapon
configuration and Timer resets occur only after successful loading.

Success registers update and draw through the direct, enabled registration
APIs, at priorities 0x1B and 0x37 respectively, with this owner as userdata.
The returned nodes go to TaskInfo +8 and +0xC. It then calls
`configure_from_record(1)` followed by `configure_from_record(0)`, clears
Timers +0x10 and +0x64, and returns zero.

The update bridge at 0x00534070 was already exact. The 13-byte draw bridge at
0x0049DEA0 transfers userdata into ECX and calls the 16-byte body at
0x00478BF0. That body really returns the scheduler continuation value 1;
there is no hidden drawing work in its complete extent. The maintained
WeaponStone draw role models this observed protocol. Its original class
spelling and the origin of these folded, trivial bodies remain unresolved.

## Boundaries and compiler evidence

| Unit | Native address | Complete bytes | Relocations |
| --- | --- | ---: | ---: |
| Initialization | 0x00532FB0 | 237 | 20 |
| Context selection | 0x005345D0 | 48 | 2 |
| Context publication | 0x005347B0 | 22 | 0 |
| Draw bridge | 0x0049DEA0 | 13 | 1 |
| Draw continuation | 0x00478BF0 | 16 | 0 |
| AnimationFile load forwarding | 0x0044EE50 | 29 | 1 |

The initializer preserves its 0xC stack frame, loaded-file local and captured
Context reference. An initial private source opened the Context block after
`select_context`; MSVC emitted an extra NOP at that block entry, producing
238 bytes. Bounding the whole diagnostic/Context/view setup in the reference's
scope leaves only the native NOP after view selection and matches all
237 bytes. The failed source and original object/receipt are retained.

All complete instruction heads agree with the attested Ghidra listings;
control flow stays within each contribution and reaches its native returns.
Every DIR32 relocation is checked against PE HIGHLOW coverage. The constant
return body and publication setter are independently unique whole-code
matches. Ordered whole-body proofs establish the remaining new helper roles
before binding the initializer. Existing canonical Session, resource-loader,
diagnostic, scheduler, configuration and Timer roles supply the other
bindings. Diagnostic literals are independently located in `.rdata`.

## Source and validation

The maintained sources are `src/WeaponStoneInitialize.cpp` and
`src/AnimationFileLoadForward.cpp`. Three headers add five nonvirtual method
declarations; no field, virtual slot or existing signature changes. Canonical
objects and receipts are under `build/gpt61-weapon-stone-initialize/`.

Captured include closures select 748 old units in 194 providers. Those and
six new units pass complete canonical replay from 196 fresh providers.
All old runtime contributions and relocation roles are preserved. The target
and 982 unaffected canonical files retain their hashes. Five affected
frontier providers are rebuilt and compared in full; unchanged Draw reuses
its valid receipt. These checks do not require whole-graph replay.

Evidence under `.analysis/gpt61-weapon-stone-initialize/` includes
`helpers.asm`, `draw-and-resource.asm`, Ghidra logs, `scoped-proof.log`,
`canonical-proof.log`, `replay.log`, `products-check.log` and
`frontier-recheck.log`. The initializer's attested listing remains in
`.analysis/gpt61-weapon-stone-task/native.asm`. `baseline-inputs/` preserves
the three public headers before declaration changes; `inputs/` keeps the
private include context. The first private compile exposed mixed private and
public include paths; closing the quoted-include context fixed that probe
setup without changing maintained code or compiler flags.

[Creation and resource-owning destruction](WEAPON_STONE_CREATION_LIFETIME_EXACT.md)
now have their own complete units, including the actual initialization-failure
cleanup. Claims remains header-only; the simple support functions above
receive no authored credit.
