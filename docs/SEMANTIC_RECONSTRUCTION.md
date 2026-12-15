# Semantic reconstruction

> Current workflow: follow the **Highest priority** section in `AGENTS.md`.
> Prefer affected exact comparisons and useful Markdown knowledge. Ordinary
> notes do not require full CI, native replay or document-hash/pin refreshes.

Semantic reconstruction replaces layout-shaped source (offset-named members,
address-named functions and globals, overlay views and link-time bindings)
with evidence-backed C++, while keeping every exact unit byte-identical and the
linked game behaving like the original. The method follows TH08's
[semantic playbook](../../../th08-reconstruction/th08/docs/SEMANTIC_PLAYBOOK.md);
TH20 names, layouts and protocols are established from TH20 evidence only.
Accepted batches are recorded in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md).

Use one canonical owner declaration for each production type and one
maintained semantic body. Recover field widths, offsets, signedness, lifetimes,
pointer ownership, state transitions and protocols from target-local producers
and independent consumers. Use the pinned compiler for ABI-visible layout,
calling convention, vtable, RTTI, EH and aggregate-return questions; use a
temporary probe under `.analysis/` only for a specific native question. The
historical portable semantic suite is retired (see [retained tests](../tests/README.md)).

No `TH20_MATCH_EXACT` or `DIFFBUILD` source-body/layout branches are permitted
under `src/`. Do not introduce inert locals, fake returns, arbitrary padding,
assembly (beyond the x87 exception in `AGENTS.md`), target byte arrays or
incorrect declarations to force an oracle. If a clean shared source cannot
explain emission, record the disagreement as an open hypothesis.

Byte identity alone does not prove a proposed name or meaning, and runtime
behavior alone does not prove exactness. Record observed facts, compiler
observations, corroboration, inferences and unknowns separately. Earlier
focused semantic evidence: [child traversal](ANIMATION_CHILDREN_RECONSTRUCTION.md),
[binding](ANIMATION_BINDING_RECONSTRUCTION.md),
[frame updates](ANIMATION_UPDATE_RECONSTRUCTION.md),
[geometry](ANIMATION_GEOMETRY_RECONSTRUCTION.md),
[operands](ANIMATION_OPERAND_RECONSTRUCTION.md) and the Animation
[mode byte](ANIMATION_MODE_BYTE_498_SEMANTICS.md),
[retirement state](ANIMATION_RETIREMENT_STATE_570_SEMANTICS.md),
[scale mode](ANIMATION_SCALE_MODE_4A4_SEMANTICS.md) and
[viewport placement](ANIMATION_VIEWPORT_PLACEMENT_MODE_4A3_SEMANTICS.md) notes.
## Select work

    scripts/repo-python scripts/report-semantic-debt.py
    scripts/repo-python scripts/report-semantic-debt.py --category link-binding --details

The report is a work selector, not a completion metric. Its categories are
offset-named members, address-named identifiers, `Native*View` overlays,
constant byte offsets, numeric address casts and the names the game link still
binds by address (`build/game/bindings.json`). For current numbers run the
report; [RE_HANDOFF.md](RE_HANDOFF.md) records them at each handoff. Baseline
at the start of the phase (2026-12-15): 6,069
offset-named member uses (476 distinct names), 3,350 address-named uses (492
distinct), 628 overlay uses (65 types), 150 constant byte offsets, no numeric
address casts and 180 link-time bindings.

Start each batch from one question about one owner: who owns this storage,
what state transition a field takes part in, which values form one protocol,
or whether several views are the same record. Stop and split the batch when it
reaches another manager.

Priorities, in order:

1. **Ownership closure.** Link-time member views and same-address aliases mean
   the sources do not yet say that two names are one object. Replace each view
   by its real owner, or define the function the alias stands for.
2. **Overlay views.** Replace a `Native*View` by its real owner type once the
   owner is established.
3. **Address-named identifiers.** Rename when producers and consumers support a
   role; keep the address in the declaration comment.
4. **Offset-named members.** Work one owner and field family at a time.
5. **Protocols.** Inventory opcode, selector, flag, callback-reason and
   resource-ID domains with their owners.

## Evidence and naming

Record, for each name: identity (address, symbol, units, source owner),
representation (offset, width, signedness, packing), producers, consumers,
transitions (initial value, domain, reset, lifetime) and the remaining
unknowns. Name only to the strongest supported rung: physical fact, lifecycle
fact, structural role, behavioral role, presentation identity. A neutral name
such as `unread_value_57d8` is a valid result when that is all the target
proves. Adjacent-title names are hypotheses until TH20 dataflow confirms them.

Keep storage, semantic, emission and build ownership separate. Address a field
through its real aggregate; a consumer outside the owner's class uses the
owning global (`process_sound.music_level`), which emits the same absolute
access as the former separate global.

## Source rules

- Preserve the x86 ABI, offsets, widths, signedness, packing, class size,
  construction order, translation-unit ownership and expression shapes that
  code generation depends on.
- Pin relied-on layout facts with `static_assert(offsetof(...))`.
- Keep wire formats, bytecode and tagged records byte-oriented where byte
  addressing is their true representation.
- Do not trade an exact unit for a nicer spelling; when two spellings emit the
  same bytes, prefer the one that states the meaning.

## Acceptance

| Change | Exact oracle | Whole-game oracle |
| --- | --- | --- |
| Private rename or expression in one source | Replay that source's units. | Not needed. |
| Shared header, layout or member type | Replay the header's include closure. | Relink; `verify-game-pi.py`. |
| Storage owner, view or alias removal | Replay the closure and every manifest relocation renamed. | Relink; `verify-game-pi.py`; demo or replay trace when behavior can change. |
| Rename of a widely used class, method or member | `scripts/semantic/verify_graph.sh`: rebuild stale objects, compare all units. | Included (link and PI). |

Manifest relocations that named a removed view move to the owning symbol and
its base address; the object's addend carries the member offset. Exact credit
and the replay comparison (see [REPLAY_TESTING.md](REPLAY_TESTING.md)) remain
the acceptance evidence; a name is supported by its evidence record.

## Tools

`scripts/semantic/` holds the batch tools used so far:
- `verify_graph.sh` rebuilds stale objects in parallel, links, compares every
  unit and runs the PI verifier.
- `compare_all_units.py` and `recheck_units.py` compare units, rebuilding
  stale objects when needed.
- `fold_view.py VIEW=OWNER` moves a view's methods into its owner, removes the
  casts and renames the ledgers.
- `rename_classes.py OLD=NEW` renames classes in sources and decorated names.
- `apply_names.py TSV...` applies class-scoped member renames, and
  `fix_member_errors.py` finishes them from compiler errors.
- `sync_names.py LOG PATTERN` copies compiler-emitted spellings of renamed
  decorated names into the manifest.
- `drop_address_suffix.py` drops free address suffixes.
- `literalize_constants.py` replaces named pooled constants with literals
  file by file, keeping only exact results.
- `member_offsets.py HEADER CLASS` prints compiler member offsets.
- `include_closure.py` and `replay_sources.py` select and replay a header's
  include closure.

`scripts/rename-symbols.py` renames or moves single symbols in the ledgers.

## Batch record

Append to [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md):

    ### Owner / field family - YYYY-MM-DD
    Question: the one question the batch answers
    Observed: addresses, widths, producers, consumers, transitions
    Names: chosen names, the rung each reaches, unknowns kept
    Layout: assertions added
    Oracles: replay scope and result; link/PI/trace when applicable
