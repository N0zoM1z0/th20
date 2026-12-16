# GameController destruction and Session gates

The complete Game destructor at `0x004B9EF0` matches its 1,214 instruction
bytes and all five following compiler-owned INT3 bytes in fresh pinned
canonical builds. The deleting wrapper, shared noexcept support, three vtable
method fields and four Session/PlayerTable helpers also match.

| Entry | Native address | Body / contribution bytes | Origin |
| --- | --- | ---: | --- |
| Game destructor | `0x004B9EF0` | 1214 / 1219 | authored |
| Scalar deleting wrapper | `0x004BA400` | 49 / 49 | compiler |
| Shared noexcept cookie handler | `0x005682E0` | 29 / 29 | compiler |
| Session bit-2 getter | `0x004BD760` | 23 / 23 | pending |
| Session bit-4 getter | `0x004B8370` | 23 / 23 | pending |
| Session bit-4 setter | `0x004BDAD0` | 39 / 39 | pending |
| PlayerTable +0x1F8 clamp | `0x004BD5C0` | 73 / 73 | pending |

## Retirement order and scene decisions

The destructor logs shutdown, clears Game flag 6, conditionally commits the
progress archive, restores the shared clock to one and clears both draw hooks.
It repeatedly reads the requested Graphics scene rather than caching it.
Scenes 10/11 create the 480-by-392 transition animation, then recheck for scene
22 before setting Session flag 1; they also set flag 0. Scenes 4/16 create the
same animation and log the title transition. Scene 14 compares the two real
clamping getters for PlayerTable +0x1F8 and +0x1F4; a difference increments the
continue count and sets Session bit 4. It then sets flag 0. The fallback still
performs a final scene query.

Within this destructor, Session bit 2 selects full retirement or retention.
The full path releases the play task except in scenes 15/16, then the current
stage, previous stage, Pause and Front owners, followed by the Player/Hit,
Bullet, Item, Laser, reward-popup and HUD release interfaces. The retained
path releases Front stage resources and the previous stage, saves the current
stage pointer, virtually disables Pause, Bullet and the play task, then resets
the Item pool. Pause constructor `0x004E1CE0` independently calls the actual
TaskInfo constructor before publishing itself at `0x005C60BC`. The play factory
at `0x0050A930` publishes an object from the `0x360`-byte allocation at
`0x00507100`; constructor `0x00507560` also starts with TaskInfo construction
before installing its own vtable. These prefixes corroborate the common base
protocol used by the retained virtual calls.

Session bits 0/4 next select Enemy destruction or transition retirement.
Effect requests reset in either case. Bomb and Card are released; WeaponStone
is retired and disabled, and StoneMenu is disabled. Both scheduler nodes are
removed before the current Game global is cleared. The final Session tests
control music shutdown and clearing the queued track. Effect requests in the
sound manager are always cleared and its 90 channels are visited by the native
cleanup helper. Graphics clear color follows flag 0, the remaining scene task
is released and automatic TaskInfo destruction finishes the body.

## Source ownership and compiler findings

The maintained body is `src/GameControllerLifetime.cpp`. New member interfaces
belong to their existing Session, PlayerTable, AsciiInf, FrontInf, Enemy,
EffectInfo, WeaponStone and SoundInf owners. Graphics now uses the real
PlayerTable clamp instead of its old borrowed selector declaration. Several
callee bodies remain external interfaces; this checkpoint accepts their
independently established call roles, not complete transitive cleanup.

The fallback is an empty scene predicate. A standalone query or a void cast
adds one NOP; an empty switch introduces an extra compiler stack temporary.
The conditional form retains the native query and its complete frame layout.
The initial raw bit-mask setter also differs in register order. A bit-4 view
of the existing four-byte Session flag union emits the native argument-first
mask and store without changing its raw word or prior field view.

The compiler emits the real 49-byte deleting wrapper, conditional sized delete
of `0x110` bytes and the weak vector-deleting alias to that scalar default.
Constructor vtable `0x00570B04` independently establishes all three method
slots. Ghidra's old Concurrency library label for the deleting wrapper is a
false identification. The shared 29-byte noexcept handler and full 36-byte
FuncInfo at `0x005A91B8` are the same physical fold previously reviewed for
[CRT mbstowcs](CRT_MBSTOWCS_SECURE_ORIGIN_REVIEW.md). They add no authored
coverage. The four small helpers retain pending origin classification.

## Independent evidence and validation scope

The complete proof checks 325 destructor instruction heads, all 138 relocation
fields, branch heads, owned padding, generated deletion, vtable weak defaults
and the complete EH record. Separate native readers/writers bind the previous
stage and Pause globals; a separate Ascii reader binds the 392.0 constant.
Existing typed progress, Graphics, clock, scheduler and Session evidence supplies
other external roles. Each whole string payload is located independently.
The helpers are located by full code before their caller fields are admitted.

The eight changed headers select 433 existing units in 113 sources through
captured include closures. Seven new units add one provider, selecting 440
units in 114 sources. One selected Sound enqueue receipt had a pre-existing
precise/strict profile mismatch; it is included in the fresh scoped replay.
All 440 complete canonical comparisons pass in 114 fresh providers. The final
Graphics source also passes its five-unit source-filtered confirmation. Full
Game and Graphics EH/data proofs, all vtable fields and 21 supporting code/data,
dispatch and lifetime checks pass. The two known nonexact rectangle candidates
retain their complete 1,808/1,606-byte contributions and relocation records
after separate builds. The target and 1,040 unaffected canonical objects/receipts
retain their hashes. Native jobs run serially at reduced priority.

Private sources, attested parent/dependency/Pause exports, failed controls,
complete proof in `accept_lifetime.py`, captured scope and replay evidence are
in `.analysis/gpt61-game-controller-lifetime/`. The new canonical object is
`build/gpt61-game-controller-lifetime/Lifetime.obj`; Session and Graphics keep
their existing provider paths.
