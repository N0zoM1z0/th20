# Blue second-variant stone lifetime and phase

The native StoneBlueReimu2Inf and StoneBlueMarisa2Inf are distinct
global classes with identical 0x40-byte layouts. Both 53-byte constructors,
135-byte value-initializing allocators and 21-byte factories match their
native bodies. Their two 189-byte phase starts spawn different character
animation scripts (pl00:25 and pl01:24) from y=448.

The shared 140-byte main-shot selection uses the active phase to select
the additional shot group. Reset, passive initialization, phase exit
and cancellation match their native physical heads. Both copies of the
493-byte update match the original shared body, retaining the previous
coverage once. The shared focus shooting and option offset source is
used by the green classes as well. The two option offset switches
remain nonexact, as documented in STONE_GREEN_SECOND_LIFETIME.md.

Both derived RTTI regions, all 30 vtable slots, the 49-byte allocation
unwind and 44-byte metadata, and the complete diagnostic label arrays
were independently compared. The base descriptor still references the
maintained Weapon name; the native StoneBaseInf identity remains open.
The evidence binder is .analysis/gptweb-blue-stones/bind-second.py.
