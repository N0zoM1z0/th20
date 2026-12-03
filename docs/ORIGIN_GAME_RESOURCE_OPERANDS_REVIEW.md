# Original game resource and product operands

Nineteen native bodies have game-authored origin established by their original resource or product operands. The `th20 App` wide literal creates the application's mutex through `CreateMutexW`; `th20.cfg` is passed into the two configuration paths. The AsciiInf initializer chooses one of three original `ascii*.anm` pointers, saves it to a common local, then passes it with the animation pool receiver to the [original file loader](ANIMATION_FILE_FIND_OR_LOAD182_STRICT_EXACT.md). The other admitted bodies load or select game resources for the HUD, help, title, replay, ending and player shot paths, or issue original animation and script diagnostics.

The ending body at `0x0049F3D0` retains both guarded jump tables, with eighteen and four relocated slots respectively. Eight bodies also have C++ EH registrations. Their linked handlers and complete unwind maps retain the original destruction destinations; neither the tables nor the unwind helpers add candidate credit.

Attested listings and independent PE decoding cover 13,168 primary bytes and 202 bytes of tables and alignment. The private audit under `.analysis/origin-boundary/game-resource-operands/` records the 29 native operand/call witnesses and the complete boundary checks. Exact replay scope is zero.
