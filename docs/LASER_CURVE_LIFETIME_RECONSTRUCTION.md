# Curve destruction and owned cleanup

Curve's destructor calls its own cleanup before destroying the two Animation
members, Type2 parameters and Laser base. The maintained C++ reproduces the
complete native destructor, cleanup and compiler deleting wrapper under
pinned MSVC 19.44.35211 with `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict
/sdl /EHsc`.

| Contribution | Address | Body | Complete comparison | Heads | Relocations |
| --- | --- | ---: | ---: | ---: | ---: |
| Authored destructor | `0x004C8A70` | 122 | 127 | 36 | 8 |
| Authored cleanup, vtable +0x24 | `0x004D2360` | 176 | 176 | 46 | 6 |
| Compiler scalar deleting wrapper | `0x004C91D0` | 49 | 49 | 18 | 2 |

The destructor contribution owns five original INT3 bytes after its return;
canonical replay includes them. The wrapper calls the destructor, performs
sized deletion with `0x1370` when flag bit zero is set, then returns the
receiver. Only the two authored bodies receive authored byte credit.

## Cleanup ownership and return type

Cleanup follows `path_state.next` at Curve+0x1330. It saves each node's next
pointer, releases that node through the game allocator and advances. The
native loop also resets its released local cursor before assigning the saved
next pointer; the source retains that observed store. It clears the embedded
head's next pointer after traversal. The embedded head is not freed, and
copied backward links do not participate in retirement.

It then conditionally releases and clears the vertex buffer at +0x132C,
followed by `point_data`. Both use `DiagnosticAllocator::release_bytes`,
including its existing lock protocol. Cleanup returns a 32-bit zero. This
corrects the provisional shared `slot_24` return declaration from `void` to
`std::int32_t`; the slot name remains provisional. The destructor's direct
call and the Curve vtable entry independently identify the same cleanup.

The typed `release_object<LaserCurvePathState>` specialization reproduces the
entire existing 97-byte fold at `0x00413B70`, including all eight relocation
fields. Its `std::destroy_at` reproduces the complete five-byte no-op fold at
`0x0040C6B0`. Their addresses come from the existing exact
`release_object<IntrusiveLink<EclRuntime>>` protocol, with both new typed
bodies checked before accepting the cleanup's call binding.

## Independent bindings and validation

A masked search of the complete 127-byte destructor contribution identifies
one candidate in the locked image. Existing constructor evidence binds the
34-slot Curve vtable at `0x00571214`; its +0x24 and +0x84 entries identify
cleanup and deletion. COFF uses a vector-deleting weak external whose scalar
deleting default agrees with the native entry.

The destructor uses the existing shared 29-byte noexcept handler at
`0x00567600`. Its new typed handler reproduces all bytes and three relocations.
The complete 36-byte relocation-free EH metadata is a unique literal at
`0x005A91B8`, shared with the independently accepted Controller destructor.
Animation, parameter, base, cookie and allocator targets retain their existing
canonical bindings. Every body comparison also checks PE HIGHLOW coverage and
the attested Ghidra instruction heads; loop branches stay within the full
cleanup extent.

The changed Laser and Curve declarations affect 115 existing units across
53 sources, as captured from their include closures before editing. Together
with the three new units, all 118 canonical comparisons pass across 54 freshly
built source providers. No unrelated graph replay is required.

Private evidence is `.analysis/gpt61-laser-curve-lifetime/`: attested Ghidra
listings, complete byte and relocation proofs, pre-edit include selections,
vtable checks and scoped replay logs. The canonical object and receipt are
`build/gpt61-laser-curve-lifetime/Lifetime.obj` and its adjacent receipt.
