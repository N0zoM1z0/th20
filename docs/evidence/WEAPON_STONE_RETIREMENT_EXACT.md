# WeaponStone transition retirement

`WeaponStoneInfo::retire_for_transition` at `0x00532F40` matches its complete
103-byte contribution, 33 instruction heads and six independently bound
relocations. It retires file 23's animations, clears the phase, retires and
resets handle `+0x20`, releases the RenderMesh, clears its owning pointer,
invokes the virtual disable slot and returns zero.

The shared file-index entry at `0x004863F0` matches all 55 bytes, 21 heads
and two relocations. The existing `NativeFileClearPoolView` owns this
nonvirtual teardown interface alongside file-slot release and file detachment.
It indexes the existing 42-pointer array at owner `+0x06000730` and forwards
the file and byte flag to the complete 691-byte detach implementation. That
implementation retires matching animations and can preserve flag-1 entries;
the wrapper does not clear the file slot or destroy its file object. The thin
wrapper's origin remains pending, so only WeaponStone adds authored coverage.

The independent proof first verifies the complete 22-byte array accessor and
55-byte wrapper, then admits WeaponStone's call relocation. The complete
97-byte RenderMesh allocator fold agrees with the existing phase-effect
consumer. Native handle retirement and word assignment retain their previously
bound entries. Game destruction independently identifies the WeaponStone
method. Full native listings reconcile every instruction and branch.

Adding the interface to the existing file-teardown header selects five existing
units in five providers. With the two new providers, the replay scope is seven
units in seven providers; all seven fresh canonical comparisons pass after
serial low-priority builds. All five affected existing objects retain their
complete COFF contents except timestamps, including their EH contributions
and relocations. Full new-source and Front proofs pass. The target and 1,262
unaffected canonical objects/receipts retain their hashes. Evidence is retained in
`.analysis/gpt61-game-dependent-retirement/`, including `accept_weapon.py`,
`weapon-replay.log`, captured include selections and protected hashes.
Canonical objects are `build/gpt61-game-dependent-retirement/File.obj` and
`Weapon.obj`, each with its adjacent receipt.
