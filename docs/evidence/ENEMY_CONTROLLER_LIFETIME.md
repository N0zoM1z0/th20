# EnemyCtrlInf native task lifetime

The original global EnemyCtrlInf class is now the maintained owner;
the previous th20::EnemyController spelling remains a source alias.
Its 0x134-byte layout and existing 312-byte constructor remain unchanged.
The native derived RTTI and three-slot virtual table at 0x005703F8
match the complete ordinary COFF data contribution.

The 399-byte destructor at 0x004A3920 (404 compared bytes) first retires
the stage enemies and removes both registered callback nodes. It traverses
the process ECL cache by value, frees each resource buffer, destroys the
temporary filename value and clears the original list. It releases the
script loader and clears its pointer before releasing animation slots
25 through 32. The remaining loaded-name vector and TaskInfo base
are destroyed normally.

The 97-byte script-loader release template and its 28-byte virtual
destructor bridge match the original vtable slot 2. The 49-byte
controller deleting wrapper, 39-byte destructor EH handler and 36-byte
FuncInfo also match. The native allocation at 0x004A28C0 now has the
complete 73-byte contribution, including the compiler's 13-byte
preclear sequence, with the concrete global class. The original
allocator, context publication and stage factory bindings are retained.

The migration recompiles all 62 directly symbol-affected providers
(271 existing units), and the two additionally edited providers (five
units). Every retained comparison passes. The dispatcher independently
matches 43,464 body/table bytes, 237 read-only bytes and 178 EH bytes.
The 734-byte controller frame and 61-byte stage reset remain
source-present without exact credit for their dead native stores.
