# Enemy ECL opcode 630 — score award and item-reward popup

Opcode 630 awards the VM's integer amount through `Session::add_score`, then
looks up the live Context's popup queue and displays **that amount in white**.
The earlier C++ caller swapped the last two `enqueue` arguments and showed
the negative marker with the amount as its color.

The native 109-byte case begins at `0x0048C24A` (selector 148). Its calls are
`integer_argument(0)`, `Session::add_score`, the Context queue accessor,
`EnemyState::position_ref`, and `ItemRewardPopupQueue::enqueue`. Before the
last call at `0x0048C2AC`, it pushes `-1`, the amount, then the position
pointer. The callee at `0x00510710` checks `[ebp+0xC]` for a negative amount
and loads the color from `[ebp+0x10]`, independently confirming the signature.

The pinned MSVC case in `src/EnemyStateExecuteOpcode.cpp` emits the same
109-byte extent, ordered calls and push sequence. The 255-byte enqueue
method passed strict replay. `scripts/verify-enemy-resource-opcodes-source.py
--object <dispatcher.obj>` checks the PE and COFF evidence. The fixture now
expects the digits of 120 and color `0xFFFFFFFF`; the legacy host suite was
not rerun. The dispatcher remains nonexact.
