# Bullet extended-command interpreter: ordinary COFF exact

`th20::Bullet::run_extended_commands` at `0x0047DCF0` matches the locked
Japanese Steamless TH20 v1.00a target with ordinary MSVC 19.44.35211 x86
COFF. The strict comparison covers 12,140 body bytes and 12,352 bytes
including the complete 34-, 8- and 11-entry dispatch tables. It replays
210 REL32 calls and 91 HIGHLOW fields without any byte differences.

## Why ordinary COFF now works

The two default-reflection assignments were the remaining code-generation
problem in the ordinary parent. The original calls `at(4)` before loading
each dimension. Under C++20, reading an opaque external float before that
call made MSVC save it to a temporary and reload it afterward. Naming a
reference to the destination instead kept the evaluation order but spilled
the destination. C++17 and C++20 permissive mode did not remove the float
spills. C++14 without an STL overlay cannot compile the parent's PMR
dependencies.

Making the real playfield dimensions visible as constant expressions lets
MSVC materialize each float directly after the existing `at(4)` call. The
two sites retain the native receiver stack homes at EBP-0x358 and EBP-0x35c.
`PlayfieldExtents.hpp` also initializes the existing read-only globals;
the other consumers keep their original data symbols and addresses. Both
compiler literal symbols have uniquely identified aligned read-only native
values, corroborated by existing anchors at `0x0056CDA4` and `0x0056D7C0`.

## Verification

- Unit `bullet_run_extended_commands`: a fresh `build.py --unit` and
  `compare-coff-function.py --unit` under `/std:c++20 /Od /Ob0 /GS /Gy
  /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. External targets use existing
  verified function, data and ABI anchors. Local labels come from the COFF
  definition offsets; the native operands were not used to solve them.
- The [focused link](../../scripts/build-bullet-run-extended-commands-ltcg.py)
  now consumes that ordinary object, not a second compilation of the
  parent. It passes linked replay of the same complete contribution using
  the actual COFF addends, as well as all 132 owned EH bytes: the handler,
  FuncInfo, unwind map, and three cleanup actions (5 HIGHLOW and 6 REL32).
  Shifting the linked slot accessor, width literal, or cleanup address by
  one byte is rejected. The link also checks the separate, unchanged
  startup and direct data owners.
- The parent is the only new canonical replay unit. The two modified
  providers are the parent and the shared read-only float definitions;
  the new constant header is included only by those providers. The
  diagnostic link rebuilds its focused inputs without replaying unrelated
  canonical units. Private evidence: `.analysis/gpt62-bullet-ordinary/`.

This closes the parent without a mixed-language LTCG dependency. Neighboring
draw and Laser rectangle diagnostics still use their existing LTCG profiles.
The focused image retains unresolved transitive game dependencies; it is
not the complete game link.
