# Enemy controller startup and callbacks

The 238-byte native initializer at 0x004A7080 publishes the controller in
the selected Context, binds its view and allocates the ECL file loader.
It binds the loader, invokes its virtual load member, registers disabled
update and draw nodes at priorities 36 and 23, resets the data timer,
and initializes the phase counter. The original loader return value is
not tested by this caller.

The 146-byte update gate checks the six native controller conditions
before forwarding to the maintained frame. The 51-byte draw member
selects layer 6 and draws the Stone announcement; its 13-byte bridge,
54-byte context binding and 96-byte scene factory also match. The
73-byte ECL loader allocator matches with the native nonthrowing
constructor declaration. The Context publication helper shares the
already counted 22-byte body at 0x0049C4E0.

The stage reset retains its original pointer parameter and meaningful
timer/list reset operations. The native 61-byte body clears its unused
by-value parameter just before return; the natural 54-byte contribution
does not reproduce that store and receives no exact credit. The
controller allocation instance currently lacks the native 13-byte
compiler preclear, so its 60-byte contribution also remains nonexact.
The subsequent [native lifecycle checkpoint](ENEMY_CONTROLLER_LIFETIME.md)
closes the global owner, allocation and complete destructor.

## Stage reset

The 61-byte reset_for_stage at 0x004A7040 resets the timer and the
intrusive sentinel, then explicitly writes zero to its incoming
filename parameter slot at +0x2e before returning zero. The native
store is to the local copy of the real parameter, not to the caller's
string or pointer. Restoring that observed assignment yields the
complete body and both independently bound calls, without introducing
a synthetic local or an additional runtime operation. The source
provider's existing units retain strict coverage.
