# PlayerShot motion callback frontier

Six natural private C++ callbacks reproduce 1,024 complete native bytes and
54 independently bound relocations under locked MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. Their fresh private
receipt and complete instruction ranges pass. Public source publication and
canonical replay are pending; this investigation adds no exact credit.

| Entry | Private method | Bytes | Native heads | Behavior |
| --- | --- | ---: | ---: | --- |
| `0x00502A20` | update_boundary_reflection | 174 | 47 | In state 1, reflect direction when X is outside [-192,192]. |
| `0x00502AD0` | update_accelerating | 59 | 20 | In state 1, add 0.1 to speed. |
| `0x00502B10` | update_short_decelerating | 92 | 31 | In state 1, subtract 0.22 from speed; return -1 at Timer >=20 regardless of state. |
| `0x00502B70` | update_delayed_acceleration | 216 | 64 | In state 1 before frame 120, positive speed decreases by 0.95 and clamps to 0.2; afterward add 0.2. |
| `0x00502C50` | update_wandering | 341 | 92 | Every 30 frames, choose angular and speed increments; apply the original ordered speed gate. |
| `0x00503240` | update_downward_steering | 142 | 39 | In state 1, add 0.1 speed and advance direction by 0.05 times the difference from negative half pi. |

## Native expressions and parameter storage

The wandering callback uses `Timer::operator%(30)==0`, not `Timer::every(30)`.
The latter compiles to the same calling shape but binds the wrong native
entry. Angular increments use the signed random stream at `0x005BA4A8`
times pi/180; speed increments use another signed draw times 0.2. There is no
Shot-state guard. Acceleration runs when speed >=2 or the increment >=0.
Negating an apparent slow-and-negative test changes unordered behavior and
branch layout. The native zero constant is an existing canonical object.

The scalar -0.22 and -0.95 literals have unique complete float payloads in
`.rdata`, independently locating `0x005732D4` and `0x005732D8`. All other
constant/callee bindings already exist in canonical units. The complete
22-byte float-array getter independently matches the shared `0x00414580`
head and receives no duplicate credit. No callback owns tables, shared tails
or EH code. All six complete instruction-head sets match the attested listings.

Shot +0xB8 index 0 is an angular step and index 1 a speed increment. The private
header models the existing 32-byte parameter region as `std::array<float,8>`.
Only the first two element roles are established here; the getter's identical
code does not prove the array bound or the remaining element roles. The
isolated PlayerStorage constructor/provider preserves every runtime section
and relocation identity under this hypothesis. Review the region's ownership
before publishing its type; keep the public header unchanged until then.

## Independent initializer and remaining anchor

A bounded decoded-operand query finds another +0xB8 consumer at `0x005015A0`.
Its complete 165-byte initializer sets Shot byte +0x114, chooses direction
`random * (pi/18) + negative_pi/2`, and clears the two parameters. RET 4
preserves the ignored frame argument. This independently corroborates the
producer/consumer relationship.

The initializer candidate has the full 165-byte extent. Every byte outside
one unresolved DIR32 field agrees, with all other relocations independently
bound. Float 18.0 occurs at both `0x0056C77C` and `0x00572644`; resolve that
constant from independent evidence before accepting this seventh entry.
Neither address is selected from the initializer field under comparison.

## Evidence and next publication

Evidence is `.analysis/gpt61-shot-retirement/`: attested decompilation and
native listings, `parameter-consumers.txt`, isolated `inputs/`,
`private-check.log`, `complete-proof.log`, `storage-proof.log`,
`initializer-diagnostic.log` and `affected-units.json`. Keep the current
Frames-private.obj and Storage-control.obj pairs under
`build/gpt61-shot-retirement/`; their private header context is still active.
Frames.cpp includes the pending initializer as well as the six proved callbacks.
Split that initializer out before publishing a provider for only the six.

The captured public PlayerStorage.hpp closure has 265 old units in 82 providers.
Publishing six methods in one new source would therefore require 271 scoped
comparisons in 83 providers, plus the actual affected nonexact consumers.
Reconcile any additional executable inputs before validation. No public native
input or acceptance ledger changed in this checkpoint, so its canonical replay
scope is zero. Target and canonical products retain their hashes.
