# Effect script table and callback ABI

The native writable table starts at 0x005AFAA0 and contains sixteen
32-byte records, including the disabled terminal record. Each record has
six currently unidentified zero words, signed file/script indices at
+0x18/+0x1A, and a cdecl factory pointer at +0x1C. All fifteen active
callbacks now have a consistent integer-returning signature with the
Animation pointer, EffectParameters pointer, and context index. The
original callers ignore the integer result.

The first effect selects file slot two and script zero. The following
fourteen select file zero and script zero. The final record has both
indices -1 and a null callback. The complete 512-byte data contribution
matches, including all fifteen independently bound function pointers,
all zero words and the terminal record. Its native HIGHLOW sites agree.
Both spawning methods compute the address of the nested setup member,
so the actual COFF addend 0x18 reproduces the earlier field-relative
anchor 0x005AFAB8 without maintaining a displaced array view.

Six historical particle and ribbon/polygon wrapper signatures now
accept the common callback arguments. The position-only wrappers read
the first Vector3; the group wrappers retain their reviewed typed
configuration views. Both existing spawner functions and all fifteen
units in the seven directly affected providers retain complete exact
comparisons. The unknown leading words are not given speculative
semantics. The data contribution receives no extra authored function
coverage.

Evidence: .analysis/gptweb-effect-table/bind-table.py and replay.log.
