# Sound channel resume

The result-menu resume path at `0x004E2080` visits all ninety original effect channels through the typed `SoundInf::effects` array. Each channel's `0x004E6450` member resumes playback only if its DirectSound buffer and the saved `was_playing` flag are nonzero; it calls `IDirectSoundBuffer::Play(0, 0, definition->play_flags)` without clearing the flag. The existing `stop` member establishes the producer of that flag. The added nonvirtual member changes neither object layout nor the DirectSound interface.

The native array accessor at `0x004260F0` already has an independent canonical binding; the result-menu call at `0x004E4796` and original loop call at `0x004E20BB` establish the two member heads. Their complete ordinary COFF contributions match 71 and 73 bytes, including both relocations in the loop and the original COM slot at +0x30.
