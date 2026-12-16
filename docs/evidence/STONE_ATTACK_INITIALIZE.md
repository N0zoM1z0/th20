# Stone attack initialization and EnemyInf lifetime

The native global EnemyInf, EnemyID and StoneEnemyInf are now the
maintained owners; their old th20 names are compatibility aliases.
The captured defeat callback has the native integer return type
std::function<int(EnemyInf*)>. The by-value installer copies that
function object, and the existing defeat member invokes it while
discarding the result. The native constructor, 456-byte destructor,
100-byte controller list removal, six-slot vtable and derived RTTI
match. The destructor retires children, detaches the parent and
controller links, clears the selected target if applicable, retires
animation handles and releases the mesh.

StoneEnemyInf::Start at 0x00512FB0 matches its entire 1,847-byte body
and 1,884-byte contribution, including two switch tables and all 105
relocations. It creates the stone animation and appearance effect,
copies the parent counters, selects one of twenty level scripts,
sets the pattern kind, counts and radii, updates the cumulative
stone counters, and installs the capturing defeat callback. The
45-byte animation lambda follows the enemy position. The 384-byte
defeat lambda (400 compared bytes) cancels nearby shots, updates the
selected reward counter and adjusts the charge limit. The 96-byte
installer also matches.

The independent proof checks the 80-byte script pointer bank and
its twenty strings, both callback lifetime unwind regions (84 text
and 88 metadata bytes), the stateless entry bridge, closure and
erased invocation helpers, the six-slot callable vtable, the
three RTTI descriptors and the move unwind. Compiler-generated
support and existing folded bodies receive no new authored credit.

The native opcode 1001 has two scalar materializations of the
returned ID before the append call. Direct typed EnemyID copies
under the locked C++20 profile change the large dispatcher's frame
and case extent. The maintained append wrapper temporarily preserves
the prior raw integer boundary and explicitly constructs the
now-attested EnemyID for Start. This preserves the entire dispatcher
including its switch tables and separately owned 237-byte data and
178-byte unwind extents. The 69-byte append wrapper loses exact
credit until the typed caller and wrapper can both be reconciled.
The attempted typed copies and raw conversion probes are retained
in .analysis/gptweb-stone-attack/. No reinterpretation of scalar
storage as an inactive class object is used.

All 269 retained units in the 59 directly affected providers
replay with the original target anchors and new owner decorations.
The two lifetime members and four attack/callback members have
separate fresh canonical replay. The previously counted constructor
and state accessors retain their coverage.
