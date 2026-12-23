#if !defined(LASER_HPP)
#define LASER_HPP

#include <cstdint>
#include <functional>
#include <utility>
#include "AtomArray.hpp"

class Laser
{
private:
    uint64_t laser_id;
    AtomArray &atomArray;

public:
    Laser(uint64_t laser_id, AtomArray &atomArray);

    bool fire(uint64_t atom_id, int x, int y, const std::function<bool(AtomArray &, uint64_t, int, int)> &operation);
};

#endif // LASER_HPP
