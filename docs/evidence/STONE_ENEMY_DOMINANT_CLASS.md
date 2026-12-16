# Dominant stone class

The 261-byte controller query at 0x00513F70 returns the leading active
stone record's class when the controller flag and list entry are present.
Otherwise it selects the first largest of the four clamped PlayerRecord
values at offsets 0x64, 0x68, 0x6C and 0x70. The native selection starts
with maximum -1 and class zero, repeats the mutating getter on each
winning branch, and explicitly publishes that branch's class.
The final branch only needs to publish class three.

The entire function and its independently bound calls match the ordinary
MSVC precise floating-point profile. The existing stone menu uses this
query to select the gauge and spark colors.
