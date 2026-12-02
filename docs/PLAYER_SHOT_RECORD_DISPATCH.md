# PlayerShot record dispatch and group reuse

Five natural C++ functions reproduce 888 complete native bytes, 294 instruction
heads and sixteen independent relocations. Fresh canonical replay passes all
five roots. The locked profile is MSVC 19.44.35211 x86 C++20 with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
The five authored roots are accepted in the canonical ledgers.

| Head | Bytes | Operation |
| --- | ---: | --- |
| `0x00504D40` | 326 | Dispatch one script group at the current Player position |
| `0x00505D90` | 174 | Reuse a kind-2 group object or acquire and initialize one Shot |
| `0x00505E40` | 308 | Dispatch one script group at a supplied position |
| `0x00506160` | 40 | Read the group's stored Shot pointer |
| `0x00506190` | 40 | Read the group counter, retaining an ignored stack word |

Both dispatch loops read relocated SHT entry_offsets and walk 0x78-byte records
until the signed interval is negative. Zero interval fires unconditionally.
Otherwise a zero secondary interval selects the primary signed clock modulo
interval and phase; a nonzero secondary interval selects the secondary clock
and its own phase. Integer ternary results retain the native branch sequence.
The packed record combines script shifted by eight with the record ordinal.

Option selection tests the entire signed anchor byte for zero. Its nonzero
branch uses (anchor & 15) minus one with the existing dual-set shot_option
owner. The current-position variant computes the Option argument before
obtaining Player position; the supplied-position variant forwards its reference.
Both ignore emit_record's result and return zero. The native RET 12/16 and
unchecked record indexing remain.

For kind 2 with a nonzero group count, emit_record only replaces the existing
Shot's record_index and returns zero. It does not acquire or reinitialize that
Shot. Other records acquire a Shot; null acquisition returns zero, and a
nonzero initialize result returns minus one. The original unchecked stored
group pointer remains. The accessors use the actual 30-element arrays and
existing folded std::array indexing body, with no extra physical credit.

## Initializer identity and selector limits

The callee identity at `0x00504E90` is located independently from its retained
complete compiled contribution. All 2,964 bytes outside the two unresolved
data fields and 124 resolved relocations agree uniquely. Both fields are held
out explicitly; no dispatch caller operand is used. This identifies a function
and its genuine five-word invocation ABI, without accepting its exactness.
The old folded shot_animation_file getter is rechecked from its full 17-byte
contribution, and reviewed class-key aliases preserve the frozen context.

The already canonical 164-byte SHT loader only reads the resource and relocates
entry offsets. These dispatchers test timing and record kind; neither reads or
limits callback selectors. This reviewed path supplies no independent callback
array bound. Both initializer data identities remain open.

## Evidence and canonical publication

Evidence is `.analysis/gpt61-shot-group-protocol/`: frozen `inputs/`, attested
`native.txt`, `getters.txt`, both query logs, `build.log`,
`identify-initializer.py`, `prove.py`, `proof.log`, `items.json`,
`prepare.log`, `pe-debug.py` and `pe-debug.log`. Keep Groups-private.obj and its
receipt under the matching build directory, plus the older initializer/helper
pairs used for identity evidence.

The canonical owner is src/PlayerShotRecordDispatch.cpp with
build/gpt61-shot-group-publication/Groups.obj. Five nonvirtual declarations in
PlayerStorage.hpp include the initializer invocation; its implementation
remains private. Captured includes select 337 old units in 102 providers. With
the five new units, fresh locked builds and complete canonical replay pass
342/342 units in 103 providers, including all owned extents and relocations.
All 102 old providers conserve complete runtime bytes and relocation identities.
The two live contexts are refreshed with identical runtime and valid receipts;
all 1,972 protected files and the four original isolated ABI header contexts
retain their hashes. The complete public provider also agrees with the private
proof. Evidence is `.analysis/gpt61-shot-group-publication/`: `old.json`,
`items.json`, `contexts.json`, `replay.log`, `contexts.log`,
`canonical-proof.log`, `products-proof.log` and `accept.log`.
Documentation and closed-artifact cleanup add zero replay units.
