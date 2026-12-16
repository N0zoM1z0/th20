# Player resource initialization

The native 1,620-byte Player initializer at 0x004F9520 now matches in the
maintained Player owner, with all 70 relocations and the independently
checked filename unwind (55 bytes of handler/funclet code and 44 bytes
of metadata). The function publishes the Player in its Context, selects
the view, creates a PMR filename, formats the character's ANM and SHT
resource names, and reports the common load error before destroying the
filename. The format output uses the iterator's indexed accessor; the
original sizes the buffer from formatted_size("pl00.sht") + 1.

On success it retains the loaded animation-file pointer and consumes
any carried shot-data pointer, otherwise initializing the shot
controller. It registers both disabled frame callbacks, binds the
player animation, initializes fixed position, converts all four SHT
speed values at scale 128 and stores the header's +0x20 value times
the +0x24 value (set to 100) in the PlayerRecord. It resets timers,
interpolation, option state and feedback, including both option arrays'
initial previous-position y coordinates at -400 * 128.

PlayerFeedback::initialize at 0x004F9470 (172 bytes) creates its animation
from the actual StoneMenuInf file, scales it to zero and starts disabled.
Three context-selection helpers (54, 54 and 45 bytes) match independently.
Context::set_player and Player::retain_shot_animation_file reproduce the
already matched folded physical heads at 0x00411570 and 0x0041DF50;
they receive no duplicate coverage.

The five authored bodies add 1,945 exact bytes. The folded aliases and
filename unwind also match in the same fresh object; see
.analysis/gptweb-replay-lifetime/player-initialize-proof.log. The
global PlayerInf RTTI, constructor/destructor, and factory ownership
migration remain separate. This nonvirtual initializer does not rely on
changing the current Player class's virtual identity.
