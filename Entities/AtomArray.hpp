#ifndef AtomArray_HPP
#define AtomArray_HPP

#include <cstdlib>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <unordered_map>
#include <new>
#include <memory>
#include <shared_mutex>
#include <mutex>

class AtomArray
{
private:
    uint64_t atom_id;
    int width;
    int height;
    std::unique_ptr<std::unique_ptr<uint64_t[]>[]> grid;
    std::unordered_map<uint64_t, std::pair<int, int>> included;
    mutable std::shared_mutex mutex;
    bool is_occupied_unlocked(int x, int y) const;
    std::pair<int, int> get_coordinates_unlocked(uint64_t atom_id) const;


public:
    AtomArray(uint64_t atom_id, int width, int height);
    AtomArray(const AtomArray &) = delete;
    AtomArray &operator=(const AtomArray &) = delete;
    bool is_occupied(int x, int y) const;
    bool right_x_y(int x, int y) const;
    bool add(uint64_t atom_id, int x, int y);
    bool move_atom(uint64_t atom_id, int x, int y);
    bool remove(uint64_t atom_id, int x, int y);
    uint64_t get_atomArray_id() const;
    std::pair<int, int> get_coordinates(uint64_t atom_id) const;
    const std::unordered_map<uint64_t, std::pair<int, int>> &get_positions() const;
};

#endif