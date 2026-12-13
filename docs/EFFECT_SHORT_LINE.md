# Short line effects

The native global EffectShortLineEffectInf and EffectShortLineEffect2Inf
callbacks own respectively 20 and 30 two-dimensional points and matching
packed colors, an angle and a timer. Their 91-byte constructors establish
the 0x10C and 0x184-byte layouts and the separately checked array
constructors. Both complete 520-byte updates fade earlier alpha lanes
by 16, append a randomized polar step to the current point and advance
the angle. The second variant divides the random angular delta by eight
instead of one. Both 157-byte draws submit the active prefix.

The configuration members (301 and 303 bytes) initialize the first
point, choose a signed random angle, copy the provided packed color and
fade the latter half of the color array at their respective rates.
They set the position, layer 19 or 5, and clear the animation flag byte.
Both 47-byte factories preserve the native allocation labels.

All ten authored functions match their full ordinary COFF contributions
with independent relocation bindings. The four array constructors
(75 code/80 compared bytes each), shared destructor, scalar deleting
wrappers and both derived RTTI/vtable regions were checked separately.
The two natural allocator instances still lack the original SDL
preclear: 143 bytes compared with the native 156. They are implemented
without exact credit. The shared base class's full native identity is
outside this checkpoint.
