# Trophy resource initialization

The scene initializer at `0x0052E210` loads the trophy animation file into
slot 20, allocates 128 messages and parses `trophy.txt` using PMR strings and
a PMR input string stream. It removes carriage returns and form feeds,
ignores empty lines and comments, stops at a backslash, and uses an
at-sign record header to select the message ID. Each record contains a
title and two groups of three nonempty description lines. The message
layout is 0x704 bytes with a 256-byte title and six 256-byte descriptions.

`src/TrophyInitialize.cpp` implements this path with ordinary C++:

- The 1,308-byte scene initializer matches with all 61 relocations bound.
- The diagnostic allocator array instance at `0x0052D5C0` matches all 208
  bytes and 10 relocations, including element construction.
- The message constructor matches the existing 23-byte folded body at
  `0x00425CC0`; it earns no duplicate byte credit.
- The parser's unwind contributions (96 code bytes and 76 metadata bytes)
  and the allocator's unwind contributions (52 code bytes and 44 metadata
  bytes) match independently. The private proof is
  `.analysis/gptweb-trophy-start/bind.py`.

The natural encoder at `0x0052F100` writes each source byte, including the
terminating NUL, XORed with a rolling byte key. The key begins at 0x77,
the increment begins at 7, and the increment advances by 0x10. The
original has an initialized and incremented local counter that is never
read. This source intentionally omits that dead counter rather than
introducing compiler-shaping code. The encoder is source-present, not
exact; the 130-byte original is not counted toward exact progress.

These are scoped contribution matches, not a runtime test or a
whole-game build.
