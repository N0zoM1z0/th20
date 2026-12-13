# Game lambda conversion invokers

Six complete native compiler-generated noncapturing lambda invokers are
identified by their original callback-address fields and the concrete MSVC
invoker symbols in the receipt-verified actual game objects. Each 20-byte
contribution independently binds its sole REL32 to the already accepted
lambda call operator. All 120 bytes match; the physical Yellow callback
alias is counted once. No generated thunk is promoted to authored credit.

| Entry | Native call operator | Original callback owner |
| --- | --- | --- |
| 0x00511640 | 0x00511ED0 | stone_attack_initialize |
| 0x0051D170 | 0x0051E0E0 | title_create_background_mesh |
| 0x00531050 | 0x00531150 | green_first_start_phase |
| 0x005315A0 | 0x005316C0 | green_reimu2_start_phase |
| 0x00531C10 | 0x00531D30 | green_marisa2_start_phase |
| 0x00534E30 | 0x00534F10 | yellow_reimu_start_phase |

The shared 26-byte capture constructors are not decided by this pass:
one has different compiler store order and the other also has game-record
constructor aliases. No source or match-unit input changes; no cold replay.
Private audit: .analysis/gptweb-origin-99/lambda-invokers.json.
