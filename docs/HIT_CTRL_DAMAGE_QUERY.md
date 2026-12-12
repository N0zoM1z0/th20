# HitCtrl damage query

`HitCtrlInf::query_damage` at `0x004C0480` matches all 1,707 bytes and 70
relocations. Its PlayerShot callback bridges at `0x004BFCD0` and `0x004BFD60`
match 131 and 126 bytes. The three-cell callback table at `0x00570C78` and the
iterator's 55-byte unwind code and 44-byte metadata also match, with nine
relocations across those owned contributions.

The Player frame-change gate precedes all output writes. The query includes
Bomb damage, then walks the active list with an observer that survives
retirement. Three four-element arrays cover groups 1–4. Group replacement
subtracts the previous effective contribution before target deduplication;
a target rejection does not restore the subtraction. The original code
counts visited links in a local, not the controller's `visited` field.

Preview suppresses accumulation, shot callbacks and score, but not target
marking, retirement, or the positive-total weapon-stone reward. Keep the saved
region and the observer reloads distinct across the retirement call. The
optional impact output takes a copy through `Motion::operator Vector3()`;
the weapon-stone reward instead takes a midpoint. The two shot bridges also
retain the position computations present in the PE, including those omitted by
the decompiler. Slot 1 uses the Shot callback or its `finish_hit` fallback;
slot 2 returns the previous Shot damage and stores 1.

The canonical replay was limited to `src/HitCtrlDamageQuery.cpp`: three
complete comparisons from one locked build. The damage frame already used
this query interface, so no caller source or relocation changed. Attested
listings, the role bindings, and the owned contribution check are under
`.analysis/gpt62-hit-query/`. See the earlier [controller review](DAMAGE_CONTROLLER_RECONSTRUCTION.md)
for pool and Region lifetime evidence.
