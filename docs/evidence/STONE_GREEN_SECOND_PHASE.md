# Green second-variant stone phase routines

The native Reimu and Marisa second-variant green stones have distinct 0x98-byte layouts. Reimu stores the center at 0x5C, radius at 0x68 and interpolation at 0x6C; Marisa stores the radius at 0x5C, interpolation at 0x60 and center at 0x8C. Their phase algorithms share maintained source through `StoneGreenSecondPhase.inc`, without substituting one layout for the other.

The reset routines initialize the native fields. Phase start retires the previous animation, creates effect 9 at the player's position, starts the 16-to-96 radius interpolation and registers the native owner callback. The callback samples the radius, moves the center by 280 divided by the phase duration, and updates the animation. Phase update adjusts the player record, cancels nearby bullets and lasers, creates a circular damage region and decrements the phase timer. The native exit retires the animation. The animation-handle leaf resolves its handle before forwarding recursive flag clearing.

| Native address | Routine | Bytes |
| --- | --- | ---: |
| 0x0044F130 | AnimationHandle recursive flag clearing | 50 |
| 0x00531760 | Reimu reset | 149 |
| 0x00531A50 | Reimu start | 351 |
| 0x00531850 | Reimu update | 411 |
| 0x00531BB0 | Reimu position | 17 |
| 0x005316C0 | Reimu animation callback | 154 |
| 0x00531DE0 | Marisa reset | 152 |
| 0x00532030 | Marisa start | 354 |
| 0x00531E80 | Marisa update | 419 |
| 0x005321A0 | Marisa position | 19 |
| 0x00531D30 | Marisa animation callback | 163 |

The locked MSVC ordinary COFF comparison includes all 11 complete contributions and independently bound relocations. The two 20-byte generated lambda invokers at 0x005315A0 and 0x00531C10 are independently compared, with no separate authored credit. Constructors, factories and remaining virtual slots are not claimed by this checkpoint.

Local comparison: `.analysis/gptweb-green-stone/bind.py`. Canonical units are in `config/match-units.toml`.
