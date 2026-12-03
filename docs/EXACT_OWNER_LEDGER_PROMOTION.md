# Promotion of canonical-exact units with authored origins

584 configured units already replayed exactly but had no authored exact credit.
They now carry that credit (38,981 bytes). No source, profile or object changed;
this checkpoint only reconciles the ledgers with existing canonical evidence.

## Why they were left out

`scripts/validate-tracking.py` grants exact credit only when a function's origin
is `authored` and its `functions.csv` owner is `authored`. The units were built
and replayed while their physical origin was still unknown, so their owner stayed
`unknown`. Later origin batches settled each body as game code in
`config/function-origins.csv`. Those batches deliberately did not touch owner labels or
`config/matches.csv`, so nothing promoted the units afterwards. Sixteen of them,
including the 1,119-byte `StageResourceOwner::draw_objects_for_layer` and the
five `Interpolation<FogValue>` setters, also had no `reccmp-functions.csv` mapping.

## Selection rule

A unit was promoted when all of the following held:

- it is configured in `config/match-units.toml` with one function and a
  `target_address`, and no other unit names that address;
- its physical origin is `authored` and the address has no existing exact row;
- its size equals the inventory size;
- `compare-coff-function.py --unit` reports exact with a current receipt.

Template, forwarding and folded-getter bodies are included only because the
origin review established their physical origin. One unit exists per address,
so no physical byte is counted twice. Exact credit does not establish the
original name or translation unit of these bodies.

## Evidence

On 2026-12-03, `replay-exact-units.py --list-stale-sources` reported no stale
receipt. `compare-coff-function.py --unit` then passed for each promoted unit, and
for the 141 review units listed below. Sixteen of the promoted units compare
additional owned bytes through `compare_size`, for example EH tails on
constructors and destructors. They pass on their full compared extent. No source
changed, so no other unit was in scope.

Each new `matches.csv` row carries the tag `CLAUDE/LEDGER-01` and names the
origin review that settled the body.

## Still pending

141 configured units in the `review` origin set (8,014 bytes) also replay
exactly. Each one gets credit when an origin review classifies its body as
authored. The same selection rule then applies.
