# Animation Y rotation and scale

The natural setters already maintained in AnimationObjectDrawLeaves.cpp now
have complete locked-compiler canonical comparisons. The 47-byte Y rotation
setter at 0x004504F0 updates AnimationBase+0x3C and sets dirty bit 1; the
47-byte Y scale setter at 0x004777C0 updates +0x54 and sets dirty bit 2.
The 33-byte rotation forwarding member at 0x004504C0 calls the independently
compared Y rotation setter. Each is a distinct physical native interval.

The native object renderer and its existing relocation roles establish the
three identities. The fresh compiler emits all 127 bytes, including the
wrapper relocation. No source or header change is needed. The matching
X scale setter remains in the same provider. No new credit is assigned
for its existing native interval.
