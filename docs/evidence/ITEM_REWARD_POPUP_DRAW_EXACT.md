# Popup initialization, drawing and native rendering interfaces

The SmallScoreInf popup path now has natural source for initialization, drawing
and its draw callback, extending the [allocation and update reconstruction](ITEM_REWARD_POPUP_RUNTIME_EXACT.md).
The source uses actual Animation, AnimationFile, AsciiInf and Context members.
The three Card Ascii setters and their 797-byte caller use that same AsciiInf
interface; the obsolete NativeCardAsciiDrawView is removed.

| Native address | Operation | Complete bytes |
| --- | --- | ---: |
| `0x00510640` | Popup initialization | 200 |
| `0x00510110` | Popup draw | 1,326 |
| `0x00510820` | Draw callback | 13 |
| `0x004708E0` | Initialize Animation from a file sprite | 56 |
| `0x00470ED0` | Select Animation sprite and UV corners | 379 |
| `0x00506DE0` | Set Animation width | 47 |
| `0x00510850` | Set external position X | 29 |
| `0x00510870` | Set external position Y | 29 |
| `0x00470AD0` | Set Ascii packed color | 25 |
| `0x004B8620` | Set Ascii alignment | 37 |

These ten game-specific functions total 2,141 bytes. The existing three Ascii
setters retain their physical 25-byte heads. Context publication uses its real
`+0x1C` setter, sharing an already-owned 22-byte store without duplicate credit.
The complete 1,326-byte draw includes the unreachable two-byte jump at
`0x00510454` omitted from Ghidra's inferred body.

## Behavior and compiler findings

Initialization copies AsciiInf's animation file, registers update/draw callbacks
**disabled** at priorities 25/51, initializes sprite 289 and selects placement
mode 2 and scale mode 3. It then selects and publishes through the indexed
Context. The existing owner `enable()` activates both nodes later.

Drawing walks thirteen number entries and then five bonus-text entries through
one pointer in the first eighteen-record array. Digit spacing is 8.0 divided
by fractional age during the first eight frames. Signed squared distance from
the player's position selects alpha 128 below distance-squared 4,096 and a
linear ramp up to 256 at exactly 16,384; larger values select 255. The exact
upper boundary therefore wraps to zero when converted to a byte at `set_alpha`.
Preserve that native edge case and the two separate Player getter calls. Sprite bases
289/300/310 follow age thresholds `52/56/60 - remaining * 2`.

Each visible digit uses the existing 97-byte `draw_quad_mode0` at `0x0043F550`,
not the large general draw dispatcher. This is the existing renderer interface
and canonical body. Sprite width comes from SpriteData `+0x4C`, whose file
loader independently establishes horizontal extent.

Bonus text copies Vector3, adds `(192.0f + 32.0f)` to X and 16.0f to Y.
Nonnegative bonuses render `"BONUS %.1f"` with the multiplier promoted to
double, then `"%d"` eleven pixels lower with the signed bonus. Negative bonuses
render `"NO BONUS"`. Color, layer, font and alignment are restored afterward.
The decimal format has repeated byte matches in `.rdata`; its independent
anchor is the unique adjacent `AsciiInf`/`%d` string block at `0x0056F670`,
placing the format at `+12`. The verifier does not derive that address from
the draw function's relocation field.

Under locked x86 MSVC 19.44, returning `apply_sprite`'s actual result naturally
matches the 56-byte file initializer. Discarding it in a void body emits an
extra NOP and produces 57 bytes. Selecting a sprite chains the four UV-corner
assignments, retaining the native array-index lowering. Ascii packed color now
exposes the existing BGRA channel type in a union: direct alpha assignment
matches 25 bytes; taking a separate color address produced 35 bytes.

## Verification and evidence

Private evidence is under `.analysis/gpt61-popup-draw/`: `callees.asm` and
`decimal-format-xrefs.txt` are attested Ghidra exports. The prior complete
popup listing remains in `.analysis/gpt61-popup-runtime/runtime.asm`.
`accept_draw.py` checks all owned code, independent relocation roles, instruction
coverage and PE HIGHLOW fields, plus the migrated Card consumer and setters.
The private comparison passes all ten complete roots.

The shared-header closure selects 1,039 existing units in 321 sources. Ten new
units give 1,049/1,049 passing canonical comparisons from 322 fresh providers.
All heavy jobs ran serially at reduced scheduling priority. Of the old
providers, 264 retain their complete COFF contents except timestamps; 57
changed providers were inspected. Full independent comparisons pass for 54
consumer EH graphs and the complete Game, Graphics and Popup support/vtable
paths. The actual Context setter also compares all 22 bytes; its older handoff
size of 13 was a prose error, while the canonical ledger always recorded 22.

Nine nonexact frontiers retain their complete bytes and relocation roles after
fresh compilation: Line/Infinite rectangle counters, VM, Particle, WeaponStone
phase/progress, general Animation Draw, Ascii text render and submit. Draw's
full 6,300-byte contribution includes its owned tables and all 235 relocation
records. Seven probes were compiled separately; text render/submit reused this
replay's already rebuilt providers. These parents remain nonexact.

The Card/Ascii verifier now follows current manifest object paths and actual
AsciiInf symbols. Its real positive check passes, and bounded in-memory
controls reject a foreign owner and an ordinary-byte change without touching
canonical objects or receipts. The target and 646 unaffected canonical products
retain their hashes.

Logs are `draw-replay.log`, `draw-canonical-proof.log`, `consumer-proof.log`,
`game-proof.log`, `graphics-proof.log`, `lifetime-proof.log`,
`card-verifier-controls.log`, `frontier-recheck.log` and `products-check.log`
under `.analysis/gpt61-popup-draw/`. Product hashes and source selections were
captured there before edits.
