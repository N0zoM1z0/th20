# Shared task activation and Bullet enable

`BulletController::enable()` now has a real source definition matching all
53 bytes at `0x004216A0`. The existing `TaskInfo::enable_callbacks()` matches
the same physical head. `src/TaskCallbackActivation.cpp` defines both members
from one file-local activation body: enable each nonnull update/draw node.
The shared canonical unit remains `task_enable_callbacks`, with TaskInfo as
its semantic owner. It moves providers without adding duplicate authored credit.

`TaskInfo::enable()` keeps its distinct 20-byte forwarding body at
`0x00421680`. TaskInfo's function-pointer slots contain that wrapper; Bullet's
slots point directly at the shared activation body. Both source roles compare
all 53 bytes and the two independently bound calls to the existing 26-byte
`FunctionChainNode::enable`. Their complete COFF code and relocations are
identical. The source uses the existing profile: locked MSVC 19.44.35211 x86
C++20 `/Od /Ob0 /GS- /Gy /Zl /arch:SSE2 /fp:precise /Gd`.

Only the shared helper leaves TaskInfo.cpp. Whole-provider comparison confirms
that its 53 bytes move unchanged and its one virtual-wrapper call changes
from an internal to an external reference to the same symbol. Every other
runtime byte and relocation role is retained. No public header changes.

## Deleting entry and real COFF fallback

TaskInfo's compiler-generated deleting entry at `0x0041FE50` also matches all
46 bytes. It always destroys the receiver, tests flags bit 0, conditionally
calls sized delete with 16 and returns the receiver. Both calls are bound
independently, and a complete body search locates the function before its
address is used in any table comparison. This adds one compiler unit and no
authored credit.

The emitted `_E` deleting symbols are weak externals. Their actual COFF
auxiliary records select no-library fallback kind 1 and name the corresponding
`_G` scalar deleting definitions. The proof follows each recorded fallback and compares the complete 46/49-byte
bodies in both TaskInfo/Bullet constructor and destructor providers.

All three function-pointer slots of native TaskInfo at `0x0056D4C0` and Bullet
at `0x0056FC5C` compare, including their original three PE HIGHLOW entries.
The same proof covers all four emitted tables in the two owners' constructor
and destructor providers. These checks cover the function-pointer slots;
complete linked RTTI and global COMDAT selection remain open.

## Scoped validation

Six complete units pass from two fresh providers: TaskInfo.cpp and the new
activation source. The new compiler entry compares 46 bytes; the existing
shared 53-byte head is counted once. The target and 1,350 unaffected canonical
files retain their hashes. Eight nonexact frontier source/include closures
and receipts remain valid, so their previous full comparisons are reused.
No whole-graph or frontier cold replay is needed. Claims remains header-only.

Evidence is in `.analysis/gpt61-bullet-enable/`: `native.asm`, `deleting.asm`,
`private-proof.log`, `canonical-proof.log`, `replay.log`, `products-check.log`
and `runtime-differences.json`. `prove.py --canonical` reproduces both full
activation roles, the deleting entry, actual weak fallbacks and all function
slots. Original source/object/receipt copies retain the provider-migration
baseline. Canonical products are `build/gpt61-bullet-enable/Activation.obj`
and `build/core142-canonical/TaskInfo.obj`, with their fresh receipts.
