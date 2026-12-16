# Laser Type3 parameter copy

The complete 216-byte assignment at `0x004C8C90` now passes strict canonical
comparison. Its flags union contains a four-byte aggregate view and a raw
word, reproducing both native stores without changing the assignment body.
See [the shared flag-view finding and complete validation](LASER_PARAMETER_FLAG_ASSIGNMENT_EXACT.md).
