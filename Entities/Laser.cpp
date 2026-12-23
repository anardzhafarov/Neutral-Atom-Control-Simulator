#include "Laser.hpp"

Laser::Laser(uint64_t id, AtomArray &atomArray)
    : laser_id(id), atomArray(atomArray) {}

bool Laser::fire(uint64_t atom_id, int x, int y, const std::function<bool(AtomArray &, uint64_t, int, int)> &operation)
{
    return operation(atomArray, atom_id, x, y);
}