# Archive catalog lifetime and cursor operations

The original archive array factory at 0x00539B90 uses a nonthrowing
16-byte entry constructor. Marking the existing constructor noexcept
recovers the complete 235-byte allocation contribution: the old 249-byte
candidate added an unnecessary exception-cleanup state for array
construction. The constructor itself matches the already counted folded
53-byte four-word initializer at 0x0040DE30. Its exception guarantee follows
from the four scalar zero initializers; it does not change failure behavior
of the allocation or lock acquisition.

The 108-byte array release, 97-byte file release, 95-byte entry destructor,
62-byte archive owner destructor, and 37/103-byte word/name cursor methods
all match. The owner destructor now calls its existing close member. The
entry destructor preserves the original redundant null check and frees the
owned name. The cursor methods preserve the original aligned filename
advance and subsequent word read. Their identities are established by the
existing catalog parse, load and close call graphs.

The 163-byte vector deleting destructor and 28-byte std::destroy_at<File>
are separately matched compiler/library support, not authored credit.
The allocation's shared 52-byte lock cleanup text at 0x00568280 and
44-byte unwind map at 0x005A9FA8 agree, as do the shared zero-state
destructor handlers. The three destructor contributions include five
original compiler alignment bytes each. No handwritten alignment or
duplicate constructor is added.
