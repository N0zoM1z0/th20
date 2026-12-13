# Yellow second-variant native lifetime

The two Yellow second variants now use their original global concrete
types with the same 0x5C-byte layouts. Both 63-byte constructors,
135-byte allocation instances and 21-byte factories match. Their
complete derived RTTI, thirty-slot vtables, allocation labels and
49-byte unwind plus 44-byte metadata were independently checked.

The vtable review corrects the Reimu focused activation to share the
conditional 199-byte retirement body with unfocused activation.
Both character implementations now preserve the animations under
the same native main-stone/phase condition. All folded copies match.

Nine directly affected providers retain their 31 earlier exact units,
including both 726-byte phase updates, both 513-byte option updates,
and the main and passive frame/callback bodies. The four regenerated
callback objects preserve all 14,422 bytes of unchanged section
payload and their support relocation roles relative to the freshly
replayed pre-migration objects. Compiler-private closure type names
change with the owner decoration; these strings are not promoted as
native RTTI. The concrete derived type descriptors match the native
ones separately.

All sixteen weapon factories are now implemented. The shared offset
switches remain source-present without exact credit and the base
StoneBaseInf descriptor still needs its native owner spelling.
Evidence: .analysis/gptweb-yellow-second/bind-lifetime.py and
compare-closure-support.py.
