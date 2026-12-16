# Actual renderer spawn and list ownership

The original RendererGroup is a 72-byte record with three intrusive lists.
The normal/flag2/flag4/flag6 enqueue functions now use that record directly.
The 187-byte registration method belongs to AnimationRendererStorage and
uses its actual generation field at +0x07D40E88. The preference and selection
methods use alternate_view and the existing RendererGroupArray, respectively.
The borrowed spawn receivers and the synthetic generation-prefix receiver
are removed. The array subscript's existing canonical unit now uses the
actual RendererGroupArray provider rather than a pointer-only view.

The 922-byte spawn, 604-byte child spawn, 619-byte child spawn/update,
691-byte file detachment, 339-byte retirement, 508/511-byte list updates
and owning destructor retain complete strict comparisons. The primary
list's first-member address in file detachment retains the original
zero-offset conversion. The native selector can request index 1 while
the observed array-construction count is 1; that legacy path is preserved,
not assumed safe at runtime. Resolving its reachability is separate
from recovering the existing native instructions.

The shared 20-byte array index at 0x00449490 retains the previously
reviewed SDK aliases. No new physical entry or game-authored credit is
claimed. All 157 canonical units in 35 affected objects replay exactly;
the independent child-spawn and secondary-list verifiers also pass.
Private controls and replay: .analysis/gptweb-spawn-owner/.
