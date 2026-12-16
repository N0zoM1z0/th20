# Animation sprite crop

The native 877-byte Animation::crop_sprite member at 0x00438F10 selects
the file-owned sprite using the current sprite index. It transforms the
requested pixel rectangle into four normalized texture coordinates,
updates the UV extent and requested dimensions, resets both matrices to
the native identity, and computes their independent scale factors.
It copies the first matrix into the live render matrix and updates
all four integer rectangle edges with the original truncation order.

The implementation uses the existing SpriteData layout and identity
matrix; there are no synthetic geometry buffers. All five relocation
fields bind to the previously established indexed sprite lookup,
identity matrix and 256.0 scale. The identity and scale bytes were also
checked against the locked target. The existing six crop calls in StoneMenuInf::update
retain their previously bound target. The complete StoneMenuUpdate.cpp
provider and the new crop provider pass scoped replay (3/3 units).
