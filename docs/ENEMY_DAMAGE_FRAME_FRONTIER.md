# Enemy damage frame

`EnemyState::update_damage` at `0x004A5DF0` matches all 4,673 bytes with the
locked MSVC x86 compiler. The complete body ends at `0x004A7030`, followed
by 15 `INT3` alignment bytes. Its 160 relocations include all 13 native
HIGHLOW fields. The only direct caller is the State tick at `0x004A8260`:
a nonzero damage result returns `-1` from the tick before `update_mesh`.

## Recovered protocol

The first animation handle gates the entire frame. Bomb animation entry and
exit remain distinct, including the second bomb-state read in the entry-enabled
branch. The preview performs one of the same two HitCtrl shape queries used
by ordinary damage, but it can defeat the Enemy before timeout processing.
Ordinary damage applies the Player clock scale, an optional record bonus, the
State callback and pending damage before the Player state and dialogue gates.
EnemyController receives damage credit before the bomb scale and Card divisor.
Health is either reduced or only records the hit; then the frame runs life and
forced-defeat checks before contact collision, graze, animation flash and sound.

The phase helpers take `state.entity`, not the State receiver. Their PMR vector
is at Enemy `+0x340`; each 136-byte record has signed life and time fields and
two inline script names. The frame reuses `Enemy::defeat` for preview, health,
and forced-end paths. The two secondary-hit transitions call the same empty
EnemyPattern hook at `0x0040E5E0`; that shared physical body is not counted twice.

The damage callback at State `+0x2DC` takes the State in `ECX` and one damage
integer on the stack, then contributes its return value. The collision callback
at `+0x2E4` takes only the State receiver. The typed member fields preserve the
original four-byte x86 representation and the ECL 625/626 overlapping null
table. The dispatcher still matches its complete body, tables and EH after
rebinding the two references to that typed table.

The compiler's NOP after assigning `timer_2a8` was recovered by keeping health
application and the flash timer in one block, separate from phase-script
selection. The health application itself uses the native subtraction assignment
on `EnemyHealth`. No manual padding is included in the function.

## Remaining work

- The timed phase `0x004AA400` is exact over 573 bytes. Its HUD and Card leaves
  match independently. The life phase `0x004AA250` has maintained source, but
  its skipped-record counter has no downstream reader and remains unmatched.
- The 1,707-byte HitCtrl query at `0x004C0480` still needs maintained source.
  Its three four-entry group arrays, original post-retirement reads and
  iterator lifetime are the next work. See the [whole query evidence](DAMAGE_CONTROLLER_RECONSTRUCTION.md#whole-query-boundary-and-dependencies).

Run `scripts/repo-python scripts/compare-coff-function.py --unit enemy_damage_frame`
for the complete body. The locked build emits no unwind contribution for this
method. The zero float literal also matches the native read-only data;
1.0, 2.0 and pi bind the already established float anchors. The attested
native trace, caller windows, independent role bindings and affected-only replay
log are in `.analysis/gpt62-enemy-damage/`. The older
[reference review](REFERENCE_ENEMY_DAMAGE_REVIEW.md) remains historical evidence.
