# Game default policies and mechanical member lifetimes

Thirteen previously pending bodies have original game owner references
and complete strict canonical comparisons. Eight implement actual game
initialization or operation policy, distinct from purely mechanical
member construction. The three bitfield constructors deliberately preserve
reserved bits; the stage and orb constructors initialize concrete VM and
gameplay state; EffectRequest sets the native unused-type sentinel -1.
These are author-selected defaults, irrespective of whether the original
source spelled them in a member initializer list or in-class defaults.
The matrix and fixed-size text wrappers implement explicit operations.

The other five contributions only construct or destroy members and base
classes, with original vptrs, fixed-array iterator and EH behavior where
applicable. They are compiler support, not separate game algorithms. The
exact historical special-member declaration spelling remains inferred.

| Address | Bytes | Origin | Role |
| --- | ---: | --- | --- |
| 0x00418DD0 | 108 | authored | Window mode bits 0..7 initialized individually while preserving reserved high bits |
| 0x004713C0 | 79 | authored | Stage visibility, fade and rotation defaults clear five named bits, retaining other bits |
| 0x004715C0 | 447 | authored | Game stage VM instruction/camera state, eight animations, mesh slots and overlay initialization policy |
| 0x004E1CB0 | 40 | authored | Game pause mode and practice state initialization preserves reserved bits |
| 0x004791D0 | 166 | authored | Game orb active/target/ordinal/retired/angular-step initial state in the concrete 24-orb array |
| 0x0049CE30 | 65 | authored | Game effect request has type -1 sentinel, null owner/animation and zero delay before parameter initialization |
| 0x00447DC0 | 30 | authored | Project matrix zeroing policy invokes memset for the entire 64-byte value rather than SDK identity |
| 0x00447940 | 30 | authored | Game text formatting wrapper chooses a fixed 0x500-byte buffer and calls the secure CRT |
| 0x00447C60 | 86 | compiler | Mechanical fixed array lifetime invokes the actual compiler EH vector constructor for 65536 PooledAnimation elements |
| 0x004784E0 | 74 | compiler | Defaulted concrete Bomb-derived constructor installs the derived vptr and constructs its three members |
| 0x00479280 | 102 | compiler | Defaulted concrete Bomb-derived constructor invokes base and owned orb-array constructors; no independent game action |
| 0x0049CF60 | 23 | compiler | Mechanical wrapper constructor invokes only its actual AnimationHandle member |
| 0x004C2490 | 37 | compiler | Empty user-visible body with language-mandated member destruction only |

All thirteen selected units pass; seven stale objects were refreshed.
The original stage 447-byte body and pool 86-byte body retain their five
compiler alignment bytes. The pure-zero initializers and vptr-only
destructors with ambiguous provenance remain pending. No source or
canonical manifest changes. Private evidence:
 .analysis/gptweb-origin-99-next/value-lifetime.json and value-replay.log.
