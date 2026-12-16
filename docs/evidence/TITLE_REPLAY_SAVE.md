# Title replay-save update

`TitleInf::update_replay_save` at `0x00526A90` matches 3,394 code bytes and the
22 bytes of alignment and five-entry switch table that follow it. All 142
relocations match. The Title frame calls it at `0x0051EC7E`.

The update loads 25 numbered slots, handles the save and cancel menus, and
edits an eight-character name using the shared input grid. Confirmation
releases the old slot, saves and reloads it, and copies the entered name to
progress metadata. On exit it restores the title music and releases all
loaded slot records before clearing the array.

Two control-flow details matter in `/Od`: cancellation in substate 2 breaks
out of the switch immediately rather than joining the branch that enters the
name grid, and deleting from an empty name breaks out of the same switch
rather than issuing a second return. The compiler reproduces the native
horizontal-wrap branch order with `!=` as the first test.

`ReplayRecord::capture_session` at `0x00508310` matches 80 bytes. It writes the
summary timestamp through `std::time` and uses the live Session's stage
when the argument is zero, or the explicit argument plus seven otherwise.
The `time`, array-fill, and `fill_n` library contributions match without
adding authored coverage. The replay serializer at `0x00509280` and the
load/factory chain at `0x0050A8E0` remain separate work.

The new Title provider and the existing ReplayRecords provider passed all
three comparisons; no shared header changed. Attested traces and strict
binding evidence are in `.analysis/gpt62-title-526a90/`.
