# Sound request and channel retirement

Game destruction's two SoundInf cleanup calls and the per-channel stop method
match their complete native contributions in fresh pinned canonical builds.
All three new units and the changed header's captured include closure pass
complete canonical replay.

| Entry | Address | Bytes | Heads | Relocations |
| --- | --- | ---: | ---: | ---: |
| SoundEffectChannel stop | `0x00428810` | 120 | 46 | 2 |
| Queued-track clear | `0x004BD960` | 30 | 11 | 0 |
| Request/channel clear | `0x004BA440` | 96 | 32 | 3 |

## Playback state and ownership

Stopping a channel first clears `was_playing`. With a buffer present, it calls
COM GetStatus at slot 9, stores the HRESULT in that same field, then replaces
it with `status & DSBSTATUS_PLAYING` before calling COM Stop at slot 18. The
source preserves both native writes and the original output-word handling.
The pointer, cooldown and the other channel fields are retained. This is a
different operation from the existing 46-byte `release` at `0x00428380`, which
calls COM Release and clears the owning pointer.

The SoundInf request clear writes -1 only to request zero's ID, then visits
all 90 channels and invokes stop. It does not clear the request records or
release the channel buffers. The queued-track helper writes only the first
byte of the existing 256-byte array. Its complete 30-byte emission is exact;
its simple wrapper origin remains pending. The two protocol bodies add 216
authored bytes.

The maintained methods share `src/SoundRetirement.cpp`. The only shared-header
addition is the real nonvirtual `stop` declaration on SoundEffectChannel.
Existing layouts, fields and the separate release implementation are preserved.
The original signed loop and genuine references to the two std::array members
reproduce the native indexed-access calls and receiver temporaries.

## Complete proof and scope

Full masked-code searches followed by independently known relocation replay
locate stop before admitting the caller's new call field. The proof includes
every instruction, branch and contribution, the security cookie role and both
complete 23/20-byte standard-array accessor folds. GetStatus/Stop use the actual
locked SDK declarations and native COM slots. The existing Game destructor
independently establishes both SoundInf entry roles.

SoundEffects.hpp's captured closure selects 78 existing units in 31 sources;
three new units select 81 units in 32 providers. All 81 fresh comparisons pass
after serial low-priority builds. Complete new-source/helper proof and the
affected Game and Graphics code, vtable and EH data proofs pass. The target
and 1,206 unaffected canonical objects/receipts retain their hashes. The two
rectangle candidates do not consume the changed header; their existing
evidence is reused.

Attested channel semantics/listings, private source, full proof in
`accept_retirement.py`, captured selections, hashes and replay evidence are
in `.analysis/gpt61-sound-retirement/`. The canonical object is
`build/gpt61-sound-retirement/Retirement.obj` with its adjacent receipt.
