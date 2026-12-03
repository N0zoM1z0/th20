# Animation, effect and renderer value origins

Forty-five native bodies are game-authored. Original callers bind the animation scale, position, color and alpha methods to concrete animation receivers; the Enemy animation command supplies their original value and interpolation arguments. Other bodies update native stage/renderer state, select animation resources, or construct game effect values.

The relocation-backed pool and selection-pulse callbacks are passed with their actual element counts and strides. The Bullet animation callback has a separate original publication edge and reads the signed Bullet type and color fields through its real userdata. The color setter at `0x0049C860` has one real typed call. Seven additional Ghidra references are nonrelocated object displacements whose numeric value happens to equal that function address; independent decoding rejects them as code references.

Complete retained comparisons and original PE decoding cover 2,348 primary bytes. Private `.analysis/origin-boundary/animation-effect-values/` retains 119 caller witnesses and the boundary comparisons. The two mixed color-value aliases, unpartitioned pool lifetime bodies, and base callback destructor without independent source-role evidence remain pending. No exact or mapping credit changed.
