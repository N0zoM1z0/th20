# Title replay array end identity

The Title destructor's native call at 0x0051DF45 reaches 0x0052C190.
This 19-byte contribution returns the end of its actual
`std::array<ReplayInf*,100>` member: 100 four-byte pointers, or +0x190.
The complete SDK `_Unchecked_end` emitted by TitleLifetime.cpp matches
the physical interval, with no relocations. The other array operations
and the range-for loop in the maintained destructor already use the
actual type. The previous authored origin assigned from the game caller
and +0x190 displacement was incorrect. The original full destructor
still matches; the new support unit is library origin. No game exact
credit is added or removed.
