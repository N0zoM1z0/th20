# Native StoneBaseInf identity and factory bank

The global StoneBaseInf replaces the previous namespaced Weapon class;
th20::Weapon remains a source compatibility alias. The 0x38-byte
layout, nonvirtual destructor and all 30 virtual slots are preserved.
The complete base vtable (124 bytes including its locator) and all
96 bytes of its original RTTI match at the native addresses. All
sixteen concrete derived tables and RTTI contributions, diagnostic
labels and allocation unwind regions were compared with the actual
base descriptor. The 18-entry, 72-byte writable factory bank matches
using the independently established factory entry addresses.

The change rebuilds all seventeen directly symbol-affected providers
and preserves their 159 exact units, including the 4,673-byte enemy
damage frame and 1,576-byte item spawn. The old compiler owner names
are replaced only where the actual COFF relocation and function
identities change, with original native anchors retained. No function
coverage is added for the already counted base or derived bodies.

The original two shared option-position switches are maintained source
but remain nonexact because of unreachable repeated exits. The separate
WeaponStoneInfo task still uses its existing namespaced type.
Evidence: .analysis/gptweb-stone-base/bind-base.py, derived-*.py and
migrate*.log.
