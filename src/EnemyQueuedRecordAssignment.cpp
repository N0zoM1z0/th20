#include "EnemyState.hpp"

namespace th20 {
// Copy assignment of a 76-byte queued record: shared_ptr copy, 40-byte
// ShotParameters copy, one scalar and two FVector copies.
EnemyQueuedRecord& EnemyQueuedRecord::operator=(const EnemyQueuedRecord&) = default;
}
