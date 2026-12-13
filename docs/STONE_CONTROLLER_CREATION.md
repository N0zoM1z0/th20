# Stone controller creation

The 26-byte original creation function at 0x00514240 allocates the stone
controller through the game diagnostic allocator and publishes it to the
existing singleton slot at 0x005C6118. The complete wrapper matches with
four relocations; its diagnostic string at 0x005741F0 establishes the
allocation site at 0x005117E0 independently.

The controller now has a first-declaration defaulted constructor and a
default member initializer for byte_b0, rather than a user-provided empty
constructor. This preserves the original 90-byte constructor and lets the
shared scalar allocation template value-initialize the complete controller,
including the initial zeroing. The constructor is emitted by its actual
allocation provider. The generated 141-byte allocation uses a memset for
the initial zeroing, whereas the original 135-byte allocation calls the
compiler's __autoclassinit2 helper. The factory is source-present, not exact.
No pointer member or other speculative storage is introduced to force the
compiler helper. The existing controller singleton receives its original
zero-initialized storage.
