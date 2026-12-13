# Native AnimationHandle visibility operations

The original 50-byte flag-zero set and clear entries at 0x0044FA30 and
0x00450120 now belong to the actual AnimationHandle class. Each resolves
the handle through the current pool, returns on a null result and calls
the corresponding recursive Animation member. Both bodies retain all
three original relocation destinations. The native register receiver is
also consistent with the member call ABI.

The Enemy animation links now call the member on their actual handle
subobject, and the Card digit and Front HUD paths no longer cast to a
temporary glyph view. Pause and Stone phase code likewise call the
same two shared members rather than a borrowed fastcall function.
The 41,967-byte Enemy dispatcher, 6,073-byte Front frame and all other
84 directly edited-provider units retain exactness. The dispatcher-owned
data and unwind contributions were compared separately. The original
source spellings of the member functions remain descriptive.
