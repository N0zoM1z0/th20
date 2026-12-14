# Sound notification worker — complete 244-byte reconstruction

The physical game worker at 0x00426C70 is now a canonical strict-exact unit.
The maintained local worker-state model groups the two observed adjacent
four-byte stores: the initial flag at EBP-0x34 and the notification HRESULT
at EBP-0x30. Their original source-level declaration spelling is unknown.
The aggregate introduces no extra fields, artificial padding, assembly or
observable behavior. It retains the original unconsumed status store.

The complete 244-byte contribution matches all 14 relocation fields:
the independently bound SoundInf owner and member offsets, imported
MsgWaitForMultipleObjects and PeekMessageW, the established notification
and diagnostic functions, and the security-cookie protocol. The complete
diagnostic string from the emitted COFF literal occurs uniquely at
0x0056DFFC in the locked PE. No target operand was used to guess its
identity. Reversing the two members reproduces the old two differing
ordinary bytes; aggregate initialization instead emits a 249-byte body.

Scoped canonical replay of SoundNotification.cpp passes all three units:
the new 244-byte worker, the existing 1310-byte notification processor,
and the 348-byte file-stream startup. The original remains immutable.

    scripts/repo-python scripts/replay-exact-units.py --source src/SoundNotification.cpp
