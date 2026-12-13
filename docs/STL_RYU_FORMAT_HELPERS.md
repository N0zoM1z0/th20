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
