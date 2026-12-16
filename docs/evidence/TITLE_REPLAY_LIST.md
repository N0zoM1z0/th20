# Title replay browser

`th20::TitleInf::update_replay_list` (`0x00523440`) matches 3,189 code bytes,
three alignment bytes and all six table entries, with 168 relocations. The
841-byte scanner at `0x0051F490`, the worker callback at `0x0051FD60`, and the
replay pathname getter at `0x0052C300` also match. The scanner's two destructors,
cookie checks, handler and unwind metadata match over 69 text and 52 data bytes.

The menu restores the remembered selection as `row = slot % 25` and
`page = slot / 25`. Choosing a slot excludes missing stage records and jumps
straight to confirmation for spell practice; for ordinary replays it waits for
the stage cursor. Both paths share the same confirmation block. Keeping each
`break` in its original control-flow scope matters: a break inside the slot
check changed the null-slot jump without changing the function size.

The worker first tries the 25 numbered filenames, then enumerates
`th20_ud????.rpy` in the replay directory and fills up to 50 more slots. It
checks the closing flag during both scans, then sets the done bit and clears
the closing bit. Launch and cancel both wait for the done bit. Launch copies
the selected filename and replay settings into the session and requests scene
13; cancel releases the replay records and restores the cursor.

The replay loader at `0x0050A8E0` and the reader it calls are not part of this
checkpoint. Evidence: `.analysis/gpt62-title-523440/{body.c,replay-loader.c,bind.py}`
and the [replay writer](REPLAY_RECORD_WRITE.md).
