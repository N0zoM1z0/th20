# Initial Front animation load

The 64-byte function at 0x004B5920 loads front.anm into renderer slot five.
On failure it writes the existing resource error diagnostic and returns one.
On success it sets the completion word at 0x005C4A18 and returns zero. The
original FrontInf initialization waits on that same word before loading
fronttr.anm. The complete function and all seven relocation fields match,
including the independently identified resource filename and original
renderer file-load member. The readiness word now has a maintained
zero-initialized definition.
