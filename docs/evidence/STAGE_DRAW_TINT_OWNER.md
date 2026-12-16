# Stage draw tint ownership

The early stage background pass applies the overlay through the actual
AnimationRendererStorage owner. The independently established renderer
layout places draw_color and color_override at +0x7D40E8C and +0x7D40E90.
The 38-byte native tint setter at 0x00477640 writes the enable word and
then the packed color. It now uses those typed fields rather than the
temporary NativeRendererTintOwner offset view, which is removed.

The complete setter remains exact. Fresh before/after builds preserve
the entire 1,064-byte early draw contribution and all 61 relocation
roles apart from the tint symbol rename. The original 1,063-byte early
pass still lacks a resolution for its one-byte compiler boundary
difference, so there is no new exact credit for that root.
