# Native File buffer reader

`Pbg::File::read_buffer` at `0x00538AF0` is the nonvirtual 248-byte
buffer acquisition routine identified by the original `pack/File.cpp:162 void`
diagnostic at `0x00576798`. It requires read access and a file size no larger
than the caller's limit, allocates that size, saves the current position, and
uses the existing virtual seek/read slots. A zero-byte read releases the
buffer; a failed initial seek returns without freeing it, as in the target.
The final seek restores the saved position and ignores its return value.

The native vtable slots `+0x14`, `+0x10`, `+0x18` and `+8` identify size,
position, seek and read. The allocation/release and process owner are the
already matched DiagnosticAllocator operations; the seek origin is the
existing archive seek global at `0x005767D4`. The complete NUL-terminated
allocation label agrees with its native data. All 248 bytes and seven
relocations match with locked MSVC, without changing the virtual table.
