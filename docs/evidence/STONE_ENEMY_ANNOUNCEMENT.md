# Wonder Stone announcement drawing

The complete 1,164-byte StoneEnemyController member at 0x00512AA0 is
implemented in StoneEnemyAnnouncement.cpp. It runs while a stone is
active, its record list has a first entry, and the appearance timer is
below 200. The first pass selects the stone's color on six out of eight
frames and white on the others. Its horizontal position is the enemy's
current x coordinate clamped to [-112,112] and translated by 224; the
text begins at y=160, with the one-based attack level 16 pixels lower.

The three additional passes use additive blend, the interpolated alpha,
and scales 1+s, 1+0.66*s and 1+0.33*s. The original restores the ASCII
style after the final pass. The typed EnemyHandle reference getter
matches the shared 17-byte member at 0x004A0DA0; the intrusive list
front also matches its shared 19-byte contribution at 0x004859F0.
Neither receives duplicate coverage. All 93 relocations of the draw
member are replayed, with float constants verified against their native
data and the two English strings at 0x00574288 and 0x005742A0.
