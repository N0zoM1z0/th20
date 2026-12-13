# Player hit entry

The 336-byte PlayerInf::apply_player_hit at 0x004F86F0 notifies the
enemy controller and refreshes the current card's capture state.
When the weapon stone is in phase one it changes the phase to two,
requests sound 45 and sets four frames of invulnerability. Otherwise
it requests the ordinary hit sound unless the entity flag suppresses
it, spawns effect script 22, refreshes the card again, resets the
state timer, selects state four, sets six frames of invulnerability,
rebinds the player animation, and sets the +0x2204 field to eight.

Keeping the initial enemy/card notification in one natural lexical
scope reproduces the native compiler's statement boundary, eliminating
the extra byte of the first candidate. The complete body and the
22-byte stone phase setter and 25-byte player field setter match.
The typed invulnerability setter independently matches the existing
32-byte native bomb-facing helper at 0x00479060 without duplicate
coverage. Evidence: .analysis/gptweb-player-hit/bind.py.
