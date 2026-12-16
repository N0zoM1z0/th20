# Card task destruction

The 180-byte destructor at 0x00486D20 retires the three spell-information
animation handles, emits the native shutdown diagnostic and unregisters
the two callbacks before base destruction. Its complete 185-byte COFF
contribution, 49-byte deleting wrapper and common 29-byte EH handler
with 36-byte metadata match independently. The concrete native CardInf
type identity remains a separate migration.
