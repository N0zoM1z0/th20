# Game callback bodies behind std::function

Twenty-five complete bodies belong to game-authored callbacks in `AsciiInf::JPrintf`, `EndingMsgInf::Anim`, `MsgInf::Anim` and `StoneEnemyInf::Start`. The original RTTI names the closure types and their enclosing methods. For each body, the original `_Do_call` slot calls the independently reviewed `std::invoke` adapter, whose direct call reaches the game payload. This distinguishes the game body from the library transport and identifies shared callbacks without counting duplicate slots.

The callbacks read their captures and act on game state. For example, `0x004AFF10` follows the captured message object and calls a method on its member at +`0x58`. The 384-byte StoneEnemy callback at `0x00511F00` reads a four-way selector at +`0x2C`; its original four HIGHLOW-backed pointers at `0x00512080` all reach in-body instruction starts. The default branch is also retained. The folded no-op at `0x0040E5E0` remains pending because game and STL slots share it.

Three message callbacks have EH registrations: the Ascii body uses one handler, and the two MsgInf bodies share another. Both complete FuncInfo records lead to a single cleanup action, which destroys the local recursive lock guard at the original target `0x0040B900`. The handler and action extents are separate from the payload's own instructions.

Attested Ghidra instructions and independent PE decoding agree over all 3,298 code bytes and the complete addressed switch. The 3,314-byte contribution total includes the StoneEnemy jump table. Private `.analysis/origin-boundary/game-callable-bodies/` retains the RTTI-to-slot-to-invoke links, the per-body audit and the complete listing. Exact replay scope is zero.
