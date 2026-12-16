# Japanese text cache and asynchronous atlas submission

The original AsciiInf JPrintf body at 0x0046C210 (1,823 bytes) and its
334-byte deferred job callback at 0x0046B390 now replay exactly from
`src/TextJobCache.cpp`. The 30-byte formatting wrapper at 0x0046A550
uses the native narrow CP932 formatter with a 256-byte destination.

The cache compares the stored PMR text and font while holding lock 18.
It reuses an expired job, or makes another job sharing the original
atlas rectangle and completion byte. A new entry measures its text,
reserves an atlas rectangle, initializes its animation, and queues the
captured job. The deferred callback retires cancelled jobs before
returning; otherwise the texture uploader receives the actual completion
flag and the empty notification callable. That empty callback is
independently established by the original erased-callable chain, not a
substitute for texture upload.

Two C++ details were decisive. The glyph measurement function returns
the genuine two-word extent in EDX:EAX; assigning that aggregate directly
restores the original protected and ordinary stack homes. The old
uint64_t-plus-reinterpretation local inflated the frame by 16 bytes.
The 274-byte measurement function itself stays exact with the typed
return. Separating the cancellation early return from the submission
path also restores the callback's original cleanup and branch.

The cache's 56 and callback's 15 relocation fields, all three
null-terminated source/CP932 literals, and their complete EH handlers,
FuncInfo, unwind tables and five cleanup funclets were compared.
The earlier atlas rectangle contribution at 0x00470B80 (709 bytes)
also replays with the separately verified 64-byte identity matrix at
0x0056F308, using its constant value rather than dynamic initialization.

The concrete job capture's 50-byte constructor and the 102-, 90- and
66-byte outer std::function construction, placement reset and storage
constructor are separate canonical support units, with no additional
game-authored credit. The existing compiler's constexpr forwarding
inlining is disabled for the concrete outer capture, following the
already established Card callable control. The nested empty-lambda
std::function constructor still emits 93 rather than 102 bytes; the
named-notification experiment restores the forwarding call but changes
the callback's stack homes, so the exact game callback retains the
ordinary lambda.

The bounded cold replay passed 45/45 atlas-related units and 17/17
cache-related units (six and five cold objects, respectively).
Private reports and failed variants are in `.analysis/gptweb-text-cache/`.
Whole-game linkage, runtime, and independent Factory acceptance remain
unverified.
