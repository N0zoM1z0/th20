# Blue first-variant stone lifetime and phase

The native StoneBlueReimuInf and StoneBlueMarisaInf are distinct global
classes with the base 0x38-byte layout. Their 31-byte constructors,
135-byte allocation instances and 21-byte factories match. Both
complete 30-slot vtables, derived RTTI, allocation cleanup (49 text
and 44 metadata bytes), and the exact diagnostic label arrays were
independently compared.

The shared 174-byte main-shot routine switches the additional shot
group and the weapon controller's beam-suppression byte during the
active phase. The four 134-byte option initializers install the real
Reimu/Marisa orbit member pointers in the appropriate focused or
unfocused slot and evenly distribute their initial angles. Their
421-byte movement bodies are documented in STONE_BLUE_OPTION_MOTION.md.

The shared 262-byte phase update publishes the remaining charge,
tracks the shot controller's emitted-shot bit, and slows the phase
countdown during extended idle intervals. The charge publication is
the else branch of the expiration test; the subsequent idle timer
logic lies outside that branch. This natural scope reproduces the
native branch extents without synthetic jumps. The 49-byte phase
start, 87-byte passive initialization and 24-byte passive predicate
also match. The two added state accessors are complete native leaves.

The common focus shooting and option-position source is shared with
the other blue and green variants. The two common offset switches
remain source-present but nonexact. The base Weapon RTTI spelling
remains a maintained alias for the native semantic base, rather
than the original StoneBaseInf identity. No folded physical head
receives duplicate coverage.

Evidence: .analysis/gptweb-blue-stones/bind-first.py.
