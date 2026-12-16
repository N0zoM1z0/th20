# EnemyInf allocation

The native EnemyInf allocation at 0x004A2910 requests 0x428 bytes,
checks the allocation result, performs the original compiler-generated
value-initialization clear, and invokes the independently matched
EnemyInf constructor at 0x004A33C0. The existing nonthrowing constructor
and shared scalar allocation template in EnemySpawning.cpp already
produce the complete 73-byte body. The diagnostic string in the original
EnemyCtrlInf::create identifies enemy.cpp:69 EnemyInf; that caller and
the existing compiler clear helper establish the callee identities.

The complete scalar allocation instance now has its own canonical unit.
The already accepted constructor and spawning parent do not receive
duplicate credit. No handwritten zeroing or new allocation body is needed.
