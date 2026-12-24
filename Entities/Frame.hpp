#ifndef Frame_HPP
#define Frame_HPP

#include <cstdint>
#include <unordered_map>
#include <utility>
#include <memory>

class Frame
{
private:
    uint64_t camera_id;
    uint64_t frame_id;
    uint64_t timestamp;
    std::unordered_map<uint64_t, std::pair<int, int>> positions;

public:
    Frame(uint64_t frame_id, uint64_t camera_id, uint64_t timestamp,
          const std::unordered_map<uint64_t, std::pair<int, int>> &positions);

    uint64_t get_frame_id() const;
    uint64_t get_camera_id() const;

    uint64_t get_timestamp() const;

    bool contains(uint64_t atom_id) const;

    std::unordered_map<uint64_t, std::pair<int, int>> get_positions() const;

    std::pair<int, int> get_coordinates(uint64_t atom_id) const;

    uint64_t size() const;
};

#endif