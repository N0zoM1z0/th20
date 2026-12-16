# Native Dialogue allocation and release

The original MsgInf allocation at 0x004AE930 now matches all 156 bytes
using the shared DiagnosticAllocator template. A public class declaration
preserves the existing 0x140-byte Dialogue layout and enables the native
compiler-generated automatic class initialization. The already-reviewed
out-of-line STL utility profile preserves the pointer forwarding call.
The emitted 31-byte clear helper and eight-byte forwarding helper match
their existing folded heads. The 52-byte cleanup/handler contribution at
0x00569850 and 44-byte metadata at 0x005AABC8 also match, including sized
delete on constructor failure. There is no custom operator new.

The release call now uses the shared release_object<Dialogue> template
and retains its entire 97-byte body and 16-byte SDK adapter. The class-tag
inference is supported by compiler output; the original source name is
still provisional. The 623-byte Front command candidate and all thirty
relocation roles remain unchanged except for the two allocator identities.
The original three-byte x87 initialization difference remains open.

The 135 relevant canonical units in eighteen providers passed, including
the complete Dialogue VM, its independently checked EH/data contributions,
and the Front, Pause, Ending and Player callers.
