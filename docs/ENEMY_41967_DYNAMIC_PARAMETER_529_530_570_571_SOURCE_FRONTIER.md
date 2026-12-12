# CORE/RECON-1199 — indexed ECL parameter copy cases 529 / 530 / 570 / 571

The four indexed parameter-copy cases now live in
`src/EnemyStateExecuteOpcode.cpp`, using the existing `EnemyState`/`Enemy`/
`EclRuntime` source and destination accessors. All 24 secondary dispatch
pointers compare equal after binding both sides' case heads by operand
index. See the [dispatcher frontier](ENEMY_41967_DISPATCH_TABLE_FRONTIER.md#inline-dynamic-scalar-selectors-529530570571).

These are inline cases, not standalone native functions. The original 41,967B
parent remains incomplete and NONEXACT, with no parent byte credit or new
function match unit.

## Original dispatch and bounded CFG evidence

The original selector bytes and 174-entry absolute case pointers are decoded
from the locked PE's 704-byte selector at `0x004966B8` and pointer table at
`0x00496400`. Each bounded body ends at the next distinct original case head.

| Opcode | Selector | Original case | Bytes | x86 heads | Direct E8 targets in order |
| ---: | ---: | ---: | ---: | ---: | --- |
| 529 | 78 | `0x00491F46` | 212 | 47 | `0x004AB080`, `0x004AA9E0` × 4 |
| 530 | 79 | `0x0049201A` | 231 | 47 | `0x004AAFB0`, `0x004AA980` × 4 |
| 570 | 115 | `0x00492101` | 392 | 87 | `0x004AB080`, `0x004AA9E0` × 8 |
| 571 | 116 | `0x00492289` | 427 | 87 | `0x004AAFB0`, `0x004AA980` × 8 |

Combined scope: **1,262 original bytes, 268 x86 instruction heads and 48
ordered direct E8 calls**. The focused verifier checks all four selector bytes,
case pointers, extents, instruction boundaries and full ordered call maps.

## Recovered source behavior

- **529** copies one of integer operands 1–4 to the writable integer
  destination encoded by operand 0. `state.field_50` selects the source
  operand; values 0, 1, 2 select operands 1, 2, 3, and value 3/default selects
  operand 4.
- **530** is the corresponding float copy, with the same four-way selection.
- **570** is the eight-way integer copy. `field_50` values 0–6 select operands
  1–7 and 7/default selects operand 8.
- **571** is the corresponding eight-way float copy.

Every branch retains its own source read followed by its own destination
resolution/write. The destination is not cached across branches or replaced
with a direct field assignment: operand 0's ECL reference bit and negative
manager-variable encoding are passed through the existing
`EnemyState::integer_argument_destination` / `float_argument_destination`
forwarding boundary to the real `Enemy::integer_destination` /
`float_destination` mappings.

## Focused verification

The pinned dispatcher object retains all 48 ordered calls, the four
unsigned selection guards, and the typed stores. The current focused
proof is `.analysis/gpt62-enemy-dispatch/card-dynamic-stage/check-dynamic-tables.py`.
The older host test exercised all in-range selectors through live ECL
reference packets; it is not the native comparison.
