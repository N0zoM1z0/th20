# Exact Curve Laser command interpreter

`LaserCurveInf::slot_08` at `0x004D0380` is reconstructed as natural C++ in
`src/LaserCurveRunCommands.cpp`. The complete 3,817-byte body, 953 native
instructions and 3,934-byte compiler contribution strictly replay under pinned
MSVC 19.44.35211 with C++20, /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict
/sdl /EHsc. The original vtable is `0x00571214`, slot `+0x08`; the factory
calls this native class the type-2/Beam allocation branch.

## Complete contribution and independent anchors

The return is at `0x004D1268`. Three alignment bytes precede the 20-entry
jump table at `0x004D126C`; its 34-byte opcode index table begins at
`0x004D12BC` and ends at `0x004D12DD`. The separate function at
`0x004D12E0` owns none of this contribution. The prior handoff's reported
3,953-byte structural match was unsupported: its comparison files named a
missing object, and its maintained source failed compilation. The fresh
comparison replaces that claim.

All 114 relocation fields agree: 76 REL32 and 38 DIR32. Existing canonical
units establish the external helper/data bindings. The original dispatcher
listing and tables independently establish all local label targets. The four
Angle reference calls fold to the complete 14-byte this-returning member at
`0x0040BDA0`, already owned by `Motion::position_ref`. The shift helper at
`0x005432F0` is independently identified as CRT `llshl.obj` in
[the integer ABI review](CRT_INTEGER_ABI_ORIGIN_BOUNDARY_REVIEW.md).
The path end-time constant at `0x00571790` is exactly `999999.0f`.

The whole 55-byte generated EH code has one masked match at `0x00569C00`:
an eight-byte shared_ptr cleanup, five INT3 bytes, and the 42-byte handler at
`0x00569C0D`. These have separate compiler-origin canonical units. After
binding the independently located cleanup, the complete 44-byte unwind map
and FuncInfo have one masked match at `0x005AAD28`; FuncInfo is at
`0x005AAD30`. Both metadata relocations, its PE HIGHLOW set and all bytes
agree. The handler's immediate was not used to locate its metadata.

## Source and compiler findings

- The cursor has an unsigned vector-bound check followed by a signed
  `>= 24` check. The active-mask test uses the command's opcode directly;
  the ordinary source emits the original CRT 64-bit shift call.
- The operand words at `+0x10..+0x1C` are integers in these commands.
  Converting their float aliases back to integers changes both behavior and
  instructions. Case 6 decrements the integer operand in place.
- Cases 2 and 3 reuse their actual path pointer after append, obtain the
  angle's mutable reference through an out-of-line accessor, and evaluate
  the previous node at its end time. Case 2 advances directly to the next
  iteration; case 3 uses the common cursor-update tail.
- Each path polar call uses the literal `1.0f`. An external float reference
  produced four extra instructions and eight bytes of temporary storage per
  call: the contribution was 4,062 bytes and the frame 0x184. Using the
  literal restores 3,934 bytes and the 0x164 frame. C++17, /fp:precise,
  /fp:fast, an inline getter and noexcept annotations did not fix those
  extra temporaries. The existing path evaluator exhibited the same
  literal-versus-external-reference behavior.
- Cases 30 and 31 update bits 30 and 31 of the **low** command-mask word.
  Case 28 writes bit 4 of `Laser::flags` at `+0x1C`; it does not modify
  `state` at `+0x20`. Case 33 writes bit 33 of the command mask. Natural
  bitfield views preserve their original register sequence.
- Case 9 binds the animation through `Context::bullet_controller()->file`.
  Case 13 retains the real allocator local, raw pointer from `shared_ptr::get`,
  0x420-byte command copy, legacy move specialization and two cleanup paths.
  Keep its native copy length and original failure behavior.

The shared path object model and evaluator are documented in
[the path equation note](LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md).
The separate [Line interpreter](LASER_LINE_COMMAND_DISPATCH_RECONSTRUCTION.md)
has different command semantics and remains its own canonical owner.

## Verification and next work

The root and both EH code units pass a fresh 3/3 canonical replay. The
shared Angle accessor and Laser flag view pass 1,071/1,071 existing units in
295 cold objects. The directly affected path constructor had no canonical
receipt; a separate cold build restores it and passes its complete 195-byte
contribution (190-byte body). The combined existing scope is 1,072 units in
296 objects. The new sentinel definition separately compiles and matches all
four native data bytes. No whole-graph replay was run.

Private reproducible anchoring and table evidence is retained under
`.analysis/gpt61-curve-session/`, especially `accept_curve.py`,
`dispatch-audit.json`, `root-replay.log`, and `affected-replay.log`.
The canonical object/receipt is `build/gpt61-curve-session/Curve.obj`.
Rebuild only this source with:

```bash
nice -n 15 scripts/repo-python scripts/replay-exact-units.py --source src/LaserCurveRunCommands.cpp
scripts/repo-python .analysis/gpt61-curve-session/accept_curve.py
```

Continue with the separate 2,665-byte initializer at `0x004D3230`, or the
172-byte path lookup at `0x004D62E0` and 843-byte alternate evaluator at
`0x004D6830`. Their bodies are not covered by this dispatcher result.
