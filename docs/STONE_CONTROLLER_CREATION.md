# Stone controller creation

The 26-byte original creation function at 0x00514240 allocates the stone
controller through the game diagnostic allocator and publishes it to the
existing singleton slot at 0x005C6118. The complete wrapper matches with
four relocations; its diagnostic string at 0x005741F0 establishes the
allocation site at 0x005117E0 independently.

The 135-byte allocation at 0x005117E0 is exact (unit
`stone_enemy_controller_allocate`). It calls the folded `__autoclassinit2`
helper at 0x0040C080 and then the 90-byte constructor, with no memset. MSVC
19.44 `/sdl` emits that pre-clear only when every type on the path to a
pointer is `class`-keyed, and value-initialization skips its own zeroing only
for a user-provided constructor. The maintained source therefore declares
`class StoneEnemyController` with `StoneEnemyController()` defined as
`= default` in `StoneEnemyControllerLifetime.cpp`, and `IntrusiveList` is a
`class` publicly derived from `IntrusiveLink`. The constructor and destructor
bytes are unchanged. The `IntrusiveList` key change alters mangled names only
where the list is a parameter or member type; all 2,727 units of the 719
objects that include `IntrusiveLink.hpp` or `WeaponStoneInfo.hpp` replayed
exact afterwards, so no other owner gains an unwanted pre-clear. The cleanup
funclet before the EH handler at 0x0056A9E7 frees `[ebp-0x10]` with size 0xB4,
the controller size, which ties that handler to this factory.
