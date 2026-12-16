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

`compare-replay-traces.py` compares the `PlayerRecord`, `script_random` and
the player position as raw bytes (floats as bits). It reports the strict
equal prefix, then collapses each trace into runs of identical consecutive
states: the state sequences must be equal, and every run whose length differs
is listed with its frame, score and position. Between stages the player waits
with a frozen state while the next stage loads on a worker thread, and the
stage's RNG seed lands on a frame that depends on load timing; such runs are
expected to differ in length, also between two runs of the original. `progress_random` is recorded but not compared: it also
drives title and menu animation, so its state when gameplay starts depends on
how long the menus ran. Gameplay determinism does not depend on it, otherwise
the original's own replays would desynchronize.

A capture that receives no gameplay frame within `--first-frame` seconds
(default 300) reports that the menu input was missed; rerun it.

## Results

Replay `th20_01.rpy` (SHA-256 `276f0b4a...a961b`): NOB, Reimu, Lunatic,
Stage All Clear, final score 86,999,311 in the file. Captures on 2026-12-14
with clock rate 64; executables from `main` at `89c9e243` (regular link map
`4c0d3bca...`, reordered link map `1b8ca313...`).

| Candidate vs original | Frames | Strict prefix | State runs | State sequence | Waiting runs differing |
| --- | ---: | ---: | ---: | --- | ---: |
| Original, second run (control) | 238,857 / 238,873 | 22,418 | 153,333 / 153,333 | equal | 5 |
| Regular link | 238,857 / 238,859 | 22,418 | 153,333 / 153,333 | equal | 9 |
| Reordered link | 238,857 / 238,852 | 22,418 | 153,333 / 153,333 | equal | 7 |
| Semantic branch, regular link (2026-12-15) | 238,857 / 238,865 | 22,418 | 153,333 / 153,333 | equal | 8 |
| Semantic branch with protocol enums, final link (2026-12-15) | 238,857 / 238,870 | 22,418 | 153,333 / 153,333 | equal | 9 |
| Semantic branch, numbered names replaced (2026-12-16) | 238,857 / 238,869 | 22,418 | 153,333 / 153,333 | equal | 8 |
| Semantic branch, flag bits and Direct3D names (2026-12-16) | 238,857 / 238,871 | 22,418 | 153,333 / 153,333 | equal | 9 |

All comparisons follow every gameplay frame of the six stages to the
end of the replay with identical score, counters, `script_random` and player
position; the last gameplay frame has score 66,544,857 in every capture. The
file's 86,999,311 includes the bonuses settled after the last player frame.
Every differing run, including the control's, is a waiting run at one of the
five stage changes (scores 221,171, 3,151,938, 13,399,940, 29,290,159 and
37,820,966), with the player at (0, 400). Each capture took 38 to 48 minutes.
