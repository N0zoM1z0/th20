# Item reward helpers

All four helpers called by the [Item frame update](ITEM_INF_UPDATE_MAIN_RECONSTRUCTION.md)
match in [`src/ItemRewardHelpers.cpp`](../../src/ItemRewardHelpers.cpp).

| Native entry | Helper | Exact body | Relocations |
| --- | --- | ---: | ---: |
| `0x004C47C0` | `item_award_life_reward` | 307 bytes | 20 |
| `0x004C4960` | `item_award_reward_type_1` | 453 bytes | 20 |
| `0x004C4B90` | `item_award_reward_type_0` | 523 bytes | 28 |
| `0x004C4DA0` | `item_award_reward_type_2` | 346 bytes | 22 |

Types 0 and 1 use different rounding in the distance falloff. Type 0
truncates the player Y and the motion threshold separately, then subtracts
the integers. Type 1 subtracts the motion threshold from the item Y in
floating point and truncates the difference. Both express the two
`amount * 9 / 10` terms directly rather than spilling named intermediates.
Type 0 keeps both live `clamped_field_40()` calls, which also update the
PlayerRecord. The original compiler carries these integer results across
the threshold getter in ESI/EDI and, for type 0, preserves the truncated
player Y in EBX. Keeping the threshold-crossing result for the life-progress
update reproduces its stored-zero test.

The type-2 path uses the Item's Context for PlayerRecord and player reads,
and publishes the popup through that same Context's queue. The life reward
uses the primary PlayerRecord and animation owner. Neither path changed in
the type-0/type-1 checkpoint.

Scoped evidence: `.analysis/gpt62-item-update/rewards/native.tsv`,
`maintained.log` and `scoped-replay.log`. One locked-compiler provider was
rebuilt. All four contributions were compared and its receipt was
re-attested; the calling Item dispatcher and its EH were rechecked without
rebuilding it. The two new helpers have no disjoint EH or owned tables.
