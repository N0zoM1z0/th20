# ASCII frame task update

The maintained 259-byte AsciiInf::update_text_queue now matches at
0x0046B6E0. It compacts live text entries, calls the original folded
empty frame member, then drains pending functions by copying the first
function, erasing its list entry and invoking the copy. It pumps glyph
tasks and increments the frame counter before returning one.

The call at 0x0046B716 has the actual AsciiInf receiver in ECX and
targets the existing eleven-byte empty member at 0x0040E5E0. The
maintained frame_hook expresses this observed original call; its name
does not claim the historical semantic spelling. It is not a new
credited physical function. All fourteen root relocations match,
including independently compared list size, front, begin and erase
members. The complete 52-byte unwind/handler region and 44-byte
metadata match at 0x00568D80 and 0x005AA378.

Evidence: .analysis/gptweb-ascii-frame-close/bind.py.
