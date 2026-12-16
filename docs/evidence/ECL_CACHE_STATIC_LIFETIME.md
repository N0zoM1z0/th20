# Native ECL file-cache static lifetime

The process cache at 0x005C49F4 now has its actual definition as
std::pmr::list<EclCachedFile>. Its original 12-byte object is initialized
by the CRT slot at 0x0056C3E8 and retired through the callback registered
by that initializer. The existing file-loader consumers share this
same global and its existing declaration.

Five complete contributions match: the 45-byte constructor at 0x004A2DB0,
20-byte destructor at 0x004A3800, 77-byte Tidy at 0x004A9A40, 40-byte
static initializer at 0x0040A990, and 16-byte exit callback at 0x0056B3D0.
All original call roles bind to the independently reviewed ECL cache
compressed-pair, sentinel allocation, node retirement and compiler
preclear graph. The underlying node-release functions are not admitted
again: the private object confirms their original contributions,
including their compiler alignment, but this checkpoint does not claim
new exact credit for their EH metadata.

The destructor and Tidy were previously origin-pending. They now have
library origin; the other three entries retain their previous origin
classification and gain canonical source coverage. No authored game
credit is added, and no existing consumer header or source changes.
Private evidence: .analysis/gptweb-origin-99-next/ecl/verified.json.
