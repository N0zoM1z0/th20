# Line and Infinite shape cancellation

Line and Infinite's polygon, ellipse and star cancellation methods now
reproduce all six complete native contributions: 7,279 bytes, 1,629
instruction heads and 189 independently bound relocations. They use the
existing virtual interfaces; no shared declaration or layout changes.

| Family | Method | Address | Bytes | Heads | Relocations |
| --- | --- | --- | ---: | ---: | ---: |
| Line | Polygon | `0x004CDA40` | 1200 | 269 | 30 |
| Line | Ellipse | `0x004CCE10` | 1207 | 270 | 30 |
| Line | Star | `0x004CF080` | 1225 | 274 | 30 |
| Infinite | Polygon | `0x004CD580` | 1205 | 270 | 33 |
| Infinite | Ellipse | `0x004CC950` | 1212 | 271 | 33 |
| Infinite | Star | `0x004CEBB0` | 1230 | 275 | 33 |

## Sampling and family differences

All six methods retain the argument/cooldown gate, 512-byte mask, two real
Vector3 temporaries and the original materialized base-position snapshot.
They start at half of the 16-pixel interval, construct the first position,
double the step and advance in full intervals. The rectangle predicates
receive the sampled XY, the actual step XY and Laser angle, followed by the
requested shape parameters. The signed step components are not replaced by
absolute dimensions or the Laser's width.

Line includes its terminal sample with `<=`; Infinite uses `<`. Every hit
marks the mask and increments both the hit count and Bullet cancellation
counter. All three original family/type effect selectors remain, including
the redundant signed comparison. Line requests an effect for each hit;
Infinite gates only its effects on the existing 32-pixel screen test. This
differs from Line's circle method, whose effects use every fourth hit.

A full Line hit sets retirement phase one and returns immediately. Partial
Line hits dispatch virtual +0x38. Infinite dispatches +0x38 for every nonzero
hit count, including full hits. The source preserves the distinct behavior.

## Star radius and failed candidates

Both star methods square their first radius in place once, after constructing
the sample step and before entering the loop. The propagated decompiler
expression appeared at the predicate call; the complete instruction listing
shows the earlier multiply and parameter store. The first per-call expression
candidate omitted nine contribution bytes. The maintained source retains the
actual one-time computation and passes its result unchanged to each call.

The first Line polygon/ellipse candidates used a common final if/else and
were six bytes short. The original full-hit return accounts for those bytes.
The native hit/sample counter stores also require their observed declaration
and initialization order. Both counters represent used algorithm state;
there are no added shaping locals or padding.

## Independent evidence and validation scope

The existing exact circle methods independently bind the 16/2 sampling
globals, screen padding, Context/Bullet/Animation accessors and complete
`bullet` literal. The geometry predicates and Vector3 operations have existing
canonical bindings. All PE HIGHLOW fields agree, all branches stay within
their complete native instruction heads, and the original family arrays
identify polygon/ellipse/star at +0x34/+0x3C/+0x40.

The two new providers retain pinned MSVC 19.44.35211 x86 `/Od /Ob0 /GS /Gy
/Zl /arch:SSE2 /fp:precise /sdl /EHsc`. Only these six new units require fresh
builds: two canonical objects under `build/gpt61-linear-cancellation/`, with
their receipts. All six passed complete fresh canonical replay and the
independent instruction/relocation/literal proof against those new objects.
Builds ran serially at reduced scheduling priority. Existing providers have
unchanged executable inputs and require no replay for this checkpoint.

Private listings, source controls, complete relocation proof and replay log
are in `.analysis/gpt61-linear-cancellation/`. The same folder retains bounded
native segment-splitting analysis; the complete methods and parameter-copy/EH
ownership are covered by [the segment note](LASER_LINEAR_SEGMENT_CANCELLATION_EXACT.md).
