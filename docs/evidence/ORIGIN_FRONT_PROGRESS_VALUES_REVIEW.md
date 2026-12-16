# Front, Card, Progress and replay value origins

**Later correction:** The 46/42/21-byte timestamp helpers are actual SDK
system_clock/CRT bodies, not game-authored functions. See
[the typed system-clock review](ORIGIN_SYSTEM_CLOCK_PIPELINE_REVIEW.md).

Fifty-one original game bodies are now classified. Original FrontInf callers bind dialogue readiness, boss gauges and the message-file field to the live HUD receiver. Card clock and result callers identify the encoded-time helpers, progress fallback and pause gates. The file writer and Stone Menu bind progress iteration, checksum calculation and used-stone publication to the original game records.

Relocated array-iterator operands identify the actual FrontBossPanel, HudGauge and PracticeScore element constructors. The replay header initializes the original `t20r` marker in the allocated record. The original MsgInf callback submits dialogue code units to the decoder, and the Card callable move path binds the game payload around its embedded PMR string. The standard string move remains a separate library body.

Attested listings and retained comparisons cover 3,195 primary bytes and 436 alignment bytes. The linked scopes include the original zero-state constructor handlers and the one-state Progress lock-guard cleanup. The per-entry original operands and boundary audit are in `.analysis/origin-boundary/game-front-progress-leaves/`. The mixed Card destructor and spell-array subscript remain pending. No native build inputs changed.
