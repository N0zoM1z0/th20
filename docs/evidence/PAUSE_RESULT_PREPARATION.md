# Pause result preparation

The 512-byte result preparation member at 0x004E6250 selects the
spell-practice, stage-practice or ordinary ranking path. The spell
practice branch completes without entering a name. Stage practice
updates the best score for the current difficulty and stage (190-byte
ProgressProfile member at 0x0050F2F0). The ordinary result inserts a score
and temporarily maps the completed stage 7 to 9 when the result flag
is set, restoring it afterwards. The two setters at 0x004E6A40 and
0x004E6A70 write the unclamped stage value, rather than using the
separate regular stage setter.

A qualifying score initializes the replay and name cursors, copies
the saved name, positions the character cursor and trims trailing
spaces from the eight-character name length. A nonqualifying result
sets the completion flag instead. The separate 29-byte music resume
command queues opcode 7 with the native string "UnPause".

All five complete contributions match the locked MSVC build with
their independently bound relocations.
