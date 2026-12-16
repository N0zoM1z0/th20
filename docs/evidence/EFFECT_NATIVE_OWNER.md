# Native EffectInf owner

The original global EffectInf now replaces the namespaced EffectInfo
class; th20::EffectInfo is a compatibility alias. Its existing
0x13044-byte layout, resource setup, worker lifetime, scheduling and
handle publication remain intact. The complete native vtable at
0x0056FF94, 97-byte derived RTTI and four common cleanup handlers
and descriptors match. All 44 directly symbol-affected providers
retain their 232 exact comparisons, including the 39,470-byte animation
interpreter and 8,686-byte stone menu update. Existing physical heads
receive no duplicate coverage.

Evidence: .analysis/gptweb-effect-owner/bind.py and migrate1..7.log.
