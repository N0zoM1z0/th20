# PlayerInf native task lifetime

The native global PlayerInf class now owns the complete player task.
The compatibility alias th20::Player preserves existing source callers.
The migrated 794-byte constructor (799 compared bytes), its native
three-slot vtable and 113 bytes of derived RTTI match without duplicate
coverage. PlayerInf's existing initialization and gameplay members use
the native global owner decoration.

The destructor at 0x004F5320 matches all 449 code bytes (454 compared).
It removes the update/draw nodes, resets the shot controller, and
depending on the session flag and entity state either retires live
animations or releases the two animation-file slots. It releases the
shot-data storage where required and clears the carried shot-data
pointer. The PlayerFeedback destructor at 0x004F52D0 retires its animation
handle (65 code bytes, 70 compared). Both destructors share the native
29-byte exception handler and 36-byte FuncInfo with the constructor.

The 44-byte enable member enables the two nodes and rebuilds the option
animations. The 73-byte allocator and 104-byte scene factory match the
native allocation, initialization, failure cleanup and hit-controller
creation. The 49-byte scalar deleting wrapper and RTTI/vtable data have
independent complete comparisons. The resource initializer's 55-byte
unwind and 44-byte metadata were rechecked for the migrated owner.

The directly affected canonical scope comprises 101 symbol-consuming
providers plus PlayerStorage, with 319 existing match units. All were
rebuilt and compared with their previous target addresses and relocation
anchors. The new five authored bodies are tracked separately; the
constructor was already counted. No entire-project cold replay was run.
