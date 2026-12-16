# Native diagnostic log lifetime

The native object at 0x005C0678 has a 28-byte PMR string and a signed error
byte at +0x1C. The original CRT initializer at 0x00401210 preclears 32
bytes and invokes the 37-byte constructor at 0x00452DD0. That constructor
default-constructs the string, calls clear and then stores zero in the
error byte. The original atexit registration selects 0x0056B3C0, whose
16-byte body calls the 20-byte ordinary destructor at 0x00452F00.

The maintained object now has a real definition and explicit constructor.
Its constructor matches every byte and both independently established
string-call relocations. The implicit destructor and compiler atexit
callback likewise match their complete bodies. The constructor is game
authored because it explicitly clears the already constructed string and
initializes the game error state. The destructor and exit callback are
compiler support, with no authored exact credit.

The native initializer includes the compiler's preclear call, whereas the
natural explicit constructor emits a 28-byte startup contribution rather
than the original 40-byte contribution. The process object still receives
C++ static zero initialization. No artificial clear helper or compiler-
shaping declaration is introduced to force the original startup spelling.
That initializer remains origin-reviewed but not canonical exact.

The three new units and all direct/transitive DiagnosticLog.hpp consumers
were replayed, 221/221 units in 35 objects. Private evidence is in
.analysis/gptweb-origin-99-next/log/{verified.json,replay1.log,replay2.log,
replay3.log,replay4.log}. No whole-image link or runtime claim.
