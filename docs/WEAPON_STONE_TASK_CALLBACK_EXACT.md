# WeaponStone task callback

`weapon_stone_update_callback` at 0x00534070 now matches its complete
13-byte native body through 0x0053407C. It accepts the scheduler's `void*`
userdata, converts it to WeaponStoneInfo, calls the independently exact
`update_main` at 0x00532B20 and preserves the returned integer. The cdecl
caller owns argument cleanup. All six instructions and the single REL32
field are compared; the three following CC bytes align the next function.

The identity comes from the actual registration owner at 0x00532FB0. Its
instruction at 0x00533039 publishes this callback to `register_update` at
0x004122C0 with priority 0x1B and `this` as userdata, then stores the returned
node at owner +8. This establishes the bridge independently of its matching
machine code. Ghidra reports no direct callers because the scheduler invokes
the stored callback indirectly. Its decompiler's parameterless `void`
prototype is superseded by the actual stack-to-ECX transfer and registration
protocol.

The 237-byte initialization owner remains outside source and exact acceptance.
It binds/publishes Context, loads `aura.anm`, handles failure, registers update
and draw nodes, configures kinds 1 then 0, and clears two Timers. Continue from
its actual helper bodies and draw callback before implementing that whole
owner. This checkpoint adds only the complete update bridge.

The maintained source is `src/WeaponStoneTaskCallback.cpp`; the canonical unit
is `weapon_stone_update_callback`. Object and receipt are under
`build/gpt61-weapon-stone-task/`. Attested `native.asm`, `callback-xrefs.txt`,
private decompilation, Ghidra logs, `canonical-proof.log`, `replay.log` and
`products-check.log` are retained under `.analysis/gpt61-weapon-stone-task/`.

Validation uses a fresh locked MSVC x86 build and complete canonical replay
of this one new provider. No shared header changed. The target and 1,368 old
canonical files retain their hashes; six unchanged frontier closures reuse
valid receipts. Claims remains header-only. No whole-graph replay ran.
