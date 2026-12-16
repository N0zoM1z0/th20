# Pause and result rendering

The result task's complete draw member at 0x004E4D50 (718 bytes) and its
six related bodies now match ordinary COFF contributions. The main draw
sets the ASCII shadow, transfers a child animation's opaque color to
the scene surface, and dispatches the replay list, replay name entry
or score ranking according to the native mode and substate. In the
ordinary result branch it draws the credit counter. For the specific
late-stage result condition it queries the current stone's continue
statistic and renders the original Japanese notice.

The name-entry member (535 bytes) draws the input string, caret and
13-column keyboard, preserving the three native special glyphs.
The replay list (328 bytes) renders 25 slots and restores the text
style's font and color; its line formatter (300 bytes) uses the
recorded timestamp, name, character, short difficulty and stage
labels, or a spell-practice number. The short difficulty labels
are the independent six-entry pointer table at 0x005B001C, not the
title's longer difficulty names. The replay name transition (350
bytes) interpolates the row for ten frames, draws the name editor
and restores the blank name in the current replay summary.

The ranking member (631 bytes) draws ten saved scores and places the
name editor at the selected rank while entry is active. It uses the
actual ProgressProfile score layout and distinguishes timestamps
that are zero from recorded dates. The registered 13-byte draw
bridge returns the member's result.

The locked MSVC build matches all seven complete functions and 183
relocations (2,875 authored code bytes). Constants and immutable
strings were checked against the target data, including the CP932
notice. The comparison retains the original source evaluation
order and argument widths.
