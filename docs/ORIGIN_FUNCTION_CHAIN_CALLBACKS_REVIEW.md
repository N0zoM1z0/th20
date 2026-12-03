# Native FunctionChain callback origins

Twenty-one original callback bridges are game-authored scheduler adapters. Each address is the actual relocated callback argument of one of the four [FunctionChain registration methods](FUNCTION_CHAIN_ALLOCATION_EXACT_RECONSTRUCTION.md). The original caller passes its userdata and an explicit priority before selecting the update or draw queue. The complete 13-byte bridge loads that userdata into ECX, calls the distinct game member, and returns the member's result to the scheduler. No other reference to the admitted bridge entries was found.

Five previously pending registration bodies also have game-authored origin, as do five previously pending terminal members. The latter implement the AsciiInf update, bomb-controller update, key configuration choices, replay update, and stage-clear update. The key configuration and stage-clear bodies retain their guarded four- and six-entry jump tables. The AsciiInf update retains its original cleanup action for the temporary at `EBP-0x38`.

The 31 complete native bodies cover 3,243 bytes, or 3,435 with alignment and tables. Private `.analysis/origin-boundary/function-chain-callbacks/` retains the attested listings, registration operands, terminal-member bindings and full boundary audit. Already reviewed members and original support extents are not counted again. Exact replay scope is zero.
