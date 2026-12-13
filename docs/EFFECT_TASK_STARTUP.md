# Effect task startup and resource loading

The 250-byte file loader loads bullet.anm in slot 7, effect.anm in slot
8, and screenswitch.anm in slot 21. It publishes each result in the
corresponding file-array entry, reports the native failure diagnostic
on the first null file, and marks the task ready after all three succeed.

The 183-byte initializer selects the Context, publishes the task at
Context+0x20, loads files, registers disabled update and draw callbacks
at priorities 41 and 42, enables them, and marks all 1024 requests unused.
The native initializer does not propagate the file-loader result.
The 54-byte context selection, 13-byte update bridge, 34-byte readiness
wait, 92-byte scene factory and 73-byte allocation instance also match.
The draw and readiness accessors and Context publication share already
established folded bodies. All independently anchored relocations agree
under the locked ordinary precise-floating-point compiler profile.

Evidence: .analysis/gptweb-effect-start/bind.py.
