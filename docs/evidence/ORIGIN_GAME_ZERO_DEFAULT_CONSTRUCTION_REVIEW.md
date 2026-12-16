# Original game zero-default construction policy

The seven pending constructors implement explicitly selected initial values
of concrete game records. Their original parents independently identify
the subobject, stride and default-construction role. The array iterator
calls the element constructor without implicit value-initialization of
the whole record. In the BulletCommand case the allocator closure first
zeroes 44 bytes, then calls a distinct constructor that explicitly writes
the scalar defaults again. The observed state initialization is therefore
not just the compiler zero-fill of a trivial value-initialized aggregate.
The historical distinction between default member initializers and a
user-written initializer list remains unresolved. These game-owned initial
values are classified as authored policy, not arbitrary SDK lookalikes.
No additional body is credited for a folded geometry constructor alias.

| Address | Bytes | Original game default policy |
| --- | ---: | --- |
| 0x0041FC50 | 85 | Eight signed input binding defaults zero, directly constructed in each of three original InputBindings records before nonzero action assignments |
| 0x00423470 | 43 | Actual 20-byte screen rectangle vertex default initializes reciprocal W and color, besides Vector3 construction; original uninitialized stack array of four vertices uses this callback |
| 0x004398D0 | 57 | Four float geometry/bounds defaults, directly constructed at EnemyState+0x178 and used for four native 16-byte draw-mode corners |
| 0x00449050 | 182 | Sixteen ANM VM integer/float variable defaults at AnimationBase+0x444, explicitly initialized by the native subobject constructor |
| 0x0047BCA0 | 127 | Eleven real BulletCommand scalar/pointer slots initialized to zero, even after original allocator value-init closure clears the complete 44-byte destination |
| 0x0047BD90 | 106 | Actual extended command initializes two scalar operands and four integer words, with Timer and two Vector3 construction; fourteen Bullet and twenty-four Laser records use it as default constructor |
| 0x0050FD50 | 127 | Native popup entries initialize digit storage, speed, color, active/length, bonus and multiplier; two eighteen-element arrays pass this 68-byte element constructor |

The complete seven canonical units pass fresh replay in six objects.
No maintained source or match-unit input changed. The evidence covers
the original parent call or callback relocation and the full code body.
Private evidence: .analysis/gptweb-origin48/game-defaults.json and
game-defaults-replay.log. Mixed game/library aliases remain pending.
