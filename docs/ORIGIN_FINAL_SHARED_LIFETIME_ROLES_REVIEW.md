# Final shared allocator and capture lifetime roles

The original 16-byte allocator conversion at 0x0040B120 has an actual
game source role, independently established by the original
DebugAllocator<EtamaArgInf> control-block RTTI and both rebinding calls
in allocate_shared and _Delete_this. The converting constructor is a
source-declared template on the actual game allocator, not a compiler
default constructor. It deliberately has no allocator state to copy.
The real converting template emits the whole body; its SDK allocator
and empty-tuple aliases are separately witnessed. The new canonical
unit uses the existing actual template-instantiation provider, with
one authored credit for the concrete game conversion and no additional
credit for its SDK aliases.

At 0x0046A570 (48 bytes), the Worker member-task captures the receiver,
member operation and argument by value. The source-level closure
spelling remains inferred; this body only constructs the three
captured values. It is also the complete compiler-generated capture
constructor of an independently verified standard-library floating
formatting lambda. The actual member invocation remains authored;
the mechanical capture construction is compiler support.

The 23-byte entry at 0x0046ADE0 is a shared member destruction body:
the original text-job, Card, Ending and dialogue captures and the
actual PMR-string pair all destroy the string at offset four. Both
the actual emitted game capture destructor and the SDK pair destructor
agree, including their independently bound string destructor call.
There is no additional destructor action. This is compiler support,
with the SDK alias retained in its origin evidence.

All three selected units pass fresh locked-compiler strict replay.
The 16-byte converting template is the only new authored credit.
The two existing lifetime units remain canonical exact but excluded
from game-authored totals.

## Last unresolved physical origin

At 0x0040B280 the complete eight-byte single-word forwarding body
has 223 distinct receipt-verified SDK symbols with native call
witnesses, including actual addressof, forward, move and size
conversion implementations. The existing canonical addressof unit
remains exact. The original resource loader call at 0x004F9BDB,
however, takes a scalar entry-offset word by value and tests its
signed result. The maintained signed_resource_offset models that
operation correctly; the historical source-level identity of the
call (a game helper or another folded library operation) is not yet
independently established. A byte-identical identity alone does not
prove the game owner. This final entry remains origin-pending.
No metric or classification rule is changed to make it disappear.

Private evidence: .analysis/gptweb-origin30/{final_support.py,
final-support.json,final-support-replay.log,last-identity-evidence.json}.
