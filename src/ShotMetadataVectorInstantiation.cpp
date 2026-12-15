#include "ShotMetadata.hpp"

#include <cstddef>
#include <memory_resource>
#include <vector>

// Standard-library instantiations for the 44-byte shot command vector.
template th20::BulletCommand&
std::vector<th20::BulletCommand,
            std::pmr::polymorphic_allocator<th20::BulletCommand>>::operator[](
    std::size_t) noexcept;

template std::size_t
std::vector<th20::BulletCommand,
            std::pmr::polymorphic_allocator<th20::BulletCommand>>::size()
    const noexcept;

// Used when the command runner copies the PMR vector. The
// shared_ptr<EtamaArgInf> release path is in BulletControllerLifetime.cpp.
using BulletCommandVector = std::pmr::vector<th20::BulletCommand>;
template BulletCommandVector& BulletCommandVector::operator=(const BulletCommandVector&);
