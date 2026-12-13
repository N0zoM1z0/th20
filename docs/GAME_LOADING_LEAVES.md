# Game loading delay and flag assignment

The 36-byte routine at 0x004BD730 returns one if the already matched
native_new_game_state routine returns zero, and zero otherwise. The
existing GameController::load checks this result before its 60 ms delay.
The 48-byte member at 0x004BD9B0 assigns bit 23 of the original flag word,
preserving the remaining bits. A typed bitfield view of the existing
four-byte word reproduces the original operand staging; the two ordinary
mask/OR controls emitted the same length but different register order.

Both functions are now maintained in the loading provider. The overlay
does not change the flag word size or the GameController member offsets.
The complete loading body and its owned switch table are rechecked.
