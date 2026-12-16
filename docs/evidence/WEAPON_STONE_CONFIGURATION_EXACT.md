# WeaponStone requested selections and factory configuration

WeaponStoneConfiguration.cpp reconstructs the complete configuration protocol:
`configure_from_record` at `0x00534080` (134 bytes), main configuration at
`0x00534420` (131), and unfocused/focused/passive configuration at
`0x005347D0`, `0x005344D0`, `0x00534600` (211 each). The requested-selection
reader at `0x0050A280` has 75 code bytes and a complete 92-byte contribution
including its NOP and four-entry switch table.

## Requested and active record fields

The root reads the live session-0 record separately before each delegate,
in main, unfocused, focused, passive order. Requested choices are fields
`+1C`, `+24`, `+20`, `+28`; the delegates publish active choices to
`+0C`, `+14`, `+10`, `+18`. These are different groups of actual PlayerRecord
members. The component reader uses the same requested-choice order, with
component 0/default selecting `+1C`.

Each delegate destroys and releases its previous Weapon and clears its owning
pointer before reading or publishing further record state. The three side
delegates clear their byte flags (`+2E`, `+2D`, `+2F`). Choice 8 copies the
current component-0 requested choice and sets that side's flag to one. This
is inheritance of the main selection, not a random choice. Main has no such
substitution. Repeated live record lookups and the unchecked array indices
are preserved.

The new Weapon receives role 0/1/2/3 for main/unfocused/focused/passive and
the selected stone ID. These setters write the existing base fields `+0C`
and `+04`. Four raw record getters and both Weapon setters fully match their
already owned 17/22-byte physical heads; they receive no duplicate units or
authored credit.

## Typed factory table and independent identities

The writable table at `0x005B0AB0` contains two rows of nine function pointers:
Reimu then Marisa; red, red-2, blue, blue-2, yellow, yellow-2, green, green-2,
then the same red entry as column zero. All 72 bytes and 18 PE HIGHLOW fields
match the natural function-pointer initializer. It has no dynamic initializer.

Each of the sixteen factory bindings is established from its complete
21-byte native entry and independently located diagnostic type string before
comparing the table. The strings name StoneRed/Blue/Yellow/GreenReimu/MarisaInf
and their second variants. Each full entry has a unique code location, two
HIGHLOW fields, a diagnostic push, the existing allocator process pointer and
one direct allocation call. The table address is then located uniquely from
all eighteen independently bound pointers. No table field solves its own
target.

WeaponFactory.hpp declares the genuine factory interfaces returning the
common Weapon base. Their concrete allocation owners and factory source
bodies remain open; declarations add no factory source-present or text credit.

## Destruction, scope and retained evidence

The complete release specialization is 97 bytes. SDK `destroy_at<Weapon>`
is 16 bytes and invokes the compiler's 46-byte deleting entry with flag zero;
the real nonvirtual Weapon destructor restores its base vptr. The deleting
entry independently preserves the 0x38 size and flag-bit storage-release path.
Ghidra's `__ExceptionPtrDestroy` label on the 16-byte head is a false owner
identification. Compiler/library support is excluded from authored credit;
the generic release specialization's origin stays under review.
All six shared mutex/guard contributions retain the complete bytes and
relocation roles of the fresh effect provider. This adds no SDK credit; the
mutex entrypoints' open CRT bindings remain recorded in the effect note.

Nine physical units compare 1,149 bytes, in addition to the 72-byte factory
data. Six game methods add 973 authored code bytes. The three nonvirtual
declaration changes select 550 existing exact units in 98 providers from
captured include closures. The scoped replay covers 559 units in 99 fresh
providers. All 98 old providers retain complete runtime bytes and relocation
roles; the target and 1,166 unaffected canonical files retain their hashes.
Only Dialogue among the six existing nonexact frontier providers includes a
changed header. Its fresh complete candidate and runtime contributions remain
unchanged; five valid unchanged closures reuse prior evidence.

Evidence is `.analysis/gpt61-weapon-stone-configuration/`: attested native and
factory listings, private/canonical proof logs, replay.log, products-check.log,
frontier-recheck.log and the captured baselines. `inputs/` retains the private
22-header context plus the new factory interface and source. The compiler
recipe is locked MSVC 19.44.35211 x86 C++20 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`.

The getter at `0x00421810` reads `+1C`, not `+24`. This corrects the earlier
activation note's saved-state pointer-reader offset. Its pointer-returning
play/Player roles and the integer-returning record getter share the same
complete four-byte load; the play owner remains an opaque non-owning interface.
