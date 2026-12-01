# LaserController rectangle cancellation

The complete 338-byte method at `0x004C9DB0` traverses the active Laser list
and sums virtual rectangle-cancellation results. It copies the requested
center and dimensions into the controller before traversal, skips state 1,
and calls slot 11 only when Laser flags bit 0 is set. The angle, mode and
final integer argument pass through unchanged. The list iterator retains its
native exception cleanup.

The reviewed consumer at `0x005307E0` is the phase update of
StoneBlueReimu2Inf: its animation handle and interpolated vertical coordinate
occupy +0x38/+0x3C in the 0x40-byte allocation. It invokes Bullet and Laser
rectangle cancellation in that order. This caller and the concrete Laser
virtual implementations establish the gameplay ownership of the controller
method independently of compiler similarity.

The natural C++ body uses the existing typed list, Laser layout and virtual
interface. Locked MSVC 19.44.35211 x86 C++20 with `/Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:precise /sdl /EHsc` reproduces all 338 bytes and thirteen
relocations. The allocation-free iterator cleanup has eight code bytes and
five owned INT3 bytes at `0x005685F0`; its 39-byte handler at `0x005685FD` and
complete 44-byte metadata graph are independently matched. These are shared compiler folds, already
used by accepted cancellation traversals, and add no duplicate physical or
authored credit. The combined cleanup, self-referential metadata and handler
graph identifies the binding independently of the parent field. The parent's
110 instruction heads and all internal branch destinations agree with the
attested listing. Its following fourteen INT3 bytes separate it from the next
function and are outside this code contribution. Other emitted list support
retains the complete code and relocation records of the accepted Laser
radial-cancellation provider.

Evidence is under `.analysis/gpt61-weapon-concrete/`: `blue2-native.asm`,
`blue2-owner.txt`, the attested query logs, `laser-proof.log`, `laser-eh.json`
and `laser-replay.log`. The canonical object/receipt pair is
`build/gpt61-weapon-concrete/LaserRectangle.obj`. The only shared input change
is the nonvirtual declaration in LaserParameters.hpp; its captured include
closure selects 190 prior units in seventy providers. The new provider adds
one unit. Canonical replay passes 191/191 units in 71 fresh providers. All
seventy old providers retain their complete runtime bytes and relocation
roles; the target and 1,238 unaffected canonical files retain their hashes.
The Infinite and Line rectangle-hit frontiers retain their complete
1,606/1,808-byte candidates, 63/73 relocation roles and runtime sections after
fresh builds; both remain nonexact. The other four recorded frontier closures
are unchanged and reuse passing evidence.
