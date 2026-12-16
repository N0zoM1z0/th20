# Native window capture queue

The 208-byte queue_capture at 0x004E6530 scans four 40-byte commands.
Occupied slots are skipped; the first free slot receives all ten argument
words in their native order, then the scan exits. If all slots are occupied,
the function returns zero without modifying them.

A nested scope enclosing the command publication and loop exit reproduces
the original complete control flow, including the compiler's unreachable
loop back-edge. Two other ordinary scope forms independently emit the same
208 bytes. No explicit redundant jump, artificial local, or padding is
needed. The native body has no relocations. The 149-byte sprite-capture
caller retains its actual original call and argument order.
