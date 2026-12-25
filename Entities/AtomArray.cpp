#include "AtomArray.hpp"

AtomArray::AtomArray(uint64_t atom_id, int width, int height) : atom_id(atom_id), width(width), height(height)
{
    if (width <= 0 || height <= 0)
    {
        throw std::invalid_argument("Invalid dimensions");
    }

    grid = std::make_unique<std::unique_ptr<uint64_t[]>[]>(height);

    for (int row = 0; row < height; row++)
    {
        grid[row] = std::make_unique<uint64_t[]>(width);
    }
}

bool AtomArray::add(uint64_t atom_id, int x, int y)
{
    if (atom_id <= 0)
    {
        throw std::invalid_argument("Invalid Atom");
    }

    if (!right_x_y(x, y) || is_occupied(x, y) || included.contains(atom_id))
    {
        return false;
    }

    included.insert({atom_id, {x, y}});
    grid[y][x] = atom_id;
    return true;
}

bool AtomArray::remove(uint64_t atom_id, int x, int y)
{
    if (atom_id <= 0)
    {
        throw std::invalid_argument("Invalid Atom");
    }

    if (!right_x_y(x, y) || !is_occupied(x, y) || !included.contains(atom_id))
    {
        return false;
    }

    if (grid[y][x] != atom_id)
    {
        return false;
    }

    included.erase(atom_id);
    grid[y][x] = 0;
    return true;
}

bool AtomArray::is_occupied(int x, int y) const
{
    return right_x_y(x, y) && grid[y][x];
}

bool AtomArray::right_x_y(int x, int y) const
{
    return x >= 0 && x < width && y >= 0 && y < height;
}

bool AtomArray::move_atom(uint64_t atom_id, int x, int y)
{
    if (!included.contains(atom_id) || !right_x_y(x, y) || is_occupied(x, y))
    {
        return false;
    }

    auto [old_x, old_y] = get_coordinates(atom_id);

    grid[old_y][old_x] = 0;
    included.at(atom_id) = {x, y};
    grid[y][x] = atom_id;
    return true;
}

uint64_t AtomArray::get_atomArray_id() const {
    return atom_id;
}

std::pair<int, int> AtomArray::get_coordinates(uint64_t atom_id) const
{
    return included.at(atom_id);
}

const std::unordered_map<uint64_t, std::pair<int, int>> &AtomArray::get_positions() const
{
    return included;
}