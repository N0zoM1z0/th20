# Pause cursor physical copies

The native Pause update calls the separate 122-byte Cursor::exclude
(unsigned) contribution at 0x004E1AB0 and the 122-byte containment query
at 0x004E1C30. These two physical game intervals are distinct from their
previously accepted Title/Stone cursor counterparts. The first containment
call in the Pause exclusion method selects 0x004E1C30; the loop calls
0x0046A4D0. The local containment method calls the 104-byte SDK any_of
copy at 0x004E1B30 instead of 0x00469FC0. The remaining call targets agree
with their already verified typed contributions.

All three complete bodies now replay from the existing Cursor.cpp and
CursorSelection.cpp providers, using the same C++ symbols with separate
native destination bindings. The mapping names identify the Pause physical
copy; they do not introduce a second C++ implementation. The independent
Pause root and earlier origin reviews identify the actual intervals. Each
native game interval receives credit once (244 bytes); the SDK copy receives
no authored credit. This compares the original physical copies independently,
not the final linked binary's COMDAT partition.

Scoped replay: 27/27 units, two objects. Private comparison records:
.analysis/gptweb-final26/cursor-peers.json and cursor-replay.log.
