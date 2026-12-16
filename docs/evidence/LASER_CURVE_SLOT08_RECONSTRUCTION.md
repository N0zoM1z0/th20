# LaserCurveInf::slot_08 — natural C++ reconstruction frontier

This checkpoint starts the large `LaserCurveInf` type-2 command interpreter at
`0x004D0380`. The native factory routes this C++ class through its Beam
allocation branch; do not confuse the class name with the factory's Beam/Curve
branch labels. It is a source reconstruction, **not an exact-match claim**.

## Target ownership and complete dispatch evidence

The locked Japanese TH20 1.00a Steamless executable is the authority. The
function is referenced by the `LaserCurveInf` vtable at `0x00571214 + 0x08`;
the native constructor at `0x004C8390` installs that vtable. Its receiver
uses the Type2 parameter record and its command vector at `Laser + 0x724`.

The target-attested range audit is retained at
`.analysis/laser-big-session/curve-slot08-audit.json`. It covers the complete
3,817-byte native body, the 20-entry jump table at `0x004D126C`, and the
34-byte compressed case-index table at `0x004D12BC`. The audit reports 20
distinct case heads and no outside direct branches. The switch includes the
path-program cases 2 and 3, which create linked path nodes and evaluate them
through the separately reconstructed `LaserCurvePathState` methods.

## Natural C++ candidate

- Source: `src/LaserCurveRunCommands.cpp`
- Owner declaration: `src/LaserCurveInf.hpp`
- Candidate object: `build/gpt-web-laser-curve/CurveSlot08.obj`
- Profile: `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc`

The source uses a normal C++ loop and `switch`, typed `BulletCommand` and
`ExtendedCommand` records, `LaserCurveInf::append_path_node`, and
`LaserCurvePathState::evaluate`. It also restores the animation, sound,
sub-bullet creation, jump-counter and active-command branches. It contains no
inline assembly, fabricated padding or byte arrays used as function bodies.

The initial compiler-context experiment produced a 3,953-byte COFF
contribution. Its structural comparison matched all **3,480/3,480 ordinary
(non-relocation) bytes**; 473 bytes are relocation fields. This is diagnostic
evidence only. Relocation destinations have not all been independently
reviewed, so the function has no exact credit and no canonical match unit yet.

A controlled operand-shape variant is retained privately under
`.analysis/laser-big-session/CurveSlot08-OperandControl.cpp`. The baseline
candidate was restored after the experiment. Do not change operand types or
comparison direction from decompiler pseudotypes alone; compare the complete
carrier and inspect the native instructions first.

## Open compiler and ownership questions

1. Reconcile the 3,953-byte candidate contribution with the 3,817-byte
   Ghidra body and the adjacent provisional function at `0x004D12E0`. The
   remaining 20-byte tail may include an EH cleanup/funclet, but ownership
   must be established from the original exception metadata and target bytes
   before setting `compare_size` or claiming exactness.
2. Review every relocation destination against the original PE, the complete
   caller/callee graph, and the canonical function/data ledgers. The
   structural score does not establish relocation exactness.
3. Keep the complete switch and all early-return/default paths together;
   matching the two path-node cases alone does not close this parent.
4. Next large owner: `0x004D3230`, the Curve initializer in the same vtable
   (`0x00571214 + 0x14`), with a 2,665-byte native body. Its path-node,
   animation and array-allocation lifetimes need a separate full-owner proof.

The four path dependencies already have strict local results documented in
[Laser Curve path equations](LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md):
path-state construction, typed allocation, node append and the 1,091-byte
path evaluator. Their results do not imply that this parent is exact.
