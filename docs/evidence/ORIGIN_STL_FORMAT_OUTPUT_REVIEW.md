# MSVC formatting output in the Shot resource loader

The Shot loader counts `pl00.sht` with the original `formatted_size` specialization, then reserves one extra character. It uses separate `format_to` calls for `pl{:02}.anm` and `pl{:02}.sht`. The empty counting call and the single-index output calls build different argument descriptors. The packed index path writes a four-byte value, retains the 28-bit offset, and installs the four-bit type tag before parsing.

Original RTTI identifies the counting buffer at `0x00572CA0` and the narrow string-iterator output buffer at `0x00572CA8`. Both use 256-byte storage, but the counting grow slot adds to its running total and the iterator grow slot flushes into the original output iterator. The iterator buffer clears its live size before copying, then saves the advanced cursor. Its one-state unwind path invokes that same buffer's destructor.

The 35 library decisions cover 2,777 original body bytes and 295 further alignment bytes. The call operands, vptr stores and complete boundaries are checked in `.analysis/origin-boundary/stl-format-output/`. Shared accessor bodies and the separate Unicode decoding path remain pending.
