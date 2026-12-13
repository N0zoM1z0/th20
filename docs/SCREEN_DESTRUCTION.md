# Screen task destruction

The original 121-byte ScreenInf destructor at 0x004234A0 writes the derived
vtable, emits the shutdown diagnostic, unregisters the update and draw nodes
through the process FunctionChainController, then destroys its TaskInfo base.
The ordinary C++ override restores this missing behavior in the existing
Screen owner. Its complete 126-byte contribution includes the five original
compiler-generated INT3 alignment bytes. The 46-byte scalar deleting wrapper
at 0x00423620 is emitted by the compiler and optionally releases 0x44 bytes.

The original vtable and RTTI identify ScreenInf and its destructor slot.
The existing constructor binds the vtable and shared empty exception handler
at 0x00567600; the shutdown literal at 0x0056D7A8 and existing chain-removal
and TaskInfo destructor identities bind the remaining relocations. The
scalar deleting wrapper is compiler-origin, without authored byte credit.
The existing NativeScreenInf source spelling and borrowed allocation
interfaces remain separate work.

## Actual native owner and shutdown call

The original RTTI type descriptor at 0x005B4210 names the global class
ScreenInf, not a nested NativeScreenInf struct. The maintained global class
now has that spelling; the old name is a compatibility alias. The destructor,
constructor and ten-mode initializer belong to this class, and the shutdown
callback calls the real DiagnosticAllocator::release_object<TaskInfo> instead
of a borrowed release declaration. The actual emitted type descriptor name,
three virtual slot identities (including the MSVC weak deleting alias), and
the common zero-state constructor/destructor EH handler were checked against
the native target. The existing base-class RTTI spelling and screen allocation
constructor view remain separate unresolved issues.

The affected-only comparison covers 108 units in 25 sources, including the
41,967-byte Enemy opcode dispatcher, the Ending VM, the Title update and the
screen update/draw callbacks. The first command completed 106 comparisons
before its time limit; the two remaining constructor-provider destructor units
passed against that freshly rebuilt object.

## Native scalar allocation owner

The 67-byte allocation function at 0x00422D40 now comes directly from
the shared DiagnosticAllocator::allocate_object<ScreenInf> template.
The nonthrowing native class constructor allows MSVC to generate the
31-byte automatic class-initialization helper folded at 0x0040C080,
followed by the real ScreenInf constructor. Both helper and complete
factory comparison agree with the original. The 81-byte screen factory
calls the actual typed allocator. The former screen-specific allocator
and constructor receiver views are removed; the separate dialogue
allocation still uses its existing memory-clear boundary.
