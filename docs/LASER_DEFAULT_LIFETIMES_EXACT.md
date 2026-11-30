# Beam, Infinite and Line default lifetimes

The existing natural class layouts generate complete native default
destructors and scalar deleting wrappers for three Laser families. Six
contributions, totaling 333 bytes, 111 instruction heads and 18 relocation
fields, match without changing maintained C++ source.

| Family | Default destructor | Bytes | Scalar deleting wrapper | Bytes |
| --- | --- | ---: | --- | ---: |
| Beam | `0x004C8A40` | 48 | `0x004C9190` | 49 |
| Infinite | `0x004C8C00` | 62 | `0x004C9280` | 49 |
| Line | `0x004C8C40` | 76 | `0x004C92C0` | 49 |

These are compiler-generated contributions. The ledger records their exact
source emission with compiler origin and excludes them from authored byte
credit. This keeps the original authorship question separate from byte
identity and class ownership.

Each destructor destroys its Animation members in reverse declaration
order, then its parameter record and Laser base. Beam has one Animation,
Infinite two and Line three. The native bodies perform precisely those
calls and own no trailing tables or padding. The scalar wrappers destroy
unconditionally and call sized delete only when flag bit zero is set,
using sizes `0x1D30`, `0x1338` and `0x18F8` respectively, then return the
original receiver.

Whole destructor byte patterns locate unique candidates in the locked
image, independently of the wrapper call fields. Their helper relocations
resolve through existing Animation, parameter and base destructor roles.
Constructor vtables independently identify the deleting entries at +0x84.
All three 34-slot COFF vtables use the observed vector-deleting weak external
with the scalar wrapper as its default, matching the native selected entry.

The units reuse the exact existing constructor profiles, including
`/fp:precise`, under pinned MSVC 19.44.35211. These bodies have no float
operations. Their three objects were just cold-built in the preceding
Controller lifetime checkpoint; all native inputs and profiles are unchanged.
Canonical replay covers all nine old/new constructor-provider units using
those fresh objects. Cold replay scope for this checkpoint is zero.

Curve remains a separate open lifetime: its generated default body is 62
bytes, while its native deleting entry `0x004C91D0` calls `0x004C8A70`, whose
provisional extent is 122 bytes. Inspect that real body and its owned
resources before changing the Curve model. Its current implicit body
receives no exact credit.

Private evidence is `.analysis/gpt61-laser-default-lifetimes/`: attested
body/wrapper listings, unique whole-body candidate and complete relocation
proofs, vtable weak-default checks and provider replay logs. The canonical
objects and receipts remain those of the three constructor units in
`config/match-units.toml`.
