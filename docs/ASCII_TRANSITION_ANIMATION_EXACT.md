# Ascii transition-animation creation

`AsciiInf::create_transition_animation` at `0x004A0AA0` matches its complete
174-byte contribution, 55 instruction heads and eight independently bound
relocations. `src/AsciiTransition.cpp` also owns the existing complete
20-byte member-file getter at `0x00437950`.

The method first constructs a Vector3 from twice the supplied width, twice
the height and zero Z. It then tests the stored loading handle against zero.
When zero, it reads this AsciiInf's animation file and spawns script 17 with
no expected-stem constraint, the computed position, zero rotation, layer -1
and no output pointer. The returned AnimationHandle is copied into
`loading_handle` through its genuine hidden-result ABI. The gate tests the
stored identifier; it does not resolve a nonzero handle or validate its age.

Direct `loading_handle == 0u` generates the native receiver temporary and NOP
after Vector3 construction. A manually named receiver reference produced a
173-byte candidate. The maintained source preserves the direct expression;
no filler or alternate build body is needed. The existing equality fold,
Vector3 constructor, spatial spawn entry, float 2.0 and cookie roles supply
independent relocation evidence. The new member getter is located and checked
in full before its transition call is compared.

## Canonical resource owner

The file getter is now `AsciiInf::current_animation_file()`, returning the real
`animation_file` member at `+0x1A244`. Ascii construction's publication and
member initialization, the transition receiver and the existing Card consumers
corroborate the owner and the `current_ascii` global at `0x005C0698`.
`text_animation_file()` still returns the separate shared font-file slot.

Card result HUD, Card spell start and the Animation VM now call the actual
Ascii member getter. Card draw also uses the actual process pointer. The old
getter definition and NativeCardRendererFileView header are removed. One
maintained body supplies all these calls; the existing getter unit moves to
the new provider and retains its pending origin and zero authored credit.
Both Card file reads and the separate shared-text read retain their original
order. VM behavior remains a separate nonexact frontier.

## Scope and evidence

The TextLine declaration, retired view header and explicit consumer edits
select 33 existing units in eight providers. One new transition unit selects
34 units in nine final providers. All 34 fresh canonical comparisons pass
after serial low-priority builds. Nine complete consumer EH graphs and Game
destruction's full code, metadata and vtable proof pass. Two old providers
retain their entire COFF contents except timestamps. The target and 1,264
unaffected canonical products retain their hashes.

The freshly rebuilt VM retains all 39,764 candidate bytes and 719 relocation
records after substituting the two independently bound owner symbols. Its
nonexact status is unchanged. No rectangle candidate consumes these headers;
their existing evidence is reused.

Complete native listings, the 173-byte control, independent proof
`accept_transition.py`, captured selections, replay and protected hashes are
retained under `.analysis/gpt61-ascii-transition/`, including `replay.log`,
`canonical-proof.log`, `consumer-eh-proof.log`, `game-proof.log` and
`vm-proof.log`. The canonical product is
`build/gpt61-ascii-transition/Transition.obj` and its adjacent receipt.
