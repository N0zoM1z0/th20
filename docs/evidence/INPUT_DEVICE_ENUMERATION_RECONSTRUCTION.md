# DirectInput enumeration and XInput device classification

The original DirectInput discovery callbacks now have natural C++ definitions
using the pinned Windows SDK interfaces. Device enumeration excludes XInput
products, takes the first available DirectInput pad slot, and sets the axis
range through a real DIPROPRANGE. The native keyboard helper removes toggle
bits from all 256 entries before calling SetKeyboardState.

The WMI classifier at 0x00421180 has a complete 1,276-byte body, including
the original BOOL return, COM interface lifetimes, 20-entry object array,
Next timeout, device identifier parsing, and cleanup control flow. The
enumeration callbacks and keyboard helper contribute 158, 153, and 132 bytes.
The original WMI classifier resembles the SDK sample, so its source origin
remains unknown rather than being credited as authored game code.

All four maintained contributions match the immutable target over their
complete extents with the locked compiler. The classifier has 29 relocation
fields; the two callbacks have seven and three, and the keyboard helper four.
Import slots are bound to named PE imports. Both WMI GUIDs match their actual
16-byte contributions in the pinned wbemuuid.lib. Wide literals are checked
against the original read-only string pool.

The four emitted CRT header helpers at 0x00422B60, 0x00422B80, 0x00422B90,
and 0x00422BC0 replay 21, 10, 46, and 51 bytes respectively. The common
wide scanf entry is already independently reviewed in the UCRT formatted
input review. The local options slot at 0x005BA4A0 belongs to the zero-initialized
CRT scanf option storage. The actual _wcsstr member of pinned
libvcruntime.lib matches all 654 native bytes at 0x00544AE9, including the two
DIR32 roles: the previously established ISA availability slot and the
16-byte zero constant. These supporting bodies establish the call targets
without claiming additional authored credit.

No whole-game link, runtime device test, or full-graph cold replay is claimed.
