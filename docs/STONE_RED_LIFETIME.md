# Red stone concrete weapons

All four native red stone classes use the 0x38-byte base layout. Their
31-byte constructors, 135-byte allocation instances and 21-byte factories
match, including the exact diagnostic labels and shared allocation
unwind. All thirty slots in each derived vtable and the derived RTTI
regions match. The original base RTTI name is still represented by the
maintained Weapon type.

The red first variants initialize the PlayerRecord +0x9C bonus to 7 or
12 and query the focused-shooting predicate for passive activity.
The second variants set the +0xA4 byte; only Reimu's second variant
overrides the zero script variant with the stone ID.

The main shot, phase start and phase update are folded with the blue
first variants. Their maintained implementations now share
StoneTimedShotPhase.inc; each emitted copy matches the original
physical head. The existing focus shooting and option-position source
is reused. The two shared option switches remain nonexact.
Evidence: .analysis/gptweb-red-stones/bind-red.py.
