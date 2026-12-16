# Enemy ECL opcode dispatcher: strict exact replay

`th20::EnemyState::execute_opcode` at `0x0048C010` matches the locked
Japanese Steamless TH20 target under MSVC 19.44.35211 x86. The canonical
unit `enemy_state_execute_opcode` compares the complete 41,967-byte body
and 43,464-byte contribution, with all 1,644 relocations. Only the
function body receives authored byte credit.

The last register differences came from two manual masks. Opcodes 343
and 1001 assign their actual one- and two-bit fields. That emits the
native OR destination and preserves the scratch-register order in the
subsequent cases. The previous checkpoint had already recovered the
frame by leaving opcode 427's movement conversion in its full expression
and separating the three controller captures in 512. The
[dispatcher frontier](ENEMY_41967_DISPATCH_TABLE_FRONTIER.md) records the
previous source and compiler experiments.

The same object also matches both disjoint owned contributions:

- 237 bytes at `0x0056FE8C`, including the callback pointers, option cells,
  phase strings and mesh diagnostics, after two callback relocations.
- 102 EH code bytes at `0x00569470`, including five alignment bytes, and
  76 EH metadata bytes at `0x005AA704`, after 15 relocations.

Run the focused proof from a fresh locked build:

```sh
nice -n 15 scripts/repo-python scripts/build.py --unit enemy_state_execute_opcode
nice -n 15 scripts/repo-python scripts/verify-enemy-dispatch-owned-extents.py
```

The two configured queued-pair `std::get` units share the root object.
They are library support and receive no additional authored credit.
The `EnemyState.hpp` include closure passed 266 strict comparisons in
67 providers; the Bullet interpreter still matches its code, tables and
owned EH. Private build and comparison logs are under
`.analysis/gpt62-enemy-dispatch/final-register-stage/`.
