# ECL include resources

The complete 516-byte EclFileLoader::include_resources at 0x004A5BE0
loads the ANIM include list, leaving non-ANIM blocks untouched. Each
name uses enemy animation slot index+2, reuses an existing file by
filename where possible, and otherwise loads renderer slot
25+player_index+2*index. The native error and skip diagnostics are
preserved. The cursor aligns to four bytes relative to the block
before processing the optional ECLI list through the virtual load
member.

The 145-byte filename search traverses the existing 42 renderer
slots with their actual PMR filenames and a by-value string_view.
The 46-byte controller setter publishes the checked array entry and
returns the file pointer. All three contributions match, including
every relocation. The complete string_view conversion and comparison
chain also matches its native bodies; shared library code receives
no duplicate authored credit.
