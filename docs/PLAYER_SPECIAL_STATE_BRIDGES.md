# Player special-state transition and related accessors

The native 41-byte PlayerInf::enter_special_state at 0x004FFD20 clears
the primary animation's recursive flag zero, sets player state six,
then suspends option animations. This is the actual final branch of
the 966-byte reset_initial_state routine when the second view is
selected in the original stage/session condition. All three calls
bind to already matched members.

The 19-byte PlayerInf::shot_controller at 0x004FF6B0 returns the address
of its embedded controller at +0x22B4. The native shot and Stone callers
establish this member, rather than a separate globally allocated object.
The existing 21-byte Bullet::set_collision_cooldown_to_ten implementation
also matches its original target at 0x0049C760, as used by the Enemy
bullet-clear opcode. All three complete physical intervals now have
canonical comparison units.
