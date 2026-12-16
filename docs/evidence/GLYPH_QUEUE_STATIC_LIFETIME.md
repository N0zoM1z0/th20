# Native glyph task queue static lifetime

The 12-byte global at 0x005B66E0 now has its actual C++ definition:
a value-initialized PMR list of std::function<void()> objects. Its native
initialization is registered at CRT XCU slot 0x0056C3A8 and its atexit
callback is explicitly passed by that initializer. The glyph task pump
and text submission use the same original global address.

The pinned compiler, using the existing out-of-line utility profile,
emits these complete contributions:

| Address | Primary bytes | Role |
| --- | ---: | --- |
| 0x00414170 | 45 | PMR list constructor |
| 0x00414420 | 20 | PMR list destructor |
| 0x00414840 | 140 | Allocate sentinel and proxy |
| 0x00414DC0 | 77 | Tidy list |
| 0x004135D0 | 70 | Release non-head nodes |
| 0x00401060 | 40 | Compiler dynamic initializer |
| 0x0056B380 | 16 | Compiler dynamic exit callback |

The actual compressed-pair and allocator constructors, list value
constructor, pointer construction and placement helper, proxy release,
reference forwarding and compiler preclear were separately compared in
full before binding the parent units. The original sentinel links both
point to the allocated sentinel. Tidy releases non-head nodes before
freeing the sentinel itself. All seven complete contributions total
408 bytes. Five formerly pending entries are library-origin and two
previously classified static-lifetime entries gain source mappings.
The mixed folded reference and no-op helpers retain their existing
origin decisions; no duplicate credit is added for them.

The actual definition supplies the previously missing static owner
without altering the existing queue consumers or header layout.
No authored exact credit is added for SDK or compiler contributions.
Private proof: .analysis/gptweb-origin-99/lifetime/verified.json.
