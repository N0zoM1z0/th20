# Laser Type1 parameter copy

The complete 324-byte assignment at `0x004C8E90` now passes strict canonical
comparison. Its flags union contains a four-byte aggregate view and a raw
word, reproducing both native stores without changing the assignment body.
See [the shared flag-view finding and complete validation](LASER_PARAMETER_FLAG_ASSIGNMENT_EXACT.md).
