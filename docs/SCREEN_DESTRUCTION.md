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
