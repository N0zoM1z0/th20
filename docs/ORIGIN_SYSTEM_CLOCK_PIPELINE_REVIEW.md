# Actual wall-clock timestamp pipeline

The FPS task has two different time domains. Its sixteen elapsed-frame
sample/start slots use steady_clock, whereas the timestamp at +0xD0 is a
system_clock::time_point, followed by time_t at +0xD8 and tm at +0xE0.
The native 113-byte pipeline now calls those actual SDK operations,
with no layout casts, borrowed time structures or replacement SDK bodies.
The replay writer uses the real localtime_s declaration on its signed
__time64_t field. Its full 2,844-byte body and all 109 relocation positions
are unchanged except for the corrected localtime_s symbol.

| Address | Bytes | Correct original provider |
| --- | ---: | --- |
| 0x004AC0E0 | 113 | FPSInf game pipeline (authored) |
| 0x004AC170 | 46 | std::chrono::system_clock::now |
| 0x004AC200 | 42 | std::chrono::system_clock::to_time_t |
| 0x004AC270 | 21 | localtime_s |
| 0x00447D20 | 32 | system_clock::time_point constructor |
| 0x00446DA0 | 32 | duration constructor from signed 64-bit rep |
| 0x004ABB20 | 62 | duration_cast from 100ns ticks to seconds |

The original now() calls the real __Xtime_get_ticks archive contribution.
The original to_time_t calls time_since_epoch, duration_cast and count.
The divisor 10,000,000 corresponds to the system clock's 100ns tick,
not a steady-clock nanosecond-to-centisecond conversion. The real
time-point constructor at 0x00447D20 is independently rooted by the
now() call and emits the full 32-byte body. Its assignment alias is
also structurally identical; the original call is the constructor.
The time_since_epoch and count leaves share other physical heads;
no duplicate units are claimed for them. The mixed game/SDK count
head at 0x0044C090 remains origin-pending.

The 109-byte trio was previously accepted as game-authored after a
typed game caller review. The actual installed SDK now proves its
library origin. All three remain canonical exact, but their three
rows and 109 bytes are removed from the authored exact ledger. Three
new SDK units cover 126 bytes, and one pending origin is resolved.
The actual constructor and duration types replace the older inference
from identical folded bodies, not the original native addresses.

The 265-byte FPS constructor contribution retains all bytes, including
its existing five alignment bytes. The third time-point constructor
call now refers to the system-clock specialization; its complete
26-byte folded default constructor agrees with the original. Its
other two time-point array calls remain steady_clock.

The shared-header closure covers 13 source providers (the obsolete
borrowed-wrapper translation unit is removed), 67/67 strict replay
units. This includes the original 437-byte frame update, 113-byte
pipeline, FPS construction, and Replay writer. No other source is
rebuilt, no whole-game link/runtime claim. Private evidence:
.analysis/gptweb-origin48/clock/{verified.json,replay1.log,replay2.log}
and the original SystemClock.cpp/ClockPipeline compiler controls.
