# Graphics load transitions and music fade

The two 204-byte Graphics methods at 0x004D94E0 and 0x004D95B0 handle
a failed or completed scene load. In state one they interrupt the three
shared animation handles with event two or one respectively, clear all
three handles, and publish state two or zero. Both clear the pending word
when it is nonzero. The array and pending word have matching independent
use sites in the two native methods. No additional producer for these
globals was identified in the native HIGHLOW census.

The 151-byte music fade at 0x004D99D0 keeps the requested duration when
the default clock is zero or greater than one; otherwise it divides by
the clock value. It converts the duration to an integer and queues the
native command five with the shared empty name string. The source now
returns the observed integer zero, rather than a void placeholder.
The complete three bodies and all 45 relocation fields match. Existing
fade callers keep their native targets with the corrected return type.
Evidence: .analysis/gptweb-graphics-load/bind.py.
