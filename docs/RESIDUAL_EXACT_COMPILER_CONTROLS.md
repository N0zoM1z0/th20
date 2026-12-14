# Remaining exact compiler controls

The Callback class-key header migration is now fully replayed. The
remaining frontiers below were tested with the locked MSVC x86 compiler
and the current natural source; no new game exact unit is admitted.

- Polygon outline (0x0045FAA0): the typed data pointer plus one element,
  reversed addition/subscript, byte subscript and array-pointer controls
  either emit 95 or 102 bytes. None reproduces the original 104-byte
  contribution's ESI lifetime across the data() call. Do not replace
  the actual typed point/color arrays with an artificial register holder.
- Sound notification thread (0x00426C70): **closed** by the [local state model](SOUND_NOTIFICATION_WORKER244_EXACT.md). Historical scalar-local experiments: all complete 244-byte controls
  retain the same two differing local displacements, +0x19 and +0x99.
  Moving the observed unused flag and notification HRESULT between the
  outer, loop and case scopes or changing their four-byte scalar types
  does not change the allocation. /Z7, /Zi and /Zo- also do not change
  it. Disabling SDL or GS removes the original 20-byte cookie protocol.
  The earlier TH16 message-loop source corroborates the operation but
  does not identify the additional TH20 local declarations.
- Bullet group draw (0x0047DB70): the direct half-pi normalized angle
  calculation, local initialization/assignment and direct setter
  argument controls under C++17/C++20 precise/strict profiles retain
  extra spills or a different Angle overload. The earlier complete
  mixed-language LTCG result is not ordinary COFF canonical evidence.
- Stone record append (0x00512F60): the original caller's two scalar
  materializations remain at the established 41,967-byte dispatcher
  positions. The earlier typed EnemyID copy and bit-cast controls were
  rechecked; the matching-length bit-cast variant still changes the
  dispatcher frame and three local displacements. Keep the existing
  complete caller until both contributions can be restored together.

Private sources/objects: .analysis/gptweb-next16/{outline,sound,bullet}/
and their corresponding build directories; previous Stone typed controls
remain under .analysis/gptweb-stone-attack/. These are negative controls,
not acceptance inputs. The final 0x0040B280 identity and EnemyID's
zero-only constant remain independently unresolved.
