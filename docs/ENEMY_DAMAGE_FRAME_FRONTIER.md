# Enemy damage frame frontier

The 4,673-byte method at `0x004A5DF0` processes damage, collision and hit
feedback on `EnemyState`. Its only direct caller in the attested database
is the outer State tick at `0x004A8260`. Tick passes the same State receiver
it used for `advance_scripts`, returns `-1` for a nonzero damage result,
and otherwise continues to `update_mesh`. No maintained implementation or
exact credit exists for the damage method.

| Native entry | Receiver and role | Body | Direct calls | HIGHLOWs |
| --- | --- | ---: | ---: | ---: |
| `0x004A5DF0` | `EnemyState`, damage frame | 4,673 | 147 | 13 |
| `0x004AA250` | `Enemy`, life-phase transition | 427 | 14 | 1 |
| `0x004AA400` | `Enemy`, timed phase transition | 573 | 22 | 1 |

The locked PE decodes linearly to `RET` at `0x004A7030`, with 1,214
instruction heads, a `0x178` stack frame and two indirect calls. The next
15 bytes are `INT3` alignment. The two phase methods take `state.entity`,
not the State receiver: the frame loads `ECX` from State `+0x08` at
`0x004A6210` and `0x004A6813`. Their phase vector is at Enemy `+0x340`
(State `+0x2B8`). The 136-byte record has signed life and time fields at
`+0` and `+4`, followed by the normal and timeout script names at `+8`
and `+0x48`. The methods advance past consumed records rather than
searching past the first eligible record whose gate fails.

Several physical accessor entries are shared across unrelated types. In
this call chain `0x00412710`, `0x00411700`, `0x00412730`, and `0x0041CAF0`
read the Context's hit controller, Card, Enemy controller, and PlayerRecord,
respectively. Their existing canonical ledger names may name another folded
owner. All four shape queries call `0x004C0480` with the HitCtrl receiver.
The life transition uses `EnemyHealth::operator=` at `0x0045D650`, not the
separate setter; reward credit uses Context's PlayerRecord and `0x00497C60`.

At `0x004A6575` the damage callback reads State `+0x2DC`, passes the State
in `ECX` and one damage integer on the stack, then adds the returned EAX to
damage. The callback at `0x004A69FE` reads State `+0x2E4` and takes only the
State receiver. Reconcile these signatures with ECL opcodes 625/626 and the
shared callback table before changing the existing storage declarations.

Continue with the complete frame, starting with the animation guard and
bomb preview, then the two phase and script paths, collision, and feedback.
The attested trace, caller window, independently decoded call/data census,
and first uncompiled life-phase probe are under `.analysis/gpt62-enemy-damage/`.
`roles.tsv` records physical addresses, not authoritative receiver names.
The probe retains a native loop counter whose use is not yet established;
it is not an accepted source implementation. See the earlier
[reference review](REFERENCE_ENEMY_DAMAGE_REVIEW.md) for behavioral context.
