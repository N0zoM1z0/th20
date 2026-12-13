# SDK sample, chrono, mutex and callable guard origins

The 1,276-byte WMI classifier at 0x00421180 is strongly consistent with
Microsoft's published [IsXInputDevice example](https://learn.microsoft.com/en-us/windows/win32/xinput/xinput-and-directinput).
The original uses the same WMI interface sequence, namespace and class,
20-device batches, 10,000-ms Next timeout, device ID tag, vendor/product
parsing and comparison, followed by the same ordered cleanup family.
It changes the VariantClear behavior, COM initialization ordering,
failure handling and null checks. This is a sample-derived attribution
at medium confidence, not proof of a verbatim or unmodified SDK body.
The existing exact TH20 implementation retains those differences. The
review excludes this adapted SDK sample from game-authored credit.

The actual installed chrono provider emits the full 62-byte duration_cast
from 100-nanosecond system_clock ticks to seconds (confirmed by the later
[typed wall-clock provider review](ORIGIN_SYSTEM_CLOCK_PIPELINE_REVIEW.md)),
the 32-byte rep constructor and the
nine-byte duration_values zero. The typed duration::zero and native
frame pipeline establish the original roles. The actual UCRT tanf and
recursive_mutex definitions emit their full 35/28-byte contributions.
The real glyph erased callable destructor and its allocation guard match
the entire native contributions; another 48-byte allocation guard is
rooted in the previously reviewed _Global_new parents and native cleanup.

| Address | Primary bytes | Role |
| --- | ---: | --- |
| 0x00446DA0 | 32 | chrono duration construction from signed 64-bit rep; native system_clock and duration_cast roots |
| 0x004ABB20 | 62 | chrono duration_cast from system_clock ticks to seconds; native count / 10000000 |
| 0x004AC260 | 9 | chrono duration_values<long long>::zero, called by reviewed duration::zero |
| 0x00439850 | 35 | x86 UCRT inline tanf overload promotes float to double then narrows the result |
| 0x00452EE0 | 28 | std::recursive_mutex constructor passes native recursive flag 0x100 to reviewed _Mutex_base |
| 0x00414330 | 23 | SDK erased glyph callable destructor, original scalar deleting wrapper calls it |
| 0x004144B0 | 35 | SDK _Global_new guard releases owned 96-byte storage |
| 0x0049F190 | 35 | 48-byte erased callable allocation guard; reviewed _Global_new parents 0x49E4A0,0x49E550,0x4AD830 |
| 0x00421180 | 1276 | Microsoft IsXInputDevice documentation sample-derived WMI classifier; TH20 adaptation retains changed VariantClear and failure policies |

Origin only: no new exact unit or source input. The WMI canonical unit
was freshly replayed; other comparisons are scoped provider diagnostics.
Private evidence: .analysis/gptweb-origin-99-next/sdk-sample-reviewed.json
and the chrono/ probes. Mixed physical aliases remain pending.
