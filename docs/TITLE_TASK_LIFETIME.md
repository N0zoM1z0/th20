# Title task lifetime

The locked target's global TitleInf type has a 0x5978-byte object and
the four-slot vtable at 0x00574FBC. The native derived RTTI has the
exact TitleInf name, one TaskInfo base, and the final virtual member
returns the object size. The previous namespaced source type is now
an alias of the global owner. The process title pointer at 0x005C6124
is typed and its old scene factory callers use create_title.

The entire 922-byte constructor initializes all native menu state,
five cursors, timer, animation-handle arrays, track text buffers,
replay name and 100 replay pointers, flags, timers, mesh, color and
worker. The three consecutive four-word values retain their native
initialization; only the first has a confirmed color role. The 385-byte
destructor closes and joins the worker, removes callbacks, releases
title file slots 11 and 12 and the replay records, cancels its
animation, releases the background mesh, reinitializes input and
clears the global title pointer. The five trailing destructor bytes
are compared, not counted toward authored body coverage.

The allocation template, 90-byte factory, 176-byte Worker::start
instantiation and 163-byte startup thread reproduce the native
allocation, thread creation, resource-ready wait, loading-scene
handoff, and scene failure request. LoadingInf::elapsed_frames is
the 20-byte access to +0x618. The loading-file release shares the
existing 25-byte title-file release body at 0x0052C1F0, with no
additional physical byte credit.

The compiler profile preserves out-of-line std::forward in the
supporting jthread constructor. The constructor and destructor
unwind code, allocation and worker cleanup, array and jthread
construction handlers, all native derived RTTI and the complete
vtable were independently replayed. The array, color and four-word
constructors, unchecked replay iteration, autoclass preclear and
scalar deleting wrapper also match. The standard-library contributions
are support, not additional authored bytes.

The owner migration recompiles the nine directly affected providers
and compares their 64 previous units against the unchanged native
anchors; all pass. The background mesh and music-loader owned unwind
contributions remain exact. This is a scoped comparison, not a
whole-program runtime test.
