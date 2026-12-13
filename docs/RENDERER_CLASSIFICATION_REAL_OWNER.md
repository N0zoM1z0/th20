# Actual renderer classification owner

The renderer's group storage at +0x6C8 contains a 0x48-byte record with
three real intrusive Animation lists at +0, +0x18 and +0x30. The
347-byte group dispatch and the 382/394-byte classification routines now
belong to AnimationRendererStorage and RendererGroup, respectively. The
230-byte staging pass uses the same real group and draw counter at +0xD8.
The 806-byte render-state selection uses the actual selected_view and
two float fields instead of raw offset casts. The draw callbacks and
Stage render passes use the actual storage class. The two former
classification receiver view classes are removed.

The existing one-element RendererGroupArray retains its real C array
and now supplies a typed subscript. Its full 20-byte address calculation
matches the shared 0x00449490 entry, also emitted by the independent
std::array controls and other reviewed 72-byte element types. The
historical array spelling is not uniquely determined by this fold.
In particular, substituting a modern std::array<RendererGroup,1>
causes its constructor to emit 33 bytes, rather than the native vector
construction body. Retaining the real C array preserves the complete
75-byte constructor at 0x00447C10 and its five original alignment
bytes. The existing constructor's 29-byte shared EH handler and
36-byte empty FuncInfo also match at 0x00567600 and 0x005A91B8.
That constructor gains a compiler-support canonical unit, not authored
credit. The old spawn-selector interfaces remain separate migration work.

The exact 2,799-byte renderer constructor, complete classification,
state-selection and callback bodies remain unchanged outside the intended
typed symbol substitutions. The Graphics literal labels may be renumbered
by MSVC; the actual literal contents, relocation positions and original
addresses are unchanged. The 1,063-byte Stage early pass still emits
1,064 bytes, so this migration does not grant exact credit to it.

Scoped replay: 136/136 units in the 21 affected objects, derived from the
changed sources and recursive header inclusion. Private compiler controls
and replay: .analysis/gptweb-final26/renderer/.
