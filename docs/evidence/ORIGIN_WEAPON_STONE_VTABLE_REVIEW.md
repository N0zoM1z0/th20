# Weapon stone virtual method origins

Seventeen original RTTI-backed tables, each with 30 slots, identify 83 previously pending game-authored bodies in the `StoneBaseInf` hierarchy. The PE complete-object locators and hierarchy records name the stone owners, and decoded writes of the vptr corroborate each table. The original weapon [option dispatcher](WEAPON_STONE_OPTION_DISPATCH_EXACT_RECONSTRUCTION.md) and [frame protocol](WEAPON_STONE_FRAME_EXACT.md) independently tie these slots to live game objects. The ledger names record a physical entry and slot, not an inferred original method spelling or a claim that every derived class implements it separately.

The reviewed methods include the common reset at `0x0052FB80`, which resets the timers at `+0x14`/`+0x24` and clears `+0x34`/`+0x35`; stone-dependent shot and option routines; and the update, timer, shot-script and phase queries used by the concrete blue, green, red and yellow owners. For example, the green secondary `+0x60` slots at `0x00531BB0` and `0x005321A0` return different interior addresses (`this+0x5C` and `this+0x8C`). The table bindings distinguish these from a generic pointer-add helper. Forty-three accepted entries serve multiple slots or tables but each has one physical boundary.

## Two complete switch contributions

`0x005301C0` and `0x00530370` each have a 384-byte code span and a 16-byte local jump table immediately after the return. Each switch subtracts one from the first argument and uses an unsigned compare against three before the indexed jump. The default path remains in the body. All four pointer fields and the indirect-jump operand have original HIGHLOW relocations. The first table starts at `0x00530340`; the second starts at `0x005304F0`. Code after those four pointers is not part of the method.

The PE decode tracks all instruction bytes and local control-flow edges. Traversal reaches exactly the attested Ghidra instructions. In eight bodies the file additionally retains 14 unreachable unconditional jumps immediately following unconditional jumps; their destinations are known in-body instruction starts, and none has an incoming table or fallthrough edge. They stay in their original physical spans. The reviewed union is 10,272 code-span bytes plus 32 jump-table bytes.

Six candidates stay pending: `0x0040E5E0`, `0x00412540`, `0x00414B60`, and `0x00477CE0` are shared with other class families; `0x0040FF90` has both timer-accessor and stone-script uses; `0x0052FBC0` is the empty three-argument body shared by the base shooting slots. Neither folded defaults nor another use of a generic field getter identify a unique source owner.

Private `.analysis/origin-boundary/stone-vtables/` retains the attested query, per-entry instruction and relocation audit, vptr bindings, and rejected aliases. Exact replay scope is zero; this is classification/boundary work, not source or exact acceptance.
