# HUD, graphics and save-state callers

Twenty-two game bodies are tied to the original [FrontInf publication](FRONT_OWNER_RECONSTRUCTION.md), the [process Graphics object](SCREEN_SHAKE_UPDATE_1040_SOURCE_RECONSTRUCTION.md), or the [current progress save manager](PROGRESS_PRIMARY_PROFILE_EXACT.md). The callers use their actual receiver through dialogue checks, viewport mode and clipping, background task dispatch, or save-profile lookup. Ten retained controls replay completely, corroborating the original member roles used in the receiver checks.

Two bodies use the globals without a member dispatch. `0x004BD560` returns the published FrontInf pointer, which the original caller at `0x004BAAF1` uses for the `+4` virtual slot. `0x0050FC10` passes the progress owner to the already reviewed diagnostic allocator release and clears its publication slot. Its original teardown caller is at `0x004D8073`.

The original listings and independent PE decode cover 7,983 primary bytes, or 8,272 including trailing switch tables and alignment. Private `.analysis/origin-boundary/game-hud-graphics-save/` records 34 receiver witnesses, the switch bounds and targets, and the retained-control comparisons. Nine candidates with unchecked EH and six without a verified typed use remain pending. The retained comparisons did not rebuild or alter any exact acceptance input.
