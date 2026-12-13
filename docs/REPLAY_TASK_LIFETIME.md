# ReplayInf native task lifetime

The actual replay task is the global class ReplayInf, with RTTI
`.?AVReplayInf@@`. Its prior source name, th20::ReplayRecord, is retained
as a compatibility alias; there is only one class and one implementation
of each member. The three vtable slots are the deleting destructor,
enable and disable. The vtable, complete-object locator, type descriptor,
class hierarchy, base array and derived base descriptor match all 113
bytes and 12 independent relocations.

The 327-byte constructor at 0x00507560 constructs the TaskInfo base, eight
intrusive recording queue heads and eight live playback slots. The
recorded-state array uses an explicit first nullptr initializer, and the
flag word's two bitfield initializations reproduce the 40-byte constructor
at 0x00507280. The real recording queue head is an IntrusiveLink, not a
derived wrapper that would emit a different array-constructor call.
The slot array's generated construction/destruction helpers match
38 and 72 bytes (77 compared including the compiler-owned destructor tail).

The 376-byte destructor at 0x005078B0 releases the header, walks all eight
recording queues, releases the summary and each referenced recording
state, removes its three callbacks and clears the current-task global
if it owns that slot. Its complete 381-byte contribution matches,
including its compiler-owned five-byte tail. The 103-byte referenced
state release uses the allocator's existing recursive-lock protocol.
Header and summary release are two typed instances of an already matched
97-byte physical body; the trivial destroy_at calls fold to the same
five-byte head. No new authored credit is assigned to those aliases.

The 135-byte allocator instance constructs the full 0x360-byte task.
The 74-byte load factory initializes mode 2, and the 95-byte scene
factory publishes the current replay task only after successful
initialization. Both preserve the target's failure cleanup. The stage
loading path now calls the typed factory instead of a placeholder view.

The constructor and allocator unwind handlers/funclets and complete
metadata (42+44 and 52+44 bytes respectively), shared destructor
handlers and metadata, and 49-byte scalar deleting wrapper match.
All these were checked in the same ordinary locked MSVC COFF object.
See .analysis/gptweb-replay-owner/owner-proof.log for the independent
extent checks. Existing replay, title, pause and game-loading providers
were rebuilt and compared with their original fixed relocation anchors
and the verified native owner decorations. No full cold replay was run.
