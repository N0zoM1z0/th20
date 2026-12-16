# Trophy award deque and result cursor storage

TrophyInf constructs and destroys the same embedded PMR deque at `+0x14`. Its native storage and control flow match the pinned MSVC deque implementation: four-element blocks, a map grown by powers of two from a minimum of eight pointers, and independent start and size words. The original append path constructs into the resolved block. The erase path moves toward whichever end is closer before popping the vacated entries. Iterator arithmetic and element access use the same stored offsets and map mask; tidy releases the blocks before releasing the map and proxy.

Five game routines are separate from those STL bodies. The award dequeue checks the requested index, reads the selected identifier and invokes deque erase. The resource routines use the original `0x704`-byte TrophyMsgInf records, validate the record ID before reading its title or lines, and preserve the original text decoding. The Trophy mode setter retains the prior mode and resets its timer.

The result cursor's exclusion vector follows a different path: it appends a four-byte element directly when capacity permits, otherwise allocates, moves the original ranges and guards rollback. The original handler at `0x0056A05D` retires the temporary storage through `0x004E1F70`. The deque's range-erase handler has no cleanup state. The generic shared member-address and destructor hooks remain pending.

The locked PE and attested listings support 80 physical decisions over 6,812 body bytes, with 643 further alignment bytes checked. Per-entry calls and the linked handler audit are in `.analysis/origin-boundary/trophy-deque-storage/`.
