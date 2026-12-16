# Front task destruction

The 336-byte FrontInf destructor at 0x004AFAA0 performs transition
retirement, immediately retires the stone menu effects, unregisters
all three callbacks, clears the update node, retires two standalone
handles and the indexed groups of ten and two handles, and detaches
file slot five. It clears the current FrontInf pointer before base
destruction. The 132-byte StoneMenuInf retirement at 0x005198D0 differs
from the existing close member: it directly retires all seven handles
rather than requesting the cancellation animation on the first three.

Both complete native bodies match, including the destructor's compiler
tail, 49-byte deleting wrapper, and 29-byte EH handler with its shared
36-byte descriptor. The existing FrontInf namespace spelling remains
until a separate owner migration. Evidence:
.analysis/gptweb-front-destruction/bind.py.
