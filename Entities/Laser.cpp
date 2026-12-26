#include "Laser.hpp"

Laser::Laser(uint64_t id)
    : laser_id(id) {}

bool Laser::fire(const uint64_t atom_id, milliseconds duration,  AtomArray &atomArray, int x, int y, const std::function<bool(AtomArray &, uint64_t, int, int)> &operation)
{
    std::this_thread::sleep_for(duration);
    return operation(atomArray, atom_id, x, y);
}