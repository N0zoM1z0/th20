# Item drawing and pass callbacks

The complete 815-byte draw member at 0x004C38D0 selects native layer 12
for pass one, or layer 6 otherwise, and iterates the active intrusive
list. The item must be live, have its primary animation enabled, have
no remaining delay and be in the nonzero pass before submission.
Both animations receive the current item position. If the primary
animation's base y lies above -8, the secondary marker is placed at
y=8 and its alpha ramps to full opacity over 32 units. Otherwise the
primary animation is submitted. The draw-state word records the branch.
Both 46-byte callbacks gate on the actual GameController draw-suppression
bit, not the distinct update-suppression bit.

The typed Animation::base_position_y getter matches the folded
17-byte body at 0x004C4B70 already counted as a DamageRegion accessor.
All three authored bodies and the 52-byte iterator unwind code and
44-byte metadata match ordinary locked MSVC COFF, with independent
relocation targets. No duplicate getter credit is assigned.
