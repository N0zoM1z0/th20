# Curve Laser path helpers — exact native owners

Three path-lifetime leaves have been restored as ordinary C++ and strictly replayed against the target. They are prerequisites for the large Curve command interpreter, not a claim that its 3,817-byte parent is exact.

- `th20::LaserCurvePathState::LaserCurvePathState()` at `0x004c82c0`: `190` bytes; `5` independently checked relocations; source `src/LaserCurvePathState.cpp`.
- `th20::LaserCurveInf::append_path_node` at `0x004d5a90`: `126` bytes; `3` independently checked relocations; source `src/LaserCurvePathAppend.cpp`.
- `th20::LaserCurvePathState::evaluate` at `0x004d6390`: `1091` bytes; `34` independently checked relocations; source `src/LaserCurvePathEvaluate.cpp`.

The source models the native Curve path sentinel, append lifetime, and evaluator as typed C++ objects. The exact unit records retain the original function extents and relocation destinations. No assembly or inert padding is used.

The parent command interpreter at `0x004D0380` and its initialization owner at `0x004D3230` remain open; child exactness does not promote either parent.
