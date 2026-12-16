# Trophy notification task

The global TrophyInf class at game/trophy.cpp owns an animation file pointer,
a 24-byte PMR deque wrapper, the previous and current modes, a substate,
a Timer, and three animation handles. The original constructor publishes
the task at 0x005C6858; the destructor unregisters both chain nodes and
clears the pointer. Its complete 0x54-byte layout is asserted for i386.

The award entry at 0x0052F900 checks the saved achievement first, writes
the newly unlocked flag under recursive process lock 20, and either
queues the ID on the existing task or constructs and initializes a new
task. Initialization loads trophy.anm and registers update priority 17
and draw priority 93. The 564-byte update takes one queued trophy,
spawns the panel and two text sprites, decodes the corresponding title,
renders the two native Japanese strings, and requests sound 79. After
240 ticks it moves to the next award or retires all three handles and
releases the notification task.

## Exact comparison

The following authored physical bodies are canonical:
- 0x0052DA70 constructor, 190 bytes (195 compared)
- 0x0052DC00 destructor, 141 bytes (146 compared)
- 0x0052DF00 enqueue, 37 bytes
- 0x0052F800 mode transition, 58 bytes
- 0x0052E170 initialization, 157 bytes
- 0x0052DF30 update, 564 bytes
- 0x0052F740 queue take, 129 bytes
- 0x0052F4A0 and 0x0052F4C0 queue count helpers, 19 bytes each
- 0x0052F840 save-manager unlock, 151 bytes
- 0x0052F900 award factory, 165 bytes
- 0x0052D690 allocation template, 67 bytes
- 0x0052F030 update callback, 13 bytes

The two 102-byte callable constructors, their common unwind handler and
metadata, the save-manager unlock unwind, the three no-state EH instances,
the vtable, complete-object locator and derived RTTI, and the CP932 caption
pointer also match. The queue construction, destruction and push wrappers
and the folded enable, draw, draw callback, deletion and allocation
support are checked without new authored credit. The existing deque
implementation anchors are recorded in ORIGIN_TROPHY_DEQUE_STORAGE_REVIEW.md;
this checkpoint does not promote all of the library's internal helpers.

The build uses ordinary MSVC C++20 with /Od, /Ob0, /GS, /sdl, /EHsc,
CP932 execution encoding and the established out-of-line utility profile.
The physical award entry now has one typed declaration, used by Ending,
GameController, Card and the resource teardown. The previous borrowed
global and Card award declaration have been removed.

Scoped cold replay passes 46/46 units from six objects, including the
new provider and existing callers. The separate Ending-owned EH and
resource path table are unchanged and pass replay as well. Evidence
commands and comparison output are retained in .analysis/gptweb-trophy-task/.
