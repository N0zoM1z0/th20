# Replay comparison

The rebuilt game is accepted against the original Japanese TH20 1.00a
executable by playing the same replay in both and comparing every gameplay
calculation frame. The method follows
[TH08's replay testing](../../../th08-reconstruction/th08/docs/REPLAY_TESTING.md):
a debugger observer records state at a fixed per-frame boundary, so the
comparison is exact and needs no screenshots or images.

## Capture

    scripts/repo-python scripts/capture-replay.py --replay REPLAY.rpy \
        --name rpy-original --exe resources/th20.exe --timeout 3600 --idle 60
    scripts/repo-python scripts/capture-replay.py --replay REPLAY.rpy \
        --name rpy-built --exe build/game/th20.exe --timeout 3600 --idle 60
    scripts/repo-python scripts/compare-replay-traces.py rpy-original rpy-built

`capture-replay.py` installs the replay as `th20_01.rpy` in the game's runtime
prefix, starts Wine under ptrace and opens Replay, the first file and its
first stage with xdotool on a private Xvfb display. When the executable is
mapped, it places a hardware execute breakpoint on the player's per-frame
update callback (`player_state_frame_callback`, 0x004FEDA0 in the original;
the rebuilt address comes from its map). The breakpoint does not modify code.
At each hit the tracer reads, with `process_vm_readv`:

- the first `PlayerRecord` of `Session::table` (score and all counters,
  0xF0 bytes, no pointers);
- `script_random` and `progress_random` (`GameRandom`, 0x1C bytes each);
- the player's `position` (Vector3) and `fixed_position` (IntPoint), through
  the callback's `Player*` argument.

Frames go to `build/game/replay/<name>/frames.jsonl.gz`, with
`metadata.json` recording the executable identity (or its map hash), the
replay hash, the clock rate, the frame count and how the capture ended. The
capture stops when the score drops (a new game, such as an attract demo, has
begun) or when no gameplay frame arrives for `--idle` seconds.

The run is headless and silent: `DISPLAY`/`WAYLAND_DISPLAY` are cleared, Mesa
llvmpipe runs with `LP_NO_RAST=1` (draw calls run, pixels are not rasterized),
and Wine's only audio driver is ALSA pointed at the null PCM. After the first
gameplay frame, `replay-clock.c` (from TH08) scales `CLOCK_MONOTONIC_RAW` so
frame pacing never waits; game code and input records are unchanged. Under
this host the capture runs at about 90 calculation frames per second, bound by
llvmpipe's draw calls and the per-frame stop.

## Comparison

`compare-replay-traces.py` requires equal bytes, frame by frame, for the
`PlayerRecord`, `script_random` and the player position, and reports the first
difference with decoded score, engine states and positions. Floats are
compared as raw bits. `progress_random` is recorded but not compared: it also
drives title and menu animation, so its state when gameplay starts depends on
how long the menus ran. Gameplay determinism does not depend on it, otherwise
the original's own replays would desynchronize.

A four-minute trial on the replay below matched for all 17,764 frames the
rebuilt executable recorded (score 193,385).

## Results

Results are recorded per replay with the tested executables.
