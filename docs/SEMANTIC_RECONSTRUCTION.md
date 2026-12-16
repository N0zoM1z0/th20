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
focused semantic evidence: [child traversal](evidence/ANIMATION_CHILDREN_RECONSTRUCTION.md),
[binding](evidence/ANIMATION_BINDING_RECONSTRUCTION.md),
[frame updates](evidence/ANIMATION_UPDATE_RECONSTRUCTION.md),
[geometry](evidence/ANIMATION_GEOMETRY_RECONSTRUCTION.md),
[operands](evidence/ANIMATION_OPERAND_RECONSTRUCTION.md) and the Animation
[mode byte](evidence/ANIMATION_MODE_BYTE_498_SEMANTICS.md),
[retirement state](evidence/ANIMATION_RETIREMENT_STATE_570_SEMANTICS.md),
[scale mode](evidence/ANIMATION_SCALE_MODE_4A4_SEMANTICS.md) and
[viewport placement](evidence/ANIMATION_VIEWPORT_PLACEMENT_MODE_4A3_SEMANTICS.md) notes.
## Select work

    scripts/repo-python scripts/report-semantic-debt.py
    scripts/repo-python scripts/report-semantic-debt.py --category link-binding --details

The report is a work selector, not a completion metric. Its categories are
offset-named members (including Ghidra `local_XX` and `unread_XX` names),
other identifiers ending in an offset or size, address-named identifiers,
`Native*View` overlays, other `Native*`/`native_*` names, constant byte
offsets, numeric address casts and the names the game link still binds by
address (`build/game/bindings.json`). A decimal index is not an offset
(`draw_renderer_group_10` draws renderer group 10), but once its domain has
names the name replaces the number (`draw_screen_fan`, not `draw_strip_mode11`).
Digits that are part of the meaning stay: `Vector2`, `Matrix4`, `Cp932`, and
ZUN's own `StoneYellowReimu2Inf` or `EffectShortLineEffect3Inf`.
Baseline at the start of the phase (2026-12-15): 6,069 offset-named member
uses, 3,350 address-named uses, 628 overlay uses, 150 constant byte offsets
and 180 link-time bindings. Since the end of that day every category, link-time
aliases included, is zero (see [RE_HANDOFF.md](RE_HANDOFF.md)).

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
such as `unread_counter` is a valid result when that is all the target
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

`scripts/semantic/` holds the batch tools:
- `verify_graph.sh` rebuilds stale objects in parallel, links, compares every
  unit and runs the PI verifier; `recheck_units.py` rebuilds and compares a
  list of units.
- `apply_names.py TSV...` applies class-scoped member renames, and
  `fix_member_errors.py` finishes them from compiler errors, following base
  classes. `check_shadowing.py` lists uses a local or parameter of the new
  name may capture; write `this->` there or rename the local.
- `rename_words.py` renames distinctive identifiers in sources and ledgers;
  `rename_classes.py OLD=NEW` renames classes including decorated names;
  `rename_constants.py` moves named float constants into `th20::constants`.
- `name_raw_offsets.py MAP FILE...` replaces `this + 0x...` accesses by the
  member, keeping the access type with `reinterpret_cast<T&>` when it
  differs from the member's.
- `fold_view.py VIEW=OWNER` moves a view's methods into its owner;
  `remove_header.py` deletes a header that no longer declares anything.
- `rename_files.py` renames sources and their references;
  `sync_anon_hashes.py` updates anonymous-namespace hashes in the ledgers.
- `check_comment_only.py [REV]` confirms an edit changed only comments.
- `apply_protocols.py` writes the protocol headers (`src/*Protocol.hpp`)
  from the domain tables (`docs/semantic-name-proposals/protocol-*.tsv`),
  rewrites the numeric case labels of the switches in `dispatchers*.tsv` and
  the values written to or compared with a switched variable in the same
  function, and gives each source the headers of the domains it names.
  `--check` fails when a header or include is stale, a planned switch or its
  variable still uses a number, or another switch with numeric labels is
  neither planned nor listed in `keep-*.tsv`.
- `check_unread_names.py` fails when an `unread_*`/`unused_*` name is read.
- The same tool names flag bits: `flags-*.tsv` (domain, bit, width, name)
  becomes a mask and a `_bit` position per name, and `flag-targets-*.tsv`
  lists the flag words whose masks it rewrites (`|=`, `&= ~`, `&`, `^=`, `=`,
  `==`, `(w >> N) & K`, and both arms of `w |= c ? M : N`); a `mask` row names
  a combination (`input_button::system_buttons`). `arguments-*.tsv` names
  literal call arguments (input masks, priorities, screen effects).
- `name_d3d_states.py` writes Direct3D render, sampler and texture-stage
  states, their values and FVF codes with the pinned SDK's names
  (`D3DRS_SRCBLEND, D3DBLEND_SRCALPHA`); `--check` fails on a number.
- `split_bit_placeholders.py SPEC` splits a filler bit-field (`middle:6`) into
  the flag domain's names, with anonymous `: N` padding for the gaps.
- `member_offsets.py HEADER CLASS` prints compiler member offsets;
  `include_closure.py` and `replay_sources.py` replay a header's closure.

`scripts/rename-symbols.py` renames or moves single symbols in the ledgers.
`scripts/final-check.py` runs the debt report with `--fail`, the protocol
check and the unread-name check, so a regression stops a checkpoint.

## Protocol domains

A numeric value that a script, file or service interprets is a protocol
domain: ECL, ANM, STD and MSG opcodes and variables, draw, blend and easing
modes, scene, sound-effect and display-mode ids, and the selectors and states
that drive menus, items, lasers and stones. Each domain is a table row set
(`domain  value  name  evidence`) named from the handler, and an unscoped
enum in its own namespace in the subsystem's protocol header
(`EclProtocol.hpp`, `AnimationProtocol.hpp`, `MenuProtocol.hpp`, ...).
Dispatchers switch on the raw value with named labels
(`case ecl_opcode::wait_frames:`); a label converts to the switch
condition's type, so the generated code is the same. Keep the headers per
subsystem: one header holding every domain made the dispatcher translation
units large enough that MSVC ordered the string literals of
`StageClear.cpp` differently, which moved a literal the original packs.
A switch whose values are plain indices or a random pick stays numeric and
is listed in a `keep-*.tsv` file with the reason.

Flag words are protocol too. A bit that code sets or tests has a name in its
flag domain and, where the word has a bit-field view, a field of the same
name; bits nothing uses are anonymous padding (`std::uint32_t : 25;`), never a
filler name such as `upper` or `reserved`. Masks keep their expression shape
(`flags &= ~bullet_flag::frozen`), so the generated code does not change.

## Batch record

Append to [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md):

    ### Owner / field family - YYYY-MM-DD
    Question: the one question the batch answers
    Observed: addresses, widths, producers, consumers, transitions
    Names: chosen names, the rung each reaches, unknowns kept
    Layout: assertions added
    Oracles: replay scope and result; link/PI/trace when applicable
