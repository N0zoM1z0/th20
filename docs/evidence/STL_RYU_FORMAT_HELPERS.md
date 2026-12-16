# Native Ryu arithmetic helpers from the Player initializer

The existing PlayerInf resource initializer uses the real C++20 std::format_to
and formatted_size functions. Its locked MSVC object also emits the Ryu
conversion helpers from the pinned xcharconv_ryu.h header. These are library
code, not game-authored progress.

The native 1,134-byte __mulShiftAll at 0x004FE2C0 calculates the three scaled
decimal bounds from the 128-bit product and its adjacent intervals. The
587-byte __mulShift_mod1e9 at 0x0046FCE0 calculates a decimal digit block.
Both complete bodies now have canonical units. Their independently compared
callee bodies include the 271-byte two-limb multiplication, the 68-byte
128-bit shift, high-product and constant-division helpers. The native CRT
shift targets are already independently identified in the integer ABI review.
The same object supplies the decimal-length, power-of-five, binary64 bit-copy
and small-integer helpers. All 16 units use the existing production object,
without reproducing or modifying the SDK source, adding a competing template
owner, or counting library bytes as authored progress.

The bounded discovery is retained under .analysis/gptweb-format-ryu/.
Only the PlayerInitialize translation unit needs cold replay.

## Binary32 and binary64 decimal interval engines

The same actual Player format provider now matches the complete 1,499-byte
`std::__f2d` and 2,211-byte `std::__d2d` bodies. Their powers-of-five
multiplication and integer divisibility dependencies are separately compared.
The installed libcpmt archive contains the full readonly contributions
whose unique original placements establish the inverse/direct powers-of-five
tables at 0x00579F40 and 0x0057B180. The exact readonly digit-pair table
and previously established CRT integer helpers bind the digit append routines.

The bottom-up comparison in .analysis/gptweb-ryu-major2/prove.py compares
complete candidate bodies against the native boundary inventory, using only
already established callee/data bindings or unique independently located
readonly payloads. It retains 21 additional physical SDK contributions
(5,069 bytes), including the two large interval engines and three digit
append routines. Existing folded addresses do not receive duplicate credit.
The precision-output parents still have unresolved support calls and remain
outside this batch. All new units are library origin, not authored game code.
