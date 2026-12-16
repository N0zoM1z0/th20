# Process static initialization and exit callbacks

The locked TH20 image contains 29 C++ initialization entries in `.CRT$XCU` and 12 exit callbacks registered by those entries. These 41 bodies are compiler-generated static-lifetime support, not standalone game-authored functions. The game objects and their constructor/destructor bodies are separate owners. The classification follows the initializer slots and callback registration operands, not the addresses' proximity to startup code.

## Linker records and complete boundaries

The PE debug directory's GCTL contribution list places `.CRT$XCU` at `0x0056C3A0..0x0056C413`. Every four-byte slot has an original HIGHLOW fixup and names a distinct `.text$di` entry. The 12 `atexit` calls push individual HIGHLOW-backed operands pointing into `.text$yd`; a full `libcmt.lib(utility.obj)` `_atexit` body independently identifies the 21-byte registration wrapper at `0x005429D9`, whose one REL32 reaches the matching 46-byte `__onexit` body. Registration is not itself destruction. The startup and exit invokers use the same receivers except the registration-only head at `0x004011F0`, whose exit invoker uses the already initialized `.data` receiver at `0x005AEFE4`.

All 5,692 instructions (40,649 bytes) in the 41 primary and callback bodies agree between the attested Ghidra listing and independent locked-PE decode. Each body is straight-line through RET, and all 4,134 HIGHLOW fields land on decoded operands. The native inter-entry bytes in the reviewed intervals are INT3 padding, not owned instructions. The nearby `.CRT$XCC`/`.CRT$XCL` entries and their callbacks were [reviewed separately](CRT_GLOBAL_RETIREMENT_ORIGIN_REVIEW.md).

| `.CRT$XCU` slot | Initializer | Exit callback | Native role |
| --- | --- | --- | --- |
| `0x0056C3A0` | `0x00401000` | `0x0056B360` | 72-byte static object; preclear and construct |
| `0x0056C3A4` | `0x00401030` | `0x0056B370` | 16-byte rectangle static; preclear and construct |
| `0x0056C3A8` | `0x00401060` | `0x0056B380` | 12-byte static object; preclear and construct |
| `0x0056C3AC` | `0x00401090` | — | 8,504-byte static object; preclear and construct |
| `0x0056C3B0` | `0x004010B0` | — | Four input button states at `0x005B88B0` |
| `0x0056C3B4` | `0x004010D0` | — | Four input button states at `0x005B93B0` |
| `0x0056C3B8` | `0x004010F0` | — | Input bindings |
| `0x0056C3BC` | `0x00401120` | — | GameRandom stream 0 |
| `0x0056C3C0` | `0x00401100` | — | GameRandom stream 1 |
| `0x0056C3C4` | `0x00401160` | — | GameRandom stream 2 |
| `0x0056C3C8` | `0x00401140` | — | GameRandom stream 3 |
| `0x0056C3CC` | `0x00401180` | — | Session construction; matches the independently emitted `??__Esession@th20@@YAXXZ` |
| `0x0056C3D0` | `0x00401190` | `0x0056B390` | ScreenInf |
| `0x0056C3D4` | `0x004011C0` | `0x0056B3A0` | 22,504-byte static object; preclear and construct |
| `0x0056C3D8` | `0x00401240` | — | LockRegistry construction |
| `0x0056C3DC` | `0x00401210` | `0x0056B3C0` | 32-byte static object; preclear and construct |
| `0x0056C3E0` | `0x004011F0` | `0x0056B3B0` | Exit registration only |
| `0x0056C3E4` | `0x00401280` | — | Materialize the 50-entry bullet style table |
| `0x0056C3E8` | `0x0040A990` | `0x0056B3D0` | 12-byte static object; preclear and construct |
| `0x0056C3EC` | `0x0040A9C0` | `0x0056B3E0` | Worker construction |
| `0x0056C3F0` | `0x0040A9F0` | — | Initialize one float from a scalar divide |
| `0x0056C3F4` | `0x0040AA10` | `0x0056B3F0` | Graphics construction |
| `0x0056C3F8` | `0x0040AA40` | `0x0056B400` | Fifty 28-byte PMR strings; reverse destruction |
| `0x0056C3FC` | `0x0040AE40` | — | AnimationHandle construction |
| `0x0056C400` | `0x0040AE50` | — | Four-handle aggregate at `0x005C6974` |
| `0x0056C404` | `0x0040AE60` | — | Four-handle aggregate at `0x005C6998` |
| `0x0056C408` | `0x0040AE70` | — | Four-handle aggregate at `0x005C69BC` |
| `0x0056C40C` | `0x0040AE80` | — | Four-handle aggregate at `0x005C69E0` |
| `0x0056C410` | `0x0040AE90` | `0x0056B430` | Twenty 16-byte rectangles; EH vector construction and reverse destruction |

The [Session object](EXACT_SESSION_RECONSTRUCTION.md) independently has the `.CRT$XCU` relocation to the complete 16-byte compiler-generated routine. The [style-table review](REFERENCE_BULLET_LASER_DAMAGE_REVIEW.md#style-data-and-original-storage) independently accounts for the 38,669-byte initializer's output and all twenty memset calls. The table values are game data; the unrolled stores belong to its dynamic initializer.

The game RNG slots demonstrate why ordering must come from the table: address order is 1, 0, 3, 2; `.CRT$XCU` invokes them in 0, 1, 2, 3 order. Ghidra's shared_ptr exit label at `0x0056B370` is not the static object's identity: the matching registration is for the rectangle receiver. `0x00539D60` is the same destruction target passed to the rectangle vector helper; its possible folding with other destruction roles is not resolved here.

## Exceptional initialization

The PMR array head at `0x0040AA40` has a separate 29-byte cookie-checking handler at `0x0056A02F`, which dispatches to `__CxxFrameHandler3` with `FuncInfo` at `0x005AAF1C`. The complete 49-entry unwind map at `0x005AAF40` points to ten-byte actions at `0x00569E40..0x0056A029`. Each takes the same receiver as its corresponding constructor and tail-jumps to `0x00449240`. The initializer stores states 0 through 48 after the first 49 successful calls; after the 50th it resets to -1 and registers the whole-array exit callback. The handler, actions, and metadata are linked support extents, not part of the 1,018-byte primary span or new standalone reviewed roots. The rectangle vector path instead passes both callbacks explicitly to the shared CRT vector helper; its cleanup is not embedded in `.text$di`.

Private evidence is under `.analysis/origin-boundary/linker-lifecycle/`: `native.log`, `native.txt`, `review.py`, and `reviewed.json` (slots, direct calls, HIGHLOW sites, and unwind graph). Exact replay scope is zero: only origin/annotation ledgers and documentation/progress change; existing source mappings and match acceptance remain as they were.
