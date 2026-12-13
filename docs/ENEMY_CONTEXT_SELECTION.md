# Enemy context selection

The original EnemyInf initializer calls `select_context` at 0x004AB970. It stores the supplied player index at +0x420, obtains the corresponding Context from the process Session, stores it at +0x424 and passes the same index to the embedded EnemyState. The inner 0x004AB930 member writes its +0x2E8 player word and +0x2EC Context pointer using the same Session accessor. No extra range handling is inferred.

The original EnemyInf::initialize call, existing Session::context body and independently identified process Session global establish the five relocations. Both complete functions match 81 and 54 bytes respectively. The inner nonvirtual declaration changes no object layout. The direct initialization provider is rebuilt and compared with the existing units.
