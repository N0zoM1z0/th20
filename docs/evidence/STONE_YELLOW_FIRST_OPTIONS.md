# Yellow first-variant option effects

Both 659-byte update_options members recreate the option-centered
animation and circular damage regions when a handle is empty. Each uses
the option's previous position, sets the native radius and damage fields,
updates both positions, and retires all unused entries up to four.
The Reimu and Marisa animation/damage arrays have distinct native
addresses (0x005C6960/0x005C6974 and 0x005C69CC/0x005C69E0).
Their independent reset, activation and phase routines corroborate these
array identities.

The original floating constants used as call arguments must remain
ordinary 32.0f and 1.0f values: external scalar references change the
unoptimized evaluation order and introduce 48 extra bytes. The complete
ordinary MSVC precise-floating-point contributions match with
independent relocation targets.

The 38-byte PlayerInf::option at 0x005357C0 returns the primary option
entry and closes the existing Yellow second-variant caller binding.
The typed DamageRegion +0x9C setter and DamageHandle position forwarding
also match their existing folded heads, without duplicate credit.
