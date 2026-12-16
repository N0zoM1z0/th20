# Member-name proposals

Six read-only reviews, one per subsystem, proposed names for offset-named
members (`field_24`, `value_7e`, ...) and for accessors with offsets in
their names. Each `*.tsv` has the columns

    class  old  new  rung  evidence

`rung` follows the naming ladder in
[SEMANTIC_RECONSTRUCTION.md](../SEMANTIC_RECONSTRUCTION.md#evidence-and-naming).
`evidence` cites a producer or consumer as `src/file:line` with a short reason.
The line numbers refer to commit `5288bd79`.

These are proposals, not accepted names. Apply them with
`scripts/semantic/apply_names.py` and `scripts/semantic/fix_member_errors.py`,
then verify the batch. The first attempt and its remaining compile errors
are described in [RE_HANDOFF.md](../RE_HANDOFF.md#next-work-in-order).

Points the reviewers flagged:
- `LaserDataInf::speed` holds the width; `field_7c` is the speed. Rename
  `speed` to `width` before `field_7c` to `speed`.
- `PlayerTable::field_1fc` (`chapter`) rests partly on other titles'
  numbering.
- Rows naming a field `unread_*` mean nothing in the reconstructed source
  reads it.

Rounds 2 and 3 (`round2-*.tsv`, `round3-*.tsv`) were applied on
2026-12-15; see [SEMANTIC_HISTORY.md](../SEMANTIC_HISTORY.md). Their line
numbers refer to the working tree before that batch.
