# Animation handle previous-file sprite operation

The native 69-byte routine at 0x0044BD70 is an AnimationHandle member:
it resolves the four-byte handle through the current animation pool,
does nothing for a null result, and otherwise obtains the animation's
previous-file owner (0x00437470, the distinct +0x18 file slot) before
forwarding the sprite script to AnimationFile::apply_sprite_forward
(0x0044BD50). This is not a rebind or a lookup that clears the handle.

The complete body and four relocations match the locked MSVC build.
All three Card result HUD calls now use the real AnimationHandle member
instead of the borrowed NativeCardGlyphView declaration. The existing
1,522-byte HUD routine, including its switch table, is replayed along
with the previous-file and rebind functions in the implementation unit.
The two other borrowed visibility declarations are unchanged.
