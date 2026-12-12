# Ending message dispatcher

`EndingMsgInf::execute_frame` at `0x0049F3D0` matches all 4,107 body bytes.
The complete 4,196-byte contribution includes the 18-entry command table at
`0x004A03DC` and the four-entry staff selector at `0x004A0424`. All 193
relocations agree. `EndingInf` is the outer TaskInfo owner; the 240-byte
`EndingMsgInf` it owns at +`0x18` is the interpreter receiver.

The four-byte command header contains an unsigned frame time, an opcode and
its payload byte count. The interpreter does not advance the cursor when an
input wait stalls. A file animation command publishes a pending filename and
wait flag before starting the Worker; the Worker reads the current ending
scene and clears the flag after publishing the file. The staff transition
replaces the resource and restarts the interpreter without advancing the old
cursor. Keep the original wait exits and the distinct Timer at +`0x04`
advanced by the outer message tick.

Opcode 3 queues separate plain and ruby text jobs; both capture a PMR string
copy and a resolved animation. Their completion bodies share one physical
native head. The two jobs and their shared completion match 140, 149 and 22
bytes respectively. The mutable `std::strchr` overload supplies the original
separator bridge. The existing out-of-line STL utility profile reproduces
the four distinct `std::function` constructors without adding another body
for a folded native capture or completion.

Only `src/EndingMessage.cpp` and its new owner header changed. The scoped
replay passed all 17 comparisons from one locked build. The dispatcher EH
matches 85 text and 68 metadata bytes; the callable constructors share 42
text and 44 metadata bytes. The writable 23-entry message path table and all
300 bytes of its filename bank and BGM strings match separately. The
attested traces, role bindings and verification logs are under
`.analysis/gpt62-ending-dispatch/`.

The message constructor at `0x0049ECD0` and scene initialization at
`0x004A0600` are the next open parts of this owner. The current dispatcher
proof does not provide a runnable Ending scene by itself.
