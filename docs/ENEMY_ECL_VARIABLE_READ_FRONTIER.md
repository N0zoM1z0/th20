# Enemy ECL variable readers

The 5,102-byte routine at `0x004995D0` is `Enemy::read_float`; the
4,157-byte routine at `0x0049ABC0` is `Enemy::read_integer`. The attested
`EnemyInf` vtable at `0x005703CC` binds them at slots `+0x10` and `+0x08`.
The adjacent write destinations are already maintained as
[`Enemy::float_destination` and `Enemy::integer_destination`](../src/EnemyVariables.cpp).
The readers return floats in x87 `ST(0)` and signed integers in `EAX`.

Both readers add 10,000 to the signed operand and dispatch through an
unsigned `<= 126` bound. Their tables are not interchangeable. The float
reader has 106 non-default entries, and the integer reader has 111. For
example, `-9998` takes a separate early branch in the float reader but
dispatches to the integer default. The shared initial physical order is
`-10000, -9999, -9987, -9878`; these cases consume the live process RNG in
both readers. Do not sort the maintained cases by operand or route integer
reads through the floating-point reader.

| Reader | Body | Alignment and table | Compared extent |
| --- | ---: | --- | ---: |
| Float | 5,102 bytes, 1,117 heads, 184 calls | `66 90`, 127 pointers at `0x0049A9C0` | 5,612 bytes |
| Integer | 4,157 bytes, 951 heads, 179 calls | `0F 1F 00`, 127 pointers at `0x0049BC00` | 4,668 bytes |

All 127 table words have HIGHLOW relocations in each reader. The float body
has 33 HIGHLOW fields and the integer body has 18. The integer body includes
an unreachable jump at `0x0049BAEF` that Ghidra omits from its function
listing. Preserve it when reconciling that case's exit.

The first `-10000` float case masks an unsigned RNG result with `0x7FFFFFFF`
and uses the unsigned-to-float conversion table at `0x0056CDD0`. The integer
case returns the masked word directly. The next two cases call the matching
random float methods and explicitly truncate their results only in the
integer reader. This cluster provides a starting point before the
Enemy/player fields and other cases are reconciled.

Evidence: locked Japanese 1.00a Steamless target; `.analysis/gpt62-enemy-frame/`
contains `callers.tsv`, `variables.tsv` and `variable-extents.log`. There is no
maintained implementation or new exact credit for either reader yet.
