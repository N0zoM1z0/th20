# Native Laser slot-08 command dispatchers

The Line and Curve vtables point to two large, distinct command interpreters at
`0x004D1470` and `0x004D0380`. They are not small virtual hooks: the locked
Japanese TH20 v1.00a Steamless PE contains 3,706 and 3,817 bytes of native x86
code respectively. Both use an MSVC security cookie and an FS:[0] exception
registration frame. The vtable entries independently identify the owners:
Line `0x00571148 + 0x08 -> 0x004D1470`; Curve `0x00571214 + 0x08 ->
0x004D0380`.

## Whole-range and switch-table audit

The existing Ghidra listing was re-attested against the complete target before
each export. `audit-dispatcher.py` then decoded the complete candidate extent
and checked the separately supplied jump and compressed-index tables against
the original PE.

| Owner | Entry / bytes | Jump table | Compressed index | Instructions | Case heads |
| --- | ---: | ---: | ---: | ---: | ---: |
| Line | `0x004D1470` / 3,706 | `0x004D22EC`, 19 entries | `0x004D2338`, 34 entries | 906 | 19 |
| Curve | `0x004D0380` / 3,817 | `0x004D126C`, 20 entries | `0x004D12BC`, 34 entries | 953 | 20 |
| Infinite | `0x004D12E0` / 350 | `0x004D1440`, 5 entries | `0x004D1454`, 27 entries | 96 | 5 |

Infinite's complete code, local tables and separate continuation are now covered
by [its exact reconstruction](LASER_INFINITE_COMMAND_DISPATCH_EXACT.md).

The Line listing omitted one decoded instruction (`0x004D1F15: jmp 0x004D223B`);
the complete PE range audit retained it. Curve's listing contains all 953
instruction heads. No audited range has a direct branch leaving its extent.
The Line and Curve bodies each have one indirect call through a local stack slot. These are bounded
function-and-table audits, not accepted source extents or byte matches; the
candidate function sizes remain subject to ownership review.

### Line opcode-to-case mapping

The 34-byte index table maps the 19 jump-table entries to these original
opcode groups:

| Opcode(s) | Case head |
| --- | ---: |
| 0 | `0x004D1541` |
| 2, 21 | `0x004D159D`, `0x004D176E` respectively |
| 3 | `0x004D196D` |
| 4 | `0x004D1A7D` |
| 6 | `0x004D1BF9` |
| 12 | `0x004D1D35` |
| 30 | `0x004D1D88` |
| 8 | `0x004D1E00` |
| 9 | `0x004D1E2F` |
| 10 | `0x004D1E9A` |
| 11 | `0x004D1EA9` |
| 13 | `0x004D1EE2` |
| 15 | `0x004D2188` |
| 16 | `0x004D21B1` |
| 7 | `0x004D2240` |
| 20 | `0x004D2251` |
| 33 | `0x004D2294` |
| 1, 5, 14, 17–19, 22–29, 31–32 | `0x004D22B6` |

### Curve opcode-to-case mapping

| Opcode(s) | Case head |
| --- | ---: |
| 0 | `0x004D049C` |
| 2 | `0x004D04F8` |
| 3 | `0x004D06EE` |
| 4 | `0x004D08DB` |
| 6 | `0x004D0A58` |
| 12 | `0x004D0B94` |
| 30 | `0x004D0BE7` |
| 8 | `0x004D0C5F` |
| 9 | `0x004D0CF7` |
| 10 | `0x004D0D61` |
| 11 | `0x004D0D70` |
| 13 | `0x004D0DA9` |
| 15 | `0x004D1039` |
| 16 | `0x004D1062` |
| 7 | `0x004D1076` |
| 31 | `0x004D108A` |
| 20 | `0x004D11B1` |
| 28 | `0x004D11F4` |
| 33 | `0x004D1213` |
| 1, 5, 14, 17–19, 21–27, 29, 32 | `0x004D1235` |

## Recovered object and control-flow facts

Both interpreters use the real `std::vector<BulletCommand>` stored in their
concrete parameter subobject, not a synthetic opcode buffer:

- Line's vector is at `Laser + 0x730`, from `LaserType0Parameters::commands`.
- Curve's vector is at `Laser + 0x724`, from `LaserType2Parameters::commands`.
- The 44-byte `BulletCommand` stores `opcode` at `+0x20`, `flags` at `+0x24`
  and the borrowed script pointer at `+0x28`.
- The current command index is the base Laser field at `+0x690`; the active
  64-bit command mask is at `+0x698`.
- Both repeatedly fetch the current command, stop on opcode zero, and dispatch
  through the original compressed-index/jump-table pair.

The two gates are materially different. Line exits when the current command's
flags are zero while any active-command bits are set. Curve first applies the
same zero-flags/active-state gate, then also exits when the bit corresponding
to the current opcode is already active. Curve separately rejects command
indices `>= 24`; Line does not have that explicit cap. The two opcode-13 paths
also differ: Line copies `vector.size() * 0x2C` bytes, while Curve copies a
fixed `0x420` bytes. These are semantic differences to preserve, not candidates
for forced common-code factoring.

The switch bodies update the base Laser command mask and its 24 `ExtendedCommand`
records at `+0x90`, while also mutating the family-specific parameter object,
Timers, Animation subobjects, sound state and Context-owned resources. Opcode
13 is a particularly large lifetime path: it constructs an owning local,
creates/copies command state, calls the Context resource path and invokes a
virtual callback before cleanup. Its shared ownership and exception cleanup
must be recovered from the native callees and caller-visible lifetime, not
replaced with a raw byte copy or a no-op.

## Compiler investigation plan

The TH075/TH09/TH10 notes give a useful experimental method, not transferable
answers: keep the full parent and pinned profile fixed, vary one real callee or
source expression, compare aligned instruction streams and relocations, and
observe how the compiler's register cursor, stack lifetimes, block joins and
x87/SSE operand order change outside the edited case. In particular, TH09's
retained-callee control and TH075's cross-arm register-cursor observations are
relevant to these large switch functions. TH10's `/GL` graph-visibility rules
are not presumed to apply here; the installed TH20 compiler is a candidate
until a native comparison identifies the retail profile.

The first source pass should therefore retain each interpreter as one natural
C++ member with a plain `switch`, preserving the distinct vector owners,
case order, command-index increments, early returns, local ownership and EH
scope. No assembly, padding, inert locals or hand-built compiler decision tree
is part of the reconstruction.
