# Stone attack state and counters

The attack initializer uses a dedicated clamped selection counter at
0x00513D80, five cumulative stone counters at 0x00513A90 through
0x00513C10, and a charge-limit increment at 0x00513C70. The five
cumulative counters clamp to 999999; the limit clamps to 5000.
The 19-byte members at 0x00513D40 and 0x00513D60 return the existing
Enemy pattern and counter subobjects. The 30-byte set_stone_count
member forwards to the already established pattern count setter.
All ten complete contributions match with independent relocations.
The declarations are nonvirtual and do not alter object layout.
