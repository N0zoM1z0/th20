# TH20 reconstruction handoff

The current task is to review at least 80% of the tracked origin/boundary
candidates. The [static-lifetime review](ORIGIN_LINKER_STATIC_LIFETIME_REVIEW.md)
closes `.CRT$XCU` and its exit invokers. The [erased-callable review](ORIGIN_STD_FUNCTION_VIRTUAL_REVIEW.md)
closes the RTTI-backed STL slots except the mixed-origin `0x00414B50` return;
the [support review](ORIGIN_STD_FUNCTION_SUPPORT_REVIEW.md) follows those slots
into concrete constructors, invoke adapters and guarded allocations.
The [deleting-wrapper review](ORIGIN_SCALAR_DELETING_WRAPPERS_REVIEW.md) closes
86 compiler-generated wrappers. The [PlayerRecord review](ORIGIN_PLAYER_RECORD_LOAD_FIELDS_REVIEW.md)
closes the record-specific load and progression functions. The [stone vtable review](ORIGIN_WEAPON_STONE_VTABLE_REVIEW.md)
resolves game methods and two owned jump tables. The [UCRT input review](ORIGIN_UCRT_FORMATTED_INPUT_REVIEW.md)
binds conversion contributions, the [output review](ORIGIN_UCRT_FORMATTED_OUTPUT_REVIEW.md)
binds secure formatting, and the [locale review](ORIGIN_UCRT_LOCALE_SELECTION_REVIEW.md)
binds modern and downlevel qualification helpers. The [interpolation review](ORIGIN_INTERPOLATION_LIFECYCLE_REVIEW.md)
closes typed game construction and configuration methods. The [glyph storage review](ORIGIN_GLYPH_STL_STORAGE_REVIEW.md)
binds PMR and `std::function` operations. The [TaskInf review](ORIGIN_TASK_CLASS_LIFETIME_REVIEW.md)
and [sprite effect review](ORIGIN_SPRITE_EFFECT_CLASS_REVIEW.md) resolve derived
lifetimes and virtual methods. Folded controls stay pending. No native input
changed; exact replay scope is zero.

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

Read [AGENTS.md](../AGENTS.md). Continue with positively identified native
families. The remaining RTTI-backed lifetimes, documented Motion/geometry
callers, and onexit/vector-lifetime dependencies are leads. Use `gpt-6.2-sol:` for this session's
checkpoints. Native writes, compiler and attested Ghidra jobs stay serialized
at reduced scheduling priority. The [exact backlog](RE_OPEN_BOSS_BACKLOG.md)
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
