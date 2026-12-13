# Native Ending scene owner

The scene pointer at 0x005C49E8 belongs to EndingInf: the original
EndingInf initializer publishes its receiver there and the destructor
clears it. The title uses the same pointer to suppress drawing while the
ending owns the screen, and the graphics scene transition releases it.
The existing Ending VM also obtains its scene owner from this slot.

The maintained global is now an actual EndingInf pointer, defined by
the scene initialization provider. All five directly affected source
providers use the shared declaration. Title no longer casts the scene
pointer to a borrowed interface: EndingInf::finished reads bit three
of the real flags word at +0x20. Its original 23-byte function at
0x0052C730 matches, and the original update sets that bit on message
completion. The 85 relevant native units retain exactness, including
the complete Ending VM, title update and graphics scene transition.
