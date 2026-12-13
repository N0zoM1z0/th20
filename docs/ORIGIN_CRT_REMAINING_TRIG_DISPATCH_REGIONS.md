# Remaining CRT transcendental shared regions

The nine-byte entry at 0x0055BA20 is __rtpiby2, inside the actual
192-byte code contribution from libucrt.lib(87triga.obj), starting at
0x0055B9B0. Its 80-byte atan2 dispatch table at 0x0059A980 independently
identifies the three public roots (offsets 32, 128 and 176). The pi/2
constant is independently referenced by the previously reviewed atan
default path; the complete 62-byte literal section from 87disp.obj
matches at 0x0059D890.

The complete 596-byte 87disp.obj text section at 0x00563E40 also agrees
with the original, including eight HIGHLOW fields. Its CFG check
function pointer is independently established by the PE Load Config.
The existing dispatchers at 0x00563E40 and 0x00563EB5 cover its first
271 bytes; the final __rtchsifneg covers seven bytes. The intervening
318 bytes contain shared return helpers that had not been inventoried.

| Original region | Bytes | Physical ownership |
| --- | ---: | --- |
| 0x0055B9B0 | 192 | Complete atan2 shared kernel, including original internal alignment |
| 0x00563F4F | 318 | Shared transcendental return helpers, between existing dispatcher contributions |
| 0x005571FF | 6 | CRT stdio state-address getter |

The native atan2 kernel contains internal calls and tail branches across
its original public/local entries. The ledger now owns the whole
connected contribution once, with internal __rtpiby2 no longer counted
as a separate primary. Entry aliases are 0x0055B9B0 fFASN,
0x0055B9B9 fFACS, 0x0055B9C2 fFATN, 0x0055B9D0 __fFATN2,
0x0055B9F0 AugmentSinCos, 0x0055BA20 __rtpiby2,
0x0055BA30 __rtforatn20 and 0x0055BA60 __rtforatnby0.

The shared returns include original __rttospopde, __rttospop,
__rtnospop, __rttosnpop, __rtnospopde, __rtzeropop, __rtzeronpop,
__rtzerospop, __rtonepop, __rtonenpop, __tosnan1, __nosnan2,
__tosnan2, __nan2, __rtindfpop, __rtindfnpop, __rttosnpopde and
__rtatan2inf entry labels. The complete archive contribution, not
disconnected guessed function prefixes, establishes their physical
coverage. No new source assembly is introduced.

The six-byte CRT state getter matches the ncommode.obj __p__commode
contribution after its data reference. The alternative __p__fmode
would refer to 0x005E5994, independently established by _set_fmode,
rather than the original getter's BSS word at 0x005E55E4. Because no
other native reference survives for that word, its precise identity
is inferred at medium confidence; the ledger retains a descriptive
CRT name. The getter is not a canonical exact binding.

Two pending entries are resolved, with one additional physical
inventory region. No authored coverage changes. No replay is needed:
source, profiles and existing match-unit inputs are unchanged.
Private evidence: .analysis/gptweb-origin30/{crt_orphans.py,audit_crt.py,
crt-reviewed.json}.
