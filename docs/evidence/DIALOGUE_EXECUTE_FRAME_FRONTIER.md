# Dialogue VM dispatch and deferred text ownership

The 9,433-byte routine at `0x004B0720` is `Dialogue::execute_frame`.
The [maintained `Dialogue::update`](../../src/FrontFrameSupport.cpp) calls it
with the original receiver and advances a different timer only when it
returns zero. This dispatcher reads the little-endian 16-bit timestamp,
unsigned opcode, and unsigned payload size from the four-byte script header.
An opcode above 36 uses the same advance block as default slots 3 and 30.
Opcode 11 can leave the command pending and jump directly to text placement;
opcode 36 advances the command and returns without placing text.

The complete contribution is 9,584 bytes: the body ends after the return
at `0x004B2BF8`, followed by `0F 1F 00` and 37 relocated pointers at
`0x004B2BFC`. `FrontInf::update` starts at `0x004B2C90`. The body has
2,104 instruction heads, 275 calls and 75 HIGHLOW sites; the table adds
37 HIGHLOW sites. The physical case order begins `0, 26, 15, 16, 28, 17,
18, 1`. The single unreachable jump at `0x004B1528` belongs to the body.

The text cases submit by-value 40-byte `std::function<void()>` objects to
`AsciiInf`'s queue at `0x00470180`, not directly to a `Worker`. Opcodes 15
and 16 capture `Dialogue*` and the resolved animation pointer; their tasks
read and decode the live script when invoked. Opcode 17 owns a PMR string
in each of its four distinct callables. The normal payload is 36 bytes;
the ruby payload is 44 bytes with horizontal position, spacing and the
resolved animation after the string. This is why the temporary in opcode
17 survives the shared decoder buffer being overwritten. Do not merge
first-line and second-line temporaries or the four clear-task sites.

Tracing each erased callable constructor through its vtable's invoke slot
identified these task and completion bodies:

| Opcode/path | Task operator | Completion operator |
| --- | --- | --- |
| 15 | `0x004AFFF0` | `0x004AFF10` |
| 16 | `0x004B00B0` | `0x004AFF30` |
| 17 first ruby / first text | `0x004B0170` / `0x004B0290` | `0x004AFF50` / `0x004AFF70` |
| 17 second ruby / second text | `0x004B0360` / `0x004B0480` | `0x004AFF90` / `0x004AFFB0` |
| 18, handles `58/5C/60/64` | `0x004B0550` / `0x004B05C0` / `0x004B0630` / `0x004AFCF0` | folded empty `0x0040E5E0` |
| 6, handles `58/5C/60/64` | `0x004AFD60` / `0x004AFDC0` / `0x004AFE20` / `0x004AFE80` | folded empty `0x0040E5E0` |

The ordinary opcode-17 text task queues the exact variadic renderer
`0x0044AC20`; only its second-line completion clears both line counters.
Ruby tasks also take recursive lock slot 9 around the handle position
write. Opcode 18 retires the box before submission and then delivers
immediate event 3 to the four text handles. Opcode 6 submits first,
cancels the four handles, then retires the box. Both use the same
69-space string at `0x00570738`. The box-width helper at `0x004B8DC0`
uses `RET 8`: it does not read the second argument, but the original caller
still computes and passes the style on both text paths.

Opcode 17 explains all eight unwind states. Funclets at `0x00569930`
through `0x0056997E` destroy either a PMR string or the string-owning
callable. The original funclets, five alignment bytes and registration
handler at `0x00569984` occupy 126 bytes. FuncInfo at `0x005AAB0C` plus the
unwind map at `0x005AAB30` occupy another 100 bytes. They have ten HIGHLOW
sites between them and must be compared separately from the VM body.

## Maintained source and strict comparisons

[`DialogueFrameTasks.hpp`](../../src/DialogueFrameTasks.hpp) and
[`DialogueFrameAccess.cpp`](../../src/DialogueFrameAccess.cpp) provide 27 exact
bodies (2,824 bytes): fourteen text operators, six nonempty completions,
and seven directly called helpers. The normal and live text operators
compute the selected color's offset from the `Dialogue` base; indexed access
through the array member alone emitted an extra byte and changed register
allocation. The replay-held query uses a conditional result, preserving the
native shared return slot. The two ruby operators share the same 52-byte EH
text extent at `0x005698F0` and 44-byte unwind map and FuncInfo at `0x005AABF4`.

The maintained [`execute_frame`](../../src/DialogueExecuteFrame.cpp) now retains
the original case-18 redundant switch terminator. After the four handle
events, the two native jumps at 0x004B1523 and 0x004B1528 both target
the switch exit at 0x004B297C. The second is unreachable; an ordinary
scoped C++ case with a trailing break reproduces the observed structure.
Its precise source spelling is inferred, and this is not additional
runtime behavior. No synthetic condition or byte padding is used.

The complete 9,433-byte body and 9,584-byte contribution now match all
387 relocations and ordinary bytes, including the original jump table
and alignment. The independently replayed 226-byte dispatcher EH
contribution, 96 shared ruby EH bytes, writable portrait scripts
`{66, 77}` at 0x005AFD00, and shared clear string also match. Re-reading
the selected portrait in states 7 and 8 and keeping the stage animation
references as indexed pairs preserve the original load order. The mutable
`std::strchr` overload goes through 0x004A1070 on both ruby separator searches.

Run `scripts/repo-python scripts/verify-dialogue-frame-owned-extents.py`
for both EH contributions and the two data objects. The locked MSVC build
and canonical comparisons are recorded under `.analysis/gpt62-dialogue-vm/`
in `canonical-primary.log` and `closure/`. The affected-only replay passed
337 existing units across 86 providers. The changed stage-row declaration
preserves all eight rows and 156 filename bindings (`stage-table-retained.log`).
`task-operators.tsv` and `completion-operators.log` trace the native erasure
and invocation paths used to bind relocation roles. `maintained-root-shape.log`
and `private-body-replay.log` show the difference at the case-18 exit.

## Opcode 21: StageClear

[`src/StageClear.cpp`](../../src/StageClear.cpp) matches the 115-byte factory
at `0x005115C0`, the 763-byte update at `0x00510B60` (788 bytes including
its six-entry table and alignment; 53 relocations), and the 1,006-byte
draw at `0x00510E80` (78 relocations). The factory releases the old object
through `release_scene_task_4217c0`, allocates a 152-byte `StageClearInf`,
and uses `release_object<TaskInfo>` if initialization fails. Initialization
loads `fronttr.anm` in slot 5 and registers update and draw at priorities
45 and 86.

Update falls through from state 1 into states 2 and 4, checks the live input
at age 120 and closes automatically at 300. Its bonus uses separate, mutating
PlayerRecord clamps: first levels in field order `84, 88, 90, 8C`, then phases
`74, 78, 80, 7C`. The signed bonus is rounded toward zero to a multiple of
ten before being passed to `Session::add_score`. State 6 retires at age 10
and calls `0x004BC570` only when the GameController is present.

Draw constructs a heading position at `0x00510EF3` before resetting the
text style. The subsequent heading render constructs its own position;
there is no intervening read of the first stack home. Draw reads the high
color byte directly, groups the three text-style writes in one scope, and
keeps separate branches for clearing and setting the panel subtree flag.
The final if/else accounts for the unreachable jump at `0x0051124A`.

The `noexcept` constructor gives the allocation thunk its native shape.
The constructor and destructor share the 29-byte handler at `0x00567600`
and 36-byte FuncInfo at `0x005A91B8`. The class's global namespace
preserves the native RTTI type name. Run
`scripts/repo-python scripts/verify-stage-clear-extents.py` for the EH,
vtable, owned RTTI, label bank, float literals and zero-filled scene slot.
The scalar deleting destructor matches without authored credit; existing
folds such as the enable method are not counted twice.

Only the StageClear and Dialogue providers were rebuilt. Canonical replay
passed all 40 affected units, including the 20 existing Dialogue units.
The maintained VM's opcode-21 factory relocation now names the real
owner; the unrelated case-18 exit is unchanged. Native traces, the scope
and negative extent controls are in
`.analysis/gpt62-dialogue-vm/stage-clear/`.
