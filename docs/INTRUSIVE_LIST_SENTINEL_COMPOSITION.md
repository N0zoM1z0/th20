# Intrusive list sentinel composition

The Animation list owns a 20-byte sentinel link at offset zero and its tail
pointer at +0x14. Replacing inheritance with a real member, without changing
the 24-byte object layout or the Animation class key, reproduces all three
previously nonexact shared game methods.

| Address | Method | Complete bytes |
| --- | --- | ---: |
| 0x00418A50 | IntrusiveList<Animation>::IntrusiveList | 40 |
| 0x0044A640 | IntrusiveList<Animation>::reset | 42 |
| 0x0044A6B0 | IntrusiveList<Animation>::prepend | 66 |

The two native tail writes remain in the constructor. The reset initializes
the actual sentinel and restores the tail to its address. Prepend inserts after
the sentinel, assigns the link owner, and updates the tail only for an empty
list. The four native call bindings independently match the link constructor
(0x00418A10, 63 bytes), initializer (0x0044A670, 61 bytes), insert-after
(0x00411EE0, 76 bytes) and owner setter (0x00412DC0, 22 bytes).

The inherited representation produced register-direction differences even
though its memory layout was compatible. A detached member-composition probe
reproduced every ordinary byte, and the maintained Animation specialization
then passed the three new canonical units. Existing renderer update, enqueue,
handle lookup and construction parents retain their exact code. The affected
64-source include closure was compared in bounded batches (244 configured
units, including the three new units). The final redundant existing-object
aggregate pass hit its time limit; the complete cold batches and the six
initial providers passed individually.

The generic list template still uses inheritance for other element types.
This checkpoint resolves the physical native heads through the real Animation
specialization; it does not claim every other emitted specialization is
identical or that the original template's exact source spelling is known.
