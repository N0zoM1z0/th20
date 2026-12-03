# TH20 reconstruction handoff

The active goal is at least 80% origin/boundary review across the candidate
ledger. The latest callable reviews trace [public constructors and resets](ORIGIN_STD_FUNCTION_PUBLIC_LIFETIME_REVIEW.md)
and the [game bodies behind the invoke adapters](ORIGIN_GAME_CALLBACK_PAYLOAD_REVIEW.md).
The [Motion](ORIGIN_MOTION_VALUE_PROTOCOL_REVIEW.md) and [Session](ORIGIN_SESSION_STATE_REVIEW.md)
reviews bind native value and state operations to original game receivers. The
[allocator review](ORIGIN_GAME_ALLOCATOR_TEMPLATE_REVIEW.md) binds typed factories
and lock-slot release paths. The [array lifetime review](ORIGIN_COMPILER_ARRAY_LIFETIME_REVIEW.md)
resolves the shared nonthrowing construction iterator and its fixed-array wrappers.
The [source-location review](ORIGIN_GAME_SOURCE_LOCATIONS_REVIEW.md) verifies
original diagnostic strings and their full owning functions. Original [Session and text](ORIGIN_GAME_SESSION_ASCII_CALLERS_REVIEW.md)
and [animation, sound and game-control](ORIGIN_GAME_DISPLAY_SOUND_CALLERS_REVIEW.md)
receivers establish callers; guarded switch tables are audited with their code.
Prior families and proof paths are indexed in [EVIDENCE_INDEX.md](EVIDENCE_INDEX.md).
No native build input changed; exact replay scope is zero.

The latest canonical work is the
[Player death transition](PLAYER_DEATH_STATE_RECONSTRUCTION.md): twelve authored
roots / 1,591 bytes, including the 663-byte transition and 200-byte Enemy
notification. Fresh locked builds and complete replay pass 775/775 affected
units in 156 providers. All 155 old providers and seven live contexts preserve
complete runtime; the folded 13/39/44-byte notification EH graph keeps its
existing LaserController::draw owner. Evidence is
`.analysis/gpt61-player-death-publication/`: `replay.log`, `contexts.log`,
`canonical-proof.log`, `state-caller-proof.log`, `products-proof.log` and
`accept.log`. The canonical source is src/PlayerDeathProtocol.cpp.

Derive current totals from the ledgers:

```sh
git status --short --branch
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

Read [AGENTS.md](../AGENTS.md). Continue from original receiver flow into
unreviewed game helpers, following the [Enemy/ECL](ORIGIN_ENEMY_ECL_OWNER_REVIEW.md)
and [Player/item](ORIGIN_PLAYER_ITEM_COMBAT_REVIEW.md) reviews. The
[format review](ORIGIN_STL_FORMAT_DIAGNOSTICS_REVIEW.md) now includes the compressed
switch tables and integral-format unwind paths. Trace their remaining buffer
and numeric-conversion callees from those confirmed native roles. Keep mixed
physical aliases pending.
Use `gpt-6.2-sol:` for checkpoints. Native writes, compiler and attested Ghidra
jobs stay serialized at reduced scheduling priority. The [exact backlog](RE_OPEN_BOSS_BACKLOG.md)
remains separate from origin review.

The [Player state frame](PLAYER_STATE4043_NATIVE_FRONTIER.md) remains nonexact.
Its complete 4,072-byte contribution retains all ordinary bytes and relocation
sites. The Shot call at 0x004F83D5 and death call at 0x004F794D now have independent
callee proofs; other data/call identities remain open. Continue with those
bindings or another complete Player owner, without claiming parent exactness
from its children.

The [main Shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) remains
private: 124/126 bound fields and 2,964/2,972 bytes agree. The unresolved fields
are the zero-only callback table at +0x1B7 and origin at +0x21D. Independent
initialize/update/hit bases are 0x00573178, 0x00573200 and 0x00573248. Two equally
matching 268-byte producers put the zero-only symbol at different offsets
(+128/+132); repeating that experiment unchanged cannot choose its identity.
The loader, dispatchers and embedded PE debug groups supply no full table bound.
The beam origin proof depends on the initializer and cannot prove it in return.
A public Vector3 change is not justified by that ambiguity.

## Retained local evidence

Preserve the frozen `.analysis/gpt61-player-death/` inputs, Protocol-private.obj
pair and DirectPhases.cpp/diff.log controls. The
[initializer helper](PLAYER_SHOT_INITIALIZATION_HELPERS.md),
[record](PLAYER_SHOT_RECORD_INITIALIZATION.md),
[position](PLAYER_SHOT_POSITION_INITIALIZATION.md) and
[readonly-owner](PLAYER_SHOT_INITIALIZATION_FRONTIER.md#whole-readonly-contribution-ambiguity)
notes lead to the retained private source, typed prefixes, failed expressions
and object pairs. Keep both readonly producers and the three acquisition
class/struct contexts with class-model.diff. Their input differences still
explain the unresolved native model and compiler behavior.

Keep the original isolated build/gpt61-player-shot-fire/Initialize-private.obj
and build/gpt61-shot-hit/Hit-private.obj, Interfaces-private.obj and
Position-cpp20.obj with their frozen source/header contexts. Preserve the live
Movement, StateFrame and Yellow-Reimu context pairs, plus the open Draw,
particle, Bullet argument-staging and SDK evidence. All retained target/object/
receipt hashes were checked during cleanup.

Closed replay-scope/hash snapshots and one-off publication drivers were
removed. Completed proof logs and reusable native evidence remain.
Independent `accept_*.py` proof scripts are retained; their names alone do not
identify disposable ledger writers. Baseline scope inputs used by independent
Stage/Progress/Card proofs and the original
Shot ABI investigation are retained. Future validation scopes come from current
manifest dependencies and captured includes, rather than deleted historical
inventories. Detailed older checkpoint observations live in focused notes and
[EVIDENCE_INDEX.md](EVIDENCE_INDEX.md).

## Protected inputs and products

Keep all current manifest objects and receipts, including
build/gpt61-player-death-publication/Protocol.obj and the Shot frame, dispatch,
acquisition and callback providers. Claims stays header-only. Private evidence
and products are ignored and are not pushed.

Preserve resources/th20.exe (Japanese v1.00a Steamless, 1,858,560 bytes), SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`,
and its embedded 1.00c observation. Keep ../game_exe/, the game-specific Wine
prefix, isolated Java settings/cache, shared pinned tools and Ghidra project.
No playable whole game has been linked or runtime-validated. Cleanup adds no
reason to repeat native builds or full CI.
