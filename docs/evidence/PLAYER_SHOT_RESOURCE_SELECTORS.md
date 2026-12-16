# Original SHT selector evidence

The supplied `../game_exe/th20.dat` contains two SHT members. Its 150,943,726
bytes match SHA-256
`9db8d7c43fbacec95614163d4c3e1d254e82169f8550177ee849831130590494`.
Read-only extraction follows the maintained ArchiveCrypt, ArchiveOwner and
ArchiveLzss protocol, using the locked executable's member-parameter table.
The catalog has 285 entries. The decoder must preserve native zero-bit extension
after compressed input: requiring a complete physical terminator rejects the
valid catalog whose trailing zero bits were not stored.

| Member | Decoded bytes | Groups | Records | Highest initialize/update/unknown/hit selector |
| --- | ---: | ---: | ---: | --- |
| pl00.sht | 57,012 | 160 | 452 | 7 / 3 / 0 / 1 |
| pl01.sht | 51,252 | 160 | 404 | 12 / 6 / 0 / 6 |

The decoded SHA-256 values are
`15cd29b656f86b9e654e16902ff65e52d5ac31927504aaaf93adf2477e4a84bc` for pl00.sht
and `22b3dc4e8c6ada6859f0212d84bae22b2ee2acccf075c86a97376c228ca0b015`
for pl01.sht. The entry-offset table begins at +0x5D4 and contains 160
four-byte words; the first record data is at +0x854. Each
physical group consists of 0x78-byte records followed by a four-byte all-ones
sentinel. The signed interval termination agrees with the maintained native
record consumer; all physical group boundaries and nonnegative record intervals
were checked.

All 856 records have zero in the unknown callback selector at record +0x50.
This supports the observed zero branch in these assets but cannot identify
the zero-only table's address. Observed selector maxima are lower bounds on
required tables, not proofs of complete array extents or of any adjacent
zero word's ownership. The [initializer's two data bindings](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
therefore remain open.

All 43 pl00 records with initialize selector 2 contain float
`0.05235987901687622` at +0x24, approximately three degrees in radians.
The independently reviewed initializer at `0x00500C50` multiplies its sine
by this lane, corroborating an angular amplitude rather than an integer word.

Evidence and the bounded diagnostic reader are under
`.analysis/gpt61-sht-selectors/`: `read.py`, `read.log`, `members.json`,
`selectors.py`, `selectors.log` and `selectors.json`. Extracted proprietary
members stay ignored there. No native input or acceptance ledger changed;
canonical replay scope is zero.
